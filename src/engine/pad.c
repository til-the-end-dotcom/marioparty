// Reads the controllers on the SI thread into a ring of 8 reads, and gives the game buttons, new presses, repeated presses and sticks.
// Mario Party 2: part of 169B0.c.

#include "engine/pad.h"

s16 FlushController(void);
s16 UpdateController(void);
extern s8 HuPadStkXHist[][8];
extern s8 HuPadStkYHist[][8];
extern s16 HuPadReadCntLast;

// Count the connected controllers, up to *channel, and clear their state.
s32 _InitController(u16* channel) {
    OSContStatus status[PAD_COUNT];
    u8 pattern;
    s16 index;

    osContInit(&siEventMesgQ, &pattern, status);
    HuPadReadNo = 0;
    HuPadTakeNo = 0;
    HuPadReadCnt = 0;
    gNumOfControllers = 0;
    for (index = 0; index < PAD_COUNT; index++) {
        if ((pattern >> index) & 1) {
            if (!(status[index].errno & 8)) {
                gNumOfControllers++;
                if (gNumOfControllers == channel[0]) {
                    break;
                }
            }
        }
        ContBtn[index] = ContBtnTrg[index] = HuPadBtnPrev[index] = HuPadBtnRep[index] = 0;
        HuPadStkXAccum[index] = HuPadStkYAccum[index] = 0;
        ContStkY[index] = 0;
        ContStkX[index] = 0;
        HuPadConnectedF[index] = 0;
    }
    osContSetCh(channel[0]);
    return 0;
}

s32 RequestSIFunction(HuSiMessage * siMessg, HuSiFunc func, void * arg, s32 type);

// Set up controller reading. Bit 0 of flags reads automatically every retrace. Returns the number of controllers.
s16 InitController(s16 ch, s32 flags) {
    HuSiMessage siMesg;
    s16 arg;

    arg = ch;
    RequestSIFunction(&siMesg, (void*)_InitController, (void*)&arg, SI_WAIT_BLOCK);
    HuPadAutoReadF = 0;
    if (flags & 1) {
        SetAutoReadController();
    }
    SetStickValueLimit(0x46, 0x46);
    osCreateMesgQueue(&HuPadSerialMesgQ, &HuPadSerialMesgBuf, 1);
    osSendMesg(&HuPadSerialMesgQ, NULL, 1);
    return gNumOfControllers;
}

// Read the pads into the ring. Runs on the SI thread. Skipped if the ring is full.
s32 _ReadController(s32 unused) {
    osRecvMesg(&HuPadSerialMesgQ, 0, 1);
    if (HuPadReadCnt < 8) {
        osSendMesg(&HuPadSerialMesgQ, 0, 1);

        osContStartReadData(&siEventMesgQ);
        osRecvMesg(&siEventMesgQ, 0, 1);

        osContGetReadData(HuPadContData[HuPadReadNo].pad);

        osRecvMesg(&HuPadSerialMesgQ, 0, 1);

        HuPadReadCnt++;
        HuPadReadNo++;
        if (HuPadReadNo >= 8) {
            HuPadReadNo = 0;
        }
    }
    osSendMesg(&HuPadSerialMesgQ, 0, 1);

    return 0;
}

// Ask the SI thread for one read, without waiting.
void ReadController(void) {
    osRecvMesg(&HuPadSerialMesgQ, NULL, 1);
    if (HuPadReadCnt < 8) {
        RequestSIFunction(&HuPadReadSiMesgTbl[HuPadReadNo], (void*)&_ReadController, 0, SI_WAIT_NONE);
    }
    osSendMesg(&HuPadSerialMesgQ, NULL, 1);
}

// Set the largest stick value reported on each axis.
void SetStickValueLimit(s8 limitX, s8 limitY) {
    HuPadStkLimitX = limitX;
    HuPadStkLimitY = limitY;
}

// Take one read from the ring. Stick values within 9 of center become 0. Returns the number of reads that were waiting.
s16 UpdateController(void) {
    s16 i;
    s16 waiting;
    u16 buttons;
    OSContPad *pads;
    u8 temp;

    osRecvMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);
    waiting = HuPadReadCnt;

    if (waiting != 0) {
        --HuPadReadCnt;

        pads = HuPadContData[HuPadTakeNo].pad;
        ++HuPadTakeNo;
        if (HuPadTakeNo >= 8) {
            HuPadTakeNo = 0;
        }

        for (i = 0; i < MAXCONTROLLERS; i++) {
            HuPadConnectedF[i] = pads[i].errno != CONT_NO_RESPONSE_ERROR;
            buttons =
                ContBtn[i] = pads[i].button;
            ContStkX[i] = pads[i].stick_x;
            HuPadStkXAccum[i] = ContStkX[i];
            HuPadStkYAccum[i] =
                ContStkY[i] = pads[i].stick_y;
            ContBtnTrg[i] = buttons & (buttons ^ HuPadBtnPrev[i]);
            if (HuPadBtnPrev[i] == buttons) {
                if (!(--HuPadRepTimer[i] & 0xFF)) {
                    HuPadBtnRep[i] = buttons;
                    HuPadRepTimer[i] = 0xA;
                } else {
                    HuPadBtnRep[i] = 0;
                }
            } else {
                HuPadBtnRep[i] = ContBtnTrg[i];
                HuPadRepTimer[i] = 0x1E;
            }

            temp = ContStkX[i] + 9;

            if (temp < 0x13) {
                ContStkX[i] = 0;
            } else if (ContStkX[i] > HuPadStkLimitX) {
                ContStkX[i] = HuPadStkLimitX;
            } else if (ContStkX[i] < -HuPadStkLimitX) {
                ContStkX[i] = -HuPadStkLimitX;
            }

            temp = ContStkY[i] + 9;

            if (temp < 0x13) {
                ContStkY[i] = 0;
            } else if (ContStkY[i] > HuPadStkLimitY) {
                ContStkY[i] = HuPadStkLimitY;
            } else {
                if (ContStkY[i] < -HuPadStkLimitY) {
                    ContStkY[i] = -HuPadStkLimitY;
                }
            }
            HuPadBtnPrev[i] = buttons;
        }
    }
    osSendMesg(&HuPadSerialMesgQ, NULL, OS_MESG_BLOCK);
    return waiting;
}

// Take all waiting reads: presses are combined and stick values summed.
s16 FlushController(void) {
    u16 buttons[2][MAXCONTROLLERS];
    s16 count;
    s16 i;

    count = 0;
    if (UpdateController() > 0) {
        for (i = 0; i < MAXCONTROLLERS; i++) {
            buttons[0][i] = ContBtnTrg[i];
            buttons[1][i] = HuPadBtnRep[i];
            HuPadStkXAccum[i] = ContStkX[i];
            HuPadStkYAccum[i] = ContStkY[i];
            HuPadStkXHist[i][count] = ContStkX[i];
            HuPadStkYHist[i][count] = ContStkY[i];
        }
        count++;
        while (UpdateController() != 0) {
            for (i = 0; i < MAXCONTROLLERS; i++) {
                buttons[0][i] |= ContBtnTrg[i];
                buttons[1][i] |= HuPadBtnRep[i];
                HuPadStkXAccum[i] += ContStkX[i];
                HuPadStkYAccum[i] += ContStkY[i];
                HuPadStkXHist[i][count] = ContStkX[i];
                HuPadStkYHist[i][count] = ContStkY[i];
            }
            count++;
        }
        for (i = 0; i < MAXCONTROLLERS; i++) {
            ContBtnTrg[i] = buttons[0][i];
            HuPadBtnRep[i] = buttons[1][i];
        }
    }
    HuPadReadCntLast = count;
    return count;
}

// Client of the SI thread: one read every retrace.
void _AutoReadController(void) {
    _ReadController(0);
}

extern void AddSIClient(functionListEntry * entry, s16 type, void * func);
// Start automatic reading.
void SetAutoReadController(void) {
    if (HuPadAutoReadF != 0) {
        ResetAutoReadController();
    }
    AddSIClient(&HuPadAutoReadClient, 0, _AutoReadController);
    HuPadAutoReadF = 1;
}

extern void RemoveSIClient(void *entry);
// Stop automatic reading.
void ResetAutoReadController(void) {
    if (HuPadAutoReadF != 0) {
        RemoveSIClient(&HuPadAutoReadClient);
    }
    HuPadAutoReadF = 0;
}

// TRUE if the controller answered the last read.
// Mario Party 3: CheckControllerRead
s32 HuGetPadInserted(s16 padNum) {
    return HuPadConnectedF[padNum];
}

