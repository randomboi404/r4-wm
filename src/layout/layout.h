#pragma once

#include <stddef.h>
#include <stdint.h>

// Hardcode gaps size as 10 for now
#define GAPS_OUTER 10
#define GAPS_INNER 5

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t pos_x;
    uint32_t pos_y;
    uint32_t width;
    uint32_t height;
} WindowRect;

WindowRect* tile(size_t n, uint32_t gaps_outer, uint32_t gaps_inner, uint32_t screen_width, uint32_t screen_height);

#ifdef __cplusplus
}
#endif
