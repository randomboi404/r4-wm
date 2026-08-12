#include "workspace.h"
#include "../layout/layout.h"

#include <cstdlib>

void Workspace::add_window(const Window &window) {
    windows.push_back(window);
}

size_t Workspace::find_window(const xcb_window_t window_id) {
    for (int i = 0; i < windows.size(); i++) {
        const Window& window = windows[i];
        if (window.id == window_id) return i;
    }

    return windows.size() + 1;
}

size_t Workspace::remove_window(const xcb_window_t window_id) {
    const size_t erased = std::erase_if(windows, [window_id](const Window& w) {
            return w.id == window_id;
    });

    return erased;
}

size_t Workspace::remove_window_and_tile(xcb_connection_t* conn, const xcb_window_t window_id, const uint16_t screen_w, const uint16_t screen_h) {
    const size_t erased = remove_window(window_id);

    if (erased > 0) {
        tile_windows(conn, screen_w, screen_h);
        if (!windows.empty()) {
            windows.back().grab_focus(conn);
        }
    }
    return erased;
}

void Workspace::tile_windows(xcb_connection_t* conn, const uint16_t screen_w, const uint16_t screen_h) {
    if (windows.empty()) return;

    const size_t s = windows.size();
    WindowRect* rect = tile(s, GAPS_OUTER, GAPS_INNER, screen_w, screen_h);

    if (rect == nullptr) return;

    for (size_t i = 0; i < s; i++) {
        windows[i].pos_x = rect[i].pos_x;
        windows[i].pos_y = rect[i].pos_y;
        windows[i].width = rect[i].width;
        windows[i].height = rect[i].height;

        windows[i].apply_geometry(conn);
    }

    std::free(rect);
}

void Workspace::show(xcb_connection_t *conn, const uint16_t screen_w, const uint16_t screen_h) {
    for (auto& window : windows) {
        window.is_hidden = false;
        window.show(conn);
    }

    if (windows.empty()) return;

    windows.front().grab_focus(conn);
    tile_windows(conn, screen_w, screen_h);
}

void Workspace::hide(xcb_connection_t *conn) {
    for (auto& window : windows) {
        window.is_hidden = true;
        window.hide(conn);
    }
}
