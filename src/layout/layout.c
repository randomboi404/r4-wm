#include "layout.h"

#include <stdlib.h>

WindowRect* tile(const size_t n, const uint32_t gaps_outer, const uint32_t gaps_inner, const uint32_t screen_width, const uint32_t screen_height) {
    WindowRect* window_rect = malloc(sizeof(WindowRect) * n);

    window_rect->pos_x = gaps_outer;
    window_rect->pos_y = gaps_outer;

    if (n == 1) {
        window_rect->width = screen_width - 2 * gaps_outer;
        window_rect->height = screen_height - 2 * gaps_outer;

        return window_rect;
    }

    window_rect->width = (screen_width - 2 * gaps_outer - gaps_inner) / 2;
    window_rect->height = screen_height - 2 * gaps_outer;

    const uint32_t usable_height = screen_height - 2 * gaps_outer;
    const uint32_t total_inner_gaps = gaps_inner * (n-2);

    for (size_t i = 1; i < n; i++) {
        window_rect[i].pos_x = window_rect->pos_x + window_rect->width + gaps_inner;

        if (i == 1) {
            window_rect[i].pos_y = gaps_outer;
        } else {
            window_rect[i].pos_y = window_rect[i-1].pos_y + window_rect[i-1].height + gaps_inner;
        }

        window_rect[i].width = screen_width - window_rect[i].pos_x - gaps_outer;

        if (i == n-1) {
            window_rect[i].height = screen_height - window_rect[i].pos_y - gaps_outer;
        } else {
            window_rect[i].height = (usable_height - total_inner_gaps) / (n-1);
        }
    }

    return window_rect;
}
