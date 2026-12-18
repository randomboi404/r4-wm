#pragma once

#include "window/window.h"
#include "workspace/workspace.h"

#include <array>
#include <xcb/xcb.h>
#include <xcb/xcb_keysyms.h>

struct WM {
    xcb_connection_t* conn;
    xcb_screen_t* screen;
    xcb_drawable_t win;
    uint16_t screen_w;
    uint16_t screen_h;

    std::array<Workspace, 10> workspaces;
    size_t current_workspace = 0;
    size_t previous_workspace = 0;

    xcb_key_symbols_t* syms;

    void switch_workspace(size_t workspaceId);
    void switch_to_previous_workspace();

    int16_t find_workspace_by_window(xcb_window_t window_id);

    void handle_map_request(xcb_generic_event_t *event);
    void handle_destroy_notify(xcb_generic_event_t *event);
    void handle_unmap_notify(xcb_generic_event_t *event);
    void handle_enter_notify(xcb_generic_event_t* event);
    void handle_motion_notify(xcb_generic_event_t* event);
    void handle_key_press(xcb_generic_event_t* event);

    void init();
    void run();
    ~WM();
};
