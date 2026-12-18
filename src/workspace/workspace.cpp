#include "workspace.h"
#include "../layout/layout.h"

#include <cstdlib>

void Workspace::set_focus(xcb_connection_t *conn, const xcb_window_t window_id) {
    const size_t window_idx = find_window(window_id);
    if (window_idx >= windows.size()) return;
    std::erase(focus_history, window_id);
    focus_history.push_back(window_id);
    windows[window_idx].grab_focus(conn);
}

void Workspace::add_window_and_tile(xcb_connection_t* conn, const Window &window, const uint16_t screen_w, uint16_t screen_h) {
    windows.push_back(window);
    tile_windows(conn, screen_w, screen_h);
    set_focus(conn, window.id);
}

void Workspace::kill_window(xcb_connection_t* conn, const xcb_window_t window_id, const uint16_t screen_w, const uint16_t screen_h) {
    Window window = windows[find_window(window_id)];
    window.die(conn);
    remove_window_and_tile(conn, window_id, screen_w, screen_h);
}

void Workspace::kill_focused_window(xcb_connection_t *conn, uint16_t screen_w, uint16_t screen_h) {
    if (focus_history.empty()) return;
    kill_window(conn, focus_history.back(), screen_w, screen_h);
}

void Workspace::switch_to_previous_window(xcb_connection_t *conn) {
    const size_t history_size = focus_history.size();
    if (history_size < 2) return;
    set_focus(conn, focus_history[history_size-2]);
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

        const bool had_focus = !focus_history.empty() && focus_history.back() == window_id;
        std::erase(focus_history, window_id);

        if (had_focus && !focus_history.empty()) set_focus(conn, focus_history.back());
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

    set_focus(conn, focus_history.back());
    tile_windows(conn, screen_w, screen_h);
}

void Workspace::hide(xcb_connection_t *conn) {
    for (auto& window : windows) {
        window.is_hidden = true;
        window.hide(conn);
    }
}
