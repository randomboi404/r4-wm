#include "r4.h"

#include <iostream>
#include <xcb/xcb.h>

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

    uint32_t values[] = {
        XCB_EVENT_MASK_SUBSTRUCTURE_REDIRECT | XCB_EVENT_MASK_SUBSTRUCTURE_NOTIFY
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

        if (event_type != XCB_MAP_REQUEST) {
            std::free(event);
            continue;
        }

        const auto* req = reinterpret_cast<xcb_map_request_event_t*>(event);

        xcb_map_window(conn, req->window);
        xcb_set_input_focus(conn, XCB_INPUT_FOCUS_POINTER_ROOT, req->window, XCB_CURRENT_TIME);

        xcb_flush(conn);
        std::free(event);
    }
}

WM::~WM() {
    if (!conn) return;
    xcb_disconnect(conn);
}

int main() {
    WM wm{};
    wm.init();
    wm.run();
}