#pragma once
#include <xcb/xcb.h>

struct WM {
    xcb_connection_t* conn;
    xcb_screen_t* screen;
    xcb_drawable_t win;
    uint16_t screen_w;
    uint16_t screen_h;

    void init();
    void run();
    ~WM();
};
