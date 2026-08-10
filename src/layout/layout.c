#include "layout.h"

#include <stdlib.h>

WindowRect* tile(const size_t n, const uint32_t screen_width, const uint32_t screen_height) {
    WindowRect* window_rect = malloc(sizeof(WindowRect) * n);

    window_rect->pos_x = 0;
    window_rect->pos_y = 0;

    if (n == 1) {
        window_rect->width = screen_width;
        window_rect->height = screen_height;

        return window_rect;
    }

    window_rect->width = screen_width / 2;
    window_rect->height = screen_height;

    for (size_t i = 1; i < n; i++) {
        window_rect[i].pos_x = (screen_width + 1) / 2;
        window_rect[i].pos_y = (i-1) * screen_height / (n-1);
        window_rect[i].width = screen_width / 2;

        if (i == n-1) {
            window_rect[i].height = screen_height - window_rect[i].pos_y;
        } else {
            window_rect[i].height = screen_height / (n-1);
        }
    }

    return window_rect;
}
