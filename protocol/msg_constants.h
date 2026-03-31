#pragma once

#include <inttypes.h>

namespace MSG{
    const uint32_t WORD = 1413564483;
    const int MAX_USERS = 24;
    const int NAME_LEN = 32;
    const int TEXT_LEN = 128;

    enum class VALIDATION_ERROR{
        NO_ERROR,
        WORD,
        SIZE,
        SENDER,
        RECEIVER,
        TYPE
    };

    enum class ABONENT_SENDER{
        OBSERVER = 1,
        USER_1 = 257,
        USER_2,
        USER_3,
        USER_4,
        USER_5,
        USER_6,
        USER_7,
        USER_8,
        USER_9,
        USER_10,
        USER_11,
        USER_12,
        USER_13,
        USER_14,
        USER_15,
        USER_16,
        USER_17,
        USER_18,
        USER_19,
        USER_20,
        USER_21,
        USER_22,
        USER_23,
        USER_24
    };

    enum class ABONENT_RECEIVER{
        OBSERVER = 1,
        ALL_USERS = 100,
        USER_1 = 257,
        USER_2,
        USER_3,
        USER_4,
        USER_5,
        USER_6,
        USER_7,
        USER_8,
        USER_9,
        USER_10,
        USER_11,
        USER_12,
        USER_13,
        USER_14,
        USER_15,
        USER_16,
        USER_17,
        USER_18,
        USER_19,
        USER_20,
        USER_21,
        USER_22,
        USER_23,
        USER_24
    };

    #pragma pack(push, 1)
    struct UserName{
        uint8_t name[NAME_LEN];
    };
    #pragma pack(pop)

    #pragma pack(push, 1)
    struct Message{
        uint8_t text[TEXT_LEN];
    };
    #pragma pack(pop)
}