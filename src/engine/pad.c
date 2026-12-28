#include "engine/pad.h"

s32 _InitController(u16* arg0) {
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
                if (gNumOfControllers == arg0[0]) {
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
    osContSetCh(arg0[0]);
    return 0;
}

s16 InitController(s16 arg0, s32 arg1) {
    HuSiMessage sp10;
    s16 sp20;

    sp20 = arg0;
    RequestSIFunction(&sp10, (void*)_InitController, (void*)&sp20, 1);
    HuPadAutoReadF = 0;
    if (arg1 & 1) {
        SetAutoReadController();
    }
    SetStickValueLimit(0x46, 0x46);
    osCreateMesgQueue(&HuPadSerialMesgQ, &HuPadSerialMesgBuf, 1);
    osSendMesg(&HuPadSerialMesgQ, NULL, 1);
    return gNumOfControllers;
}

s32 _ReadController(s32 arg0) {
    osRecvMesg(&HuPadSerialMesgQ, 0, 1);
    if (HuPadReadCnt < 8) {
        osSendMesg(&HuPadSerialMesgQ, 0, 1);

        osContStartReadData(&siEventMesgQ);
        osRecvMesg(&siEventMesgQ, 0, 1);

        osContGetReadData(&HuPadContData[HuPadReadNo].pad);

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

void ReadController(void) {
    osRecvMesg(&HuPadSerialMesgQ, NULL, 1);
    if (HuPadReadCnt < 8) {
        RequestSIFunction(&HuPadReadSiMesgTbl[HuPadReadNo], (void*)&_ReadController, 0, 0);
    }
    osSendMesg(&HuPadSerialMesgQ, NULL, 1);
}

void SetStickValueLimit(s8 arg0, s8 arg1) {
    HuPadStkLimitX = arg0;
    HuPadStkLimitY = arg1;
}

#ifdef NON_MATCHING
s16 UpdateController(void) {
    s16 var_a3;
    pad_unk_substruct* temp_v1_2;

    osRecvMesg(&HuPadSerialMesgQ, NULL, 1);
    if (HuPadReadCnt != 0) {
        HuPadReadCnt--;

        HuPadTakeNo++;
        if (HuPadTakeNo >= 8) {
            HuPadTakeNo = 0;
        }

        for (var_a3 = 0; var_a3 < PAD_COUNT; var_a3++) {
            temp_v1_2 = &HuPadContData[HuPadTakeNo].unk6;
            HuPadConnectedF[var_a3] = temp_v1_2->unk4 != 8;
            ContBtn[var_a3] = temp_v1_2->unk0;
            ContStkX[var_a3] = temp_v1_2->unk2;
            HuPadStkXAccum[var_a3] = temp_v1_2->unk2;
            ContStkY[var_a3] = temp_v1_2->unk3;
            HuPadStkYAccum[var_a3] = temp_v1_2->unk3;
            ContBtnTrg[var_a3] = temp_v1_2->unk0 & (temp_v1_2->unk0 ^ HuPadBtnPrev[var_a3]);
            if (HuPadBtnPrev[var_a3] != temp_v1_2->unk0) {
                HuPadBtnRep[var_a3] = ContBtnTrg[var_a3];
                HuPadRepTimer[var_a3] = 0x1E;
            }
            else {
                HuPadRepTimer[var_a3] -= 1;
                if (!(HuPadRepTimer[var_a3] & 0xFF)) {
                    HuPadBtnRep[var_a3] = temp_v1_2->unk0;
                    HuPadRepTimer[var_a3] = 0xA;
                }
                else {
                    HuPadBtnRep[var_a3] = 0;
                }
            }
            if (((ContStkX[var_a3] + 9) & 0xFF) < 0x13U) {
                ContStkX[var_a3] = 0;
            }
            else if (HuPadStkLimitX < ContStkX[var_a3]) {
                ContStkX[var_a3] = HuPadStkLimitX;
            }
            else if (ContStkX[var_a3] < -HuPadStkLimitX) {
                ContStkX[var_a3] = -HuPadStkLimitX;
            }
            if (((ContStkY[var_a3] + 9) & 0xFF) < 0x13U) {
                ContStkY[var_a3] = 0;
            }
            else if (HuPadStkLimitY < ContStkY[var_a3]) {
                ContStkY[var_a3] = HuPadStkLimitY;
            }
            else {
                if (ContStkY[var_a3] < -HuPadStkLimitY) {
                    ContStkY[var_a3] = -HuPadStkLimitY;
                }
            }
            HuPadBtnPrev[var_a3] = temp_v1_2->unk0;
        }
    }
    osSendMesg(&HuPadSerialMesgQ, NULL, 1);
    return HuPadReadCnt;
}
#else
INCLUDE_ASM("asm/nonmatchings/engine/pad", UpdateController);
#endif

#ifdef NON_MATCHING
s16 FlushController(void) {
    s16 var_a3;
    s16 var_s0;
    s16* temp_a1_2;
    s32 temp_a0_2;
    s32 temp_a0_5;
    u16* temp_a0;
    u16* temp_a0_3;
    u16* temp_a0_4;
    void* temp_a0_6;

    var_s0 = 0;
    if ((UpdateController()) > 0) {
        for (var_a3 = 0; var_a3 < PAD_COUNT; var_a3++) {
            temp_a0 = &(&sp10[0])[var_a3];
            temp_a0->unk0 = ContBtnTrg[var_a3];
            temp_a0->unk8 = HuPadBtnRep[var_a3];
            HuPadStkXAccum[var_a3] = ContStkX[var_a3];
            HuPadStkYAccum[var_a3] = ContStkY[var_a3];
            temp_a0_2 = var_a3 * 8;
            *(temp_a0_2 + HuPadStkXHist) = ContStkX[var_a3];
            *(temp_a0_2 + HuPadStkYHist) = ContStkY[var_a3];
        }
        var_s0 = 1;
        while ((UpdateController()) != 0) {
            for (var_a3 = 0; var_a3 < PAD_COUNT; var_a3++) {
                temp_a0_3 = &(&sp10[0])[var_a3];
                temp_a0_3->unk0 |= ContBtnTrg[var_a3];
                temp_a0_3->unk8 = (u16) (temp_a0_3->unk8 | HuPadBtnRep[var_a3]);
                temp_a0_4 = &HuPadStkXAccum[var_a3];
                *temp_a0_4 += (s8) (u8) ContStkX[var_a3];
                temp_a1_2 = &HuPadStkYAccum[var_a3];
                *temp_a1_2 = (s8) (u8) ContStkY[var_a3] + (u16) *temp_a1_2;
                temp_a0_5 = var_a3 * 8;
                *(temp_a0_5 + HuPadStkXHist + var_s0) = (u8) ContStkX[var_a3];
                *(temp_a0_5 + HuPadStkYHist + var_s0) = (u8) ContStkY[var_a3];
                var_a3++;
            }
            var_s0 += 1;
        }
        do {
            temp_a0_6 = var_a3 + &sp10[0];
            *(var_a3 + ContBtnTrg) = temp_a0_6->unk0;
            *(var_a3 + HuPadBtnRep) = temp_a0_6->unk8;
            var_a3++;
        } while (var_a3 < PAD_COUNT);
    }
    HuPadReadCntLast = var_s0;
    return var_s0;
}
#else
INCLUDE_ASM("asm/nonmatchings/engine/pad", FlushController);
#endif

void _AutoReadController(void) {
    _ReadController(0);
}

extern void AddSIClient(functionListEntry * entry, s16 type, void * func);
void SetAutoReadController(void) {
    if (HuPadAutoReadF != 0) {
        ResetAutoReadController();
    }
    AddSIClient((functionListEntry*) &HuPadAutoReadClient, 0, _AutoReadController);
    HuPadAutoReadF = 1;
}

extern void RemoveSIClient(void *entry);
void ResetAutoReadController(void) {
    if (HuPadAutoReadF != 0) {
        RemoveSIClient(&HuPadAutoReadClient);
    }
    HuPadAutoReadF = 0;
}

s32 HuGetPadInserted(s16 arg0) {
    return HuPadConnectedF[arg0];
}

