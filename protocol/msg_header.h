#pragma once

#include <inttypes.h>

#pragma pack(push, 1)
struct MSG_Header{
    uint32_t word:32;
    uint16_t type:16;
    uint16_t sender:16;
    uint16_t receiver:16;
    uint16_t size:16;
    uint32_t utc:32;
    uint16_t msec:16;
    uint16_t crc:16;
    uint16_t counter:16;
    uint16_t reserv:16;
};
#pragma pack(pop)