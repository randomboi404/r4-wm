#include "window.h"

void Window::init(xcb_connection_t *conn) {
    xcb_map_window(conn, id);
    xcb_set_input_focus(conn, XCB_INPUT_FOCUS_POINTER_ROOT, id, XCB_CURRENT_TIME);
}
