#pragma once

#include "msg_header.h"
#include "msg_constants.h"

#pragma pack(push, 1)
struct MSG_2{
    MSG_Header head;
    MSG::UserName userList[MSG::MAX_USERS];
};
#pragma pack(pop)

inline MSG::VALIDATION_ERROR validateMSG_2(void* ptr){
    MSG_2* tmp = static_cast<MSG_2*>(ptr);

    if(tmp->head.word != MSG::WORD){
        return MSG::VALIDATION_ERROR::WORD;
    }
    if(tmp->head.type != 2){
        return MSG::VALIDATION_ERROR::TYPE;
    }
    if(tmp->head.size != 792){
        return MSG::VALIDATION_ERROR::SIZE;
    }
    if(tmp->head.sender != 1){
        return MSG::VALIDATION_ERROR::SENDER;
    }
    if(tmp->head.receiver != 100){
        return MSG::VALIDATION_ERROR::RECEIVER;
    }
    
    return MSG::VALIDATION_ERROR::NO_ERROR;
}