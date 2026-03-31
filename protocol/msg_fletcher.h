#pragma once

#include <inttypes.h>

static uint16_t fletcher16(const uint8_t *data, uint16_t len){
    uint32_t c0, c1;
    unsigned int i;
    for (c0 = c1 = 0; len >= 5802; len -= 5802){
        for (i = 0; i < 5802; ++i){
            c0 = c0 + *data++;
            c1 = c1 + c0;
        }
        c0 = c0 % 255;
        c1 = c1 % 255;
    }
    for (i = 0; i < len; ++i){
        c0 = c0 + *data++;
        c1 = c1 + c0;
    }
    c0 = c0 % 255;
    c1 = c1 % 255;
    return (c1 << 8 | c0);
}