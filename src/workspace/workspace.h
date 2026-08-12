#pragma once

#include "../window/window.h"
#include <vector>

struct Workspace {
    std::vector<Window> windows;

    void add_window(const Window &window);
    size_t find_window(xcb_window_t window_id);
    size_t remove_window(xcb_window_t window_id);
    size_t remove_window_and_tile(xcb_connection_t* conn, xcb_window_t window_id, uint16_t screen_w, uint16_t screen_h);
    void tile_windows(xcb_connection_t* conn, uint16_t screen_w, uint16_t screen_h);
    void show(xcb_connection_t* conn, uint16_t screen_w, uint16_t screen_h);
    void hide(xcb_connection_t* conn);
};
