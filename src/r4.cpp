#include "r4.h"
#include "layout/layout.h"
#include "keybinds/keybinds.h"

#include <iostream>
#include <xcb/xcb.h>
#include <xcb/xproto.h>
#include <xcb/xcb_cursor.h>

void WM::switch_workspace(const size_t workspaceId) {
    if (current_workspace == workspaceId) {
        return switch_to_previous_workspace();
    }

    previous_workspace = current_workspace;
    current_workspace = workspaceId;

    workspaces[previous_workspace].hide(conn);
    workspaces[current_workspace].show(conn, screen_w, screen_h);

    if (workspaces[current_workspace].windows.empty()) {
        xcb_set_input_focus(conn, XCB_INPUT_FOCUS_POINTER_ROOT, screen->root, XCB_CURRENT_TIME);
    }
}

void WM::switch_to_previous_workspace() {
    if (current_workspace == previous_workspace) return;
    std::swap(current_workspace, previous_workspace);

    workspaces[previous_workspace].hide(conn);
    workspaces[current_workspace].show(conn, screen_w, screen_h);

    if (workspaces[current_workspace].windows.empty()) {
        xcb_set_input_focus(conn, XCB_INPUT_FOCUS_POINTER_ROOT, screen->root, XCB_CURRENT_TIME);
    }
}

int16_t WM::find_workspace_by_window(const xcb_window_t window_id) {
    for (size_t i = 0; i < workspaces.size(); i++) {
        const Workspace& workspace = workspaces[i];

        for (auto const& window : workspace.windows) {
            if (window.id != window_id) continue;
            return i;
        }
    }

    return -1;
}

void WM::handle_map_request(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_map_request_event_t*>(event);

    const xcb_window_t window_id = ev->window;
    const int16_t workspace_id = find_workspace_by_window(window_id);

    // Check if the window already exist
    if (workspace_id != -1) {
        Workspace& workspace = workspaces[workspace_id];

        if (workspace_id != current_workspace) {
            switch_workspace(workspace_id);
            return;
        }

        const size_t window_idx = workspace.find_window(window_id);
        if (window_idx >= workspace.windows.size()) return;

        workspace.windows[window_idx].show(conn);
        workspace.set_focus(conn, workspace.windows[window_idx].id);

        return;
    }

    // Create a new window if it doesn't exist

    Window window{
        ev->window,
    };

    window.init(conn);

    workspaces[current_workspace].add_window_and_tile(conn, window, screen_w, screen_h);
}

void WM::handle_destroy_notify(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_destroy_notify_event_t*>(event);

    const xcb_window_t window_id = ev->window;
    const size_t workspace_id = find_workspace_by_window(window_id);

    if (workspace_id == -1) return;
    workspaces[workspace_id].remove_window_and_tile(conn, window_id, screen_w, screen_h);
}

void WM::handle_unmap_notify(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_unmap_notify_event_t*>(event);

    const xcb_window_t window_id = ev->window;
    const size_t workspace_id = find_workspace_by_window(window_id);

    if (workspace_id == -1) return;

    Workspace& workspace = workspaces[workspace_id];

    const size_t window_idx = workspace.find_window(window_id);
    if (window_idx >= workspace.windows.size()) return;

    const bool can_destroy = !workspace.windows[window_idx].is_hidden;
    if (!can_destroy) return;

    workspace.remove_window_and_tile(conn, ev->window, screen_w, screen_h);
}

void WM::handle_enter_notify(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_enter_notify_event_t*>(event);
    workspaces[current_workspace].set_focus(conn, ev->event);
}

void WM::handle_motion_notify(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_motion_notify_event_t*>(event);
    workspaces[current_workspace].set_focus(conn, ev->event);
}

void WM::handle_key_press(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_key_press_event_t*>(event);

    const auto mod = ev->state & ~(XCB_MOD_MASK_LOCK | XCB_MOD_MASK_2);
    const xcb_keysym_t keysym = xcb_key_symbols_get_keysym(syms, ev->detail, 0);

    for (auto& key : keys) {
        if (key.mod != mod) continue;
        if (key.keysym != keysym) continue;
        if (key.callback_fn) key.callback_fn(*this, key.args);
    }
}

void WM::init() {
    conn = xcb_connect(nullptr, nullptr);

    int error_code = xcb_connection_has_error(conn);
    if (error_code > 0) {
        std::cerr << "Failed to init WM";
        std::exit(error_code);
    }

    screen = xcb_setup_roots_iterator(xcb_get_setup(conn)).data;
    screen_w = screen->width_in_pixels;
    screen_h = screen->height_in_pixels;

    xcb_cursor_context_t* cursor_context = nullptr;

    if (xcb_cursor_context_new(conn, screen, &cursor_context) >= 0) {
        xcb_cursor_t cursor = xcb_cursor_load_cursor(cursor_context, "left_ptr");

        if (cursor != XCB_CURSOR_NONE) {
            const uint32_t values[] = { cursor };
            xcb_change_window_attributes(conn, screen->root, XCB_CW_CURSOR, values);

            xcb_free_cursor(conn, cursor);
        }

        xcb_cursor_context_free(cursor_context);
    }

    // Setup keyboard

    // Allocate key symbols
    syms = xcb_key_symbols_alloc(conn);

    // Clears stale key grabs on root
    xcb_ungrab_key(conn, XCB_GRAB_ANY, screen->root, XCB_MOD_MASK_ANY);

    for (const auto& key : keys) {
        xcb_keycode_t* keycode = xcb_get_keycodes(conn, key.keysym);
        if (keycode) {
            for (const auto& lock : LOCK_MASKS) {
                xcb_grab_key(
                    conn,
                    1,
                    screen->root,
                    key.mod | lock,
                    *keycode,
                    XCB_GRAB_MODE_ASYNC,
                    XCB_GRAB_MODE_ASYNC
                    );
            }
        }
        std::free(keycode);
    }

    xcb_flush(conn);

    constexpr uint32_t values[] = {
        XCB_EVENT_MASK_SUBSTRUCTURE_REDIRECT | XCB_EVENT_MASK_SUBSTRUCTURE_NOTIFY |
        XCB_EVENT_MASK_ENTER_WINDOW
    };

    const xcb_void_cookie_t cookie = xcb_change_window_attributes_checked(
        conn, screen->root, XCB_CW_EVENT_MASK, values
        );

    xcb_generic_error_t* error = xcb_request_check(conn, cookie);
    if (!error) {
        xcb_flush(conn);
        return;
    }

    std::cerr << "Another WM is already running!";
    std::free(error);
    std::exit(1);
}

void WM::run() {
    while (true) {
        xcb_generic_event_t *event = xcb_wait_for_event(conn);

        // Strip the high bit which is used for X11 extension event flags
        uint8_t event_type = event->response_type & ~0x80;

        switch (event_type) {
            case XCB_MAP_REQUEST:
                handle_map_request(event);
                break;
            case XCB_DESTROY_NOTIFY:
                handle_destroy_notify(event);
                break;
            case XCB_UNMAP_NOTIFY:
                handle_unmap_notify(event);
                break;
            case XCB_ENTER_NOTIFY:
                handle_enter_notify(event);
                break;
            case XCB_MOTION_NOTIFY:
                handle_motion_notify(event);
                break;
            case XCB_KEY_PRESS:
                handle_key_press(event);
                break;
            default: break;
        }

        xcb_flush(conn);
        std::free(event);
    }
}

WM::~WM() {
    if (!conn) return;
    xcb_key_symbols_free(syms);
    xcb_disconnect(conn);
}

int main() {
    WM wm{};
    wm.init();
    wm.run();
}
