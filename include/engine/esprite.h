#include "common.h"

extern s16 espFileTbl[];
extern u16 espFileNum;

//sprite related
typedef struct EspData {
/* 0x00 */ s16 flags;
/* 0x02 */ s16 next;
/* 0x04 */ s16 sprGrp;
/* 0x06 */ s16 fileNo;
/* 0x08 */ s16 unk_08;
/* 0x0A */ s16 x;
/* 0x0C */ s16 y;
/* 0x0E */ s16 unk_0E;
/* 0x10 */ f32 scaleX;
/* 0x14 */ f32 scaleY;
/* 0x18 */ s32 unk_18;
/* 0x1C */ s16 targetAlpha;
/* 0x1E */ s16 alpha;
/* 0x20 */ s16 alphaSpeed;
/* 0x22 */ s16 pad;
} EspData;

extern EspData* espData;
