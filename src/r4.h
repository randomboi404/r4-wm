#pragma once

#include "window/window.h"

#include <vector>
#include <xcb/xcb.h>

struct WM {
    xcb_connection_t* conn;
    xcb_screen_t* screen;
    xcb_drawable_t win;
    uint16_t screen_w;
    uint16_t screen_h;

    std::vector<Window> windows;

    void handle_map_request(xcb_generic_event_t *event);
    void handle_destroy_notify(xcb_generic_event_t *event);
    void handle_unmap_notify(xcb_generic_event_t *event);
    void handle_enter_notify(xcb_generic_event_t* event);
    void handle_motion_notify(xcb_generic_event_t* event);

    void remove_window_and_tile(xcb_window_t id);
    void tile_windows();

    void init();
    void run();
    ~WM();
};
