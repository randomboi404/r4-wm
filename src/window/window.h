#pragma once

#include <xcb/xproto.h>

struct Window {
    xcb_window_t id;

    uint32_t pos_x;
    uint32_t pos_y;
    uint32_t width;
    uint32_t height;

    bool is_hidden = false;

    void init(xcb_connection_t* conn);
    void apply_geometry(xcb_connection_t *conn);
    void grab_focus(xcb_connection_t* conn);
    void show(xcb_connection_t* conn);
    void hide(xcb_connection_t* conn);
    void die(xcb_connection_t* conn);
};
