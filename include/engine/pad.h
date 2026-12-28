#ifndef __PAD_H
#define __PAD_H

#include "PR/os.h"
#include "common.h"
#include "siman.h"

#define PAD_COUNT (4)

// One read of all controllers.
typedef struct HuPadContRead {
    /* 0x00 */ OSContPad pad[PAD_COUNT];
} HuPadContRead; // sizeof 0x18

extern HuPadContRead HuPadContData[8];
extern s16 HuPadReadCnt;
extern s16 HuPadTakeNo;
extern s16 HuPadReadNo;
extern u8 HuPadRepTimer[4];
extern u8 HuPadConnectedF[];
extern s8 HuPadStkLimitX;
extern s8 HuPadStkLimitY;
extern functionListEntry HuPadAutoReadClient;
extern s16 HuPadAutoReadF;
extern HuSiMessage HuPadReadSiMesgTbl[];
extern OSMesgQueue HuPadSerialMesgQ;
extern OSMesgQueue siEventMesgQ;
extern OSMesg HuPadSerialMesgBuf;
extern u16 HuPadBtnPrev[4];
extern s8 ContStkX[4];
extern u16 ContBtn[4];
extern u16 HuPadStkXAccum[4];
extern u16 HuPadBtnRep[4];
extern s16 HuPadStkYAccum[4];
extern s16 gNumOfControllers;
extern s8 ContStkY[4];

extern s32 _InitController(u16* arg0);
extern s16 InitController(s16 arg0, s32 arg1);
extern s32 _ReadController(s32 arg0);
extern void ReadController(void);
extern void SetStickValueLimit(s8 arg0, s8 arg1);
extern void _AutoReadController(void);
extern void SetAutoReadController(void);
extern void ResetAutoReadController(void);

#endif

