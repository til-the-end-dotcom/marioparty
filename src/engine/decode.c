#include "common.h"

extern u8 *readBuffer;
extern u8 *textBuffer;

typedef struct DecodeStruct {
/* 0x00 */ u16 chunk_len;
/* 0x02 */ s16 pad;
/* 0x04 */ u8 *src;
/* 0x08 */ u8 *dest;
/* 0x0C */ u32 len;
} DecodeStruct;

void HuDecodeLZ(DecodeStruct*);

void HuDecodeNone(DecodeStruct* decode) { //DecodeNone
    s32 copy_len;

    while(decode->len) {
        if(decode->len < 1024) {
            copy_len = (decode->len+1) & ~1;
            decode->len = 0;
        } else {
            copy_len = 1024;
            decode->len -= 1024;
        }
        
        dmaRead(decode->src, decode->dest, copy_len);
        decode->src += copy_len;
        decode->dest += copy_len;
    }
}

INCLUDE_ASM("asm/nonmatchings/engine/decode", HuDecodeLZ);

void DecodeFile(void* src, void* dest, s32 len, s32 decode_type) {
    DecodeStruct decode_struct;
    DecodeStruct* decode_ptr = &decode_struct;
    decode_struct.src = (u8 *)src;
    decode_struct.dest = (u8 *)dest;
    decode_struct.len = len;
    decode_struct.chunk_len = 1024;
    switch(decode_type) {
        case 0:
            HuDecodeNone(decode_ptr);
            break;

        case 1:
            HuDecodeLZ(decode_ptr);
            break;

        default:
            break;
    }
}
