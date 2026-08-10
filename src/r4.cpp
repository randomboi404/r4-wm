#include "r4.h"

#include <iostream>
#include <xcb/xcb.h>
#include <xcb/xproto.h>

void WM::remove_window_and_tile(xcb_window_t id) {
    size_t erased = std::erase_if(windows, [id](const Window& w) {
        return w.id == id;
    });

    if (!erased) return;
    // tile();
}

void WM::handle_map_request(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_map_request_event_t*>(event);

    Window window{
        ev->window,
    };

    window.init(conn);
    windows.push_back(window);

    // tile();
}

void WM::handle_destroy_notify(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_destroy_notify_event_t*>(event);
    remove_window_and_tile(ev->window);
}

void WM::handle_unmap_notify(xcb_generic_event_t *event) {
    const auto* ev = reinterpret_cast<xcb_unmap_notify_event_t*>(event);
    remove_window_and_tile(ev->window);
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
            default: break;
        }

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