#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t pos_x;
    uint32_t pos_y;
    uint32_t width;
    uint32_t height;
} WindowRect;

WindowRect* tile(size_t n, uint32_t screen_width, uint32_t screen_height);

#ifdef __cplusplus
}
#endif
