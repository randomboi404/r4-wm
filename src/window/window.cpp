#include "window.h"

void Window::init(xcb_connection_t *conn) {
    constexpr uint32_t values[] = {
        XCB_EVENT_MASK_ENTER_WINDOW | XCB_EVENT_MASK_POINTER_MOTION
    };

    xcb_change_window_attributes(
        conn,
        id,
        XCB_CW_EVENT_MASK,
        values
    );

    show(conn);
    xcb_set_input_focus(conn, XCB_INPUT_FOCUS_POINTER_ROOT, id, XCB_CURRENT_TIME);
}

void Window::apply_geometry(xcb_connection_t* conn) {
    const uint32_t values[] = {
        pos_x,
        pos_y,
        width,
        height
    };

    xcb_configure_window(
        conn,
        id,
        XCB_CONFIG_WINDOW_X | XCB_CONFIG_WINDOW_Y |
        XCB_CONFIG_WINDOW_WIDTH | XCB_CONFIG_WINDOW_HEIGHT,
        values
    );
}

void Window::grab_focus(xcb_connection_t *conn) {
    xcb_set_input_focus(conn, XCB_INPUT_FOCUS_POINTER_ROOT, id, XCB_CURRENT_TIME);
}

void Window::show(xcb_connection_t *conn) {
    xcb_map_window(conn, id);
}

void Window::hide(xcb_connection_t *conn) {
    xcb_unmap_window(conn, id);
}

void Window::die(xcb_connection_t* conn) {
    xcb_kill_client(conn, id);
}
