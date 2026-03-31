#pragma once

#include "msg_header.h"
#include "msg_constants.h"

#pragma pack(push, 1)
struct MSG_4{
    MSG_Header head;
    MSG::Message message;
};
#pragma pack(pop)

inline MSG::VALIDATION_ERROR validateMSG_4(void* ptr){
    MSG_4* tmp = static_cast<MSG_4*>(ptr);

    if(tmp->head.word != MSG::WORD){
        return MSG::VALIDATION_ERROR::WORD;
    }
    if(tmp->head.type != 4){
        return MSG::VALIDATION_ERROR::TYPE;
    }
    if(tmp->head.size != 152){
        return MSG::VALIDATION_ERROR::SIZE;
    }
    if(tmp->head.receiver != 100){
        return MSG::VALIDATION_ERROR::RECEIVER;
    }
    
    return MSG::VALIDATION_ERROR::NO_ERROR;
}