#pragma once

#include "../window/window.h"
#include <vector>

struct Workspace {
    std::vector<Window> windows;
    std::vector<xcb_window_t> focus_history;

    void set_focus(xcb_connection_t* conn, xcb_window_t window_id);
    void add_window_and_tile(xcb_connection_t* conn, const Window &window, uint16_t screen_w, uint16_t screen_h);
    void kill_window(xcb_connection_t* conn, xcb_window_t window_id, uint16_t screen_w, uint16_t screen_h);
    void kill_focused_window(xcb_connection_t* conn, uint16_t screen_w, uint16_t screen_h);
    void switch_to_previous_window(xcb_connection_t* conn);
    size_t find_window(xcb_window_t window_id);
    size_t remove_window(xcb_window_t window_id);
    size_t remove_window_and_tile(xcb_connection_t* conn, xcb_window_t window_id, uint16_t screen_w, uint16_t screen_h);
    void tile_windows(xcb_connection_t* conn, uint16_t screen_w, uint16_t screen_h);
    void show(xcb_connection_t* conn, uint16_t screen_w, uint16_t screen_h);
    void hide(xcb_connection_t* conn);
};
