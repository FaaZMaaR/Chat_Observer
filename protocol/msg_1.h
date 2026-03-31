#pragma once

#include "msg_header.h"
#include "msg_constants.h"

#pragma pack(push, 1)
struct MSG_1{
    MSG_Header head;
};
#pragma pack(pop)

inline MSG::VALIDATION_ERROR validateMSG_1(void* ptr){
    MSG_1* tmp = static_cast<MSG_1*>(ptr);

    if(tmp->head.word != MSG::WORD){
        return MSG::VALIDATION_ERROR::WORD;
    }
    if(tmp->head.type != 1){
        return MSG::VALIDATION_ERROR::TYPE;
    }
    if(tmp->head.size != 24){
        return MSG::VALIDATION_ERROR::SIZE;
    }

    return MSG::VALIDATION_ERROR::NO_ERROR;
}