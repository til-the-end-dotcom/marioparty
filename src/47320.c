#include "common.h"

typedef struct unkUserData {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} unkUserData;

extern s16 mbTelopMgTypeMesNo;
extern u8 mbTelopStat;
extern s16 mbTelopPlayerSprGrp;
extern Vec2s mbTelopPlayerSprRes;
extern omObjData* mbTelopPlayerObj;
extern omObjData* mbTelopLast5Obj;
extern GAMEMES mbTelopMgTypeMes[];
extern s32 mbTelopTurnsLeft;
extern s16 mbTelopLast5StrGId3[];
extern s16 mbTelopLast5StrNo3;
extern s16 mbTelopLast5StrGId[];
extern Vec2s mbTelopLast5StrNo;
extern s16 mbTelopLast5StrGId2[];
extern GAMEMES mbTelopLast5Str[];
extern GAMEMES mbTelopLast5Str2[];
extern GAMEMES mbTelopLast5Str3[];
extern s8 mbTelopPlayerSlideEndF;
extern s16 mbTelopMgTypeSprGrp[];
extern s32 mbTelopStartTime;
extern s32 nnRetraceCount;
extern s8 mbTelopOtherOfsX;
extern s8 mbTelopCharOfsXTbl[];
extern char* mbTelopMgTypeNameTbl[];
extern s8 mbTelopMgTypeOfsXTbl[];
extern s32 mbTelopStartTime;


void MBTelopInit(void) {
    mbTelopMgTypeMesNo = -1;
    mbTelopStat = 0;
    mbTelopPlayerSprGrp = -1;
    mbTelopPlayerSprRes.x = mbTelopPlayerSprRes.y = -1;
    mbTelopPlayerObj = 0;
    mbTelopLast5Obj = 0;
}

void MBTelopClose(void) {
    if (mbTelopStat & 0x20) {
        GMesKillAllSpr(mbTelopMgTypeMes);
    }
    
    if (mbTelopStat & 0x10) {
        SprKill(mbTelopPlayerSprGrp);
        SprAnimKill(mbTelopPlayerSprRes.x);
        SprAnimKill(mbTelopPlayerSprRes.y);
    }
    
    if (mbTelopPlayerObj != NULL) {
        omDelObj(mbTelopPlayerObj);
        mbTelopPlayerObj = NULL;
    }
    
    if (mbTelopLast5Obj != NULL) {
        omDelObj(mbTelopLast5Obj);
        mbTelopLast5Obj = NULL;
    }
    
    mbTelopStat &= 0xCF;
}

const char D_800CAF90[] = "1PLAYER  GAME";
const char D_800CAFA0[] = "  2  VS  2  GAME";
const char D_800CAFB4[] = "  1  VS  3  GAME";
const char D_800CAFC8[] = "4PLAYER  GAME";
const char D_800CAFD8[] = "TURN";
const char D_800CAFE0[] = "TURNS";
const char D_800CAFE8[] = "LAST";

void MBTelopLast5Main(omObjData* arg0) {
    Vec2s* temp;
    s32 i;
    
    switch (arg0->work[0]) {
    case 0:
        arg0->rot.x =  arg0->rot.x + 30.0f;
        arg0->scale.x = sinf(arg0->rot.x * (M_PI/180)) * 0.5f + 1.0f;
        
        for (i = 1; (((mbTelopTurnsLeft + 1) / 10) + 1) >= i; i++) {
            SprScaleSet(mbTelopLast5StrGId3[mbTelopLast5StrNo3], i, arg0->scale.x, arg0->scale.x);
        }
        
        if (arg0->rot.x >= 360.0f) {
            arg0->rot.x -=  360.0f;
        }

        return;
    case 1:
        
        for (i = 1; (((mbTelopTurnsLeft + 1) / 10) + 1) >= i; i++) {
            HuSprAlphaSet(mbTelopLast5StrGId3[mbTelopLast5StrNo3], i, arg0->work[1]);
        }

        for (i = 1; i < 5; i++) {
            HuSprAlphaSet(mbTelopLast5StrGId[mbTelopLast5StrNo.x], i, arg0->work[1]);
            HuSprAlphaSet(mbTelopLast5StrGId2[mbTelopLast5StrNo.y], i, arg0->work[1]);
        }

        arg0->work[1] -=  0xA;
        
        if (arg0->work[1] == 0) {
            arg0->work[0] = 2;
            return;
        }
        break;
    case 2:
        GMesKillAllSpr(mbTelopLast5Str);
        GMesKillAllSpr(mbTelopLast5Str2);
        GMesKillAllSpr(mbTelopLast5Str3);
        mbTelopLast5Obj = 0;
        omDelObj(arg0);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/47320", MBTelopPlayerMain);

INCLUDE_ASM("asm/nonmatchings/47320", sMBTelopPlayerSlideMain);

void MBTelopPlayerSlideEnd(void) {
    mbTelopPlayerSlideEndF = 1;
}

void sMBTelopMgTypeWaitMain(omObjData* arg0) {
    arg0->trans.y = 74.0f - (sinf((f32) ((f64) arg0->rot.y * (M_PI/180))) * 5.0f);
    arg0->rot.y += 8.0f;
    
    if (arg0->rot.y >= 360.0f) {
        arg0->rot.y -=  360.0f;
    }
    
    SprPosSet(mbTelopMgTypeSprGrp[mbTelopMgTypeMesNo], 0, (arg0->trans.x + arg0->rot.x), arg0->trans.y);
    SprPosSet(mbTelopPlayerSprGrp, 0, (s32)arg0->trans.x + 0x54, (s32)arg0->trans.y - 0x23);
}

void sMBTelopMgTypeInMain(omObjData* arg0) {
    arg0->trans.x -= 19.0f;
    
    if (arg0->trans.x == 80.0f) {
        arg0->func_ptr = &sMBTelopMgTypeWaitMain;
        mbTelopStartTime = nnRetraceCount;
        arg0->scale.x = arg0->trans.x;
        arg0->scale.y = arg0->trans.y;
        arg0->rot.y = 0.0f;
    }
    
    SprPosSet(mbTelopMgTypeSprGrp[mbTelopMgTypeMesNo], 0, arg0->trans.x + arg0->rot.x, arg0->trans.y);
    SprPosSet(mbTelopPlayerSprGrp, 0, (s32)arg0->trans.x + 0x54, (s32) arg0->trans.y - 0x23);
}

void sMBTelopSprCreate(s32 arg0) {
    void* temp_v0_2;
    u16 temp[] = {0x0016, 0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E};

    if (arg0 == -1) {
        arg0 = 0;
    } else if (arg0 == 4) {
        arg0 = 7;
    } else if (arg0 == 5) {
        arg0 = 8;
    } else {
        arg0 = GwPlayer[arg0].character + 1;
    }
    
    mbTelopPlayerSprGrp = SprCreate(2, 5);
    HuSprParentSet(mbTelopPlayerSprGrp, 0, -1);
    HuSprParentSet(mbTelopPlayerSprGrp, 1, 0);
    temp_v0_2 = DataRead(0xA0015);
    mbTelopPlayerSprRes.x = SprAnimRead(temp_v0_2);
    DataClose(temp_v0_2);
    temp_v0_2 = DataRead(temp[arg0] + 0xA0000);
    mbTelopPlayerSprRes.y = SprAnimRead(temp_v0_2);
    DataClose(temp_v0_2);
    SprAnimSet(mbTelopPlayerSprGrp, 0, mbTelopPlayerSprRes.x, 0);
    SprPrioSet(mbTelopPlayerSprGrp, 0, 0x10);
    SprAttrSet(mbTelopPlayerSprGrp, 0, 0x1000);
    SprPosSet(mbTelopPlayerSprGrp, 0, 0x1D4, 0x41);
    SprAnimSet(mbTelopPlayerSprGrp, 1, mbTelopPlayerSprRes.y, 0);
    SprPrioSet(mbTelopPlayerSprGrp, 1, 0xF);
    SprAttrSet(mbTelopPlayerSprGrp, 1, 0x180C);
    HuSprAlphaSet(mbTelopPlayerSprGrp, 1, 0x100);
    SprPosSet(mbTelopPlayerSprGrp, 1, 0, -0xA);
}

void MBTelopPlayerSlideCreate(s32 arg0) {
    omObjData* temp_v0;

    if (!(mbTelopStat & 4)) {
        sMBTelopSprCreate(arg0);
        temp_v0 = omAddObj(-0x8000, 0, 0, -1, &sMBTelopPlayerSlideMain);
        mbTelopPlayerObj = temp_v0;
        temp_v0->trans.x = 380.0f;
        temp_v0->trans.y = 100.0f;
        
        if (arg0 >= 4) {
            temp_v0->rot.x = mbTelopOtherOfsX;
        } else {
            temp_v0->rot.x = mbTelopCharOfsXTbl[GwPlayer[arg0].character];
        }

        temp_v0->mdlcnt = 0;
        temp_v0->rot.z = 0.001f;
        temp_v0->work[0] = 0;
        temp_v0->work[1] = 0x2D;
        temp_v0->work[2] = 0x2D;
        temp_v0->work[3] = 0;
        mbTelopStartTime = 0;
        mbTelopStat = 0x15;
        mbTelopPlayerSlideEndF = 0;
        PlaySound(0x32);
    }
}

INCLUDE_ASM("asm/nonmatchings/47320", MBTelopLast5Create);

void MBTelopPlayerCreate(s32 arg0) {
    omObjData* obj;
    void* file;
    u16 copyTempTest[] = {0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x001C, 0x001D};

    mbTelopPlayerSprGrp = SprCreate(1, 5);
    
    if (arg0 == 6) {
        file = DataRead(copyTempTest[6] | 0xA0000);
    } else {
        file = DataRead(copyTempTest[GwPlayer[arg0].character] | 0xA0000);
    }
    mbTelopPlayerSprRes.x = SprAnimRead(file);
    DataClose(file);
    SprAnimSet(mbTelopPlayerSprGrp, 0, mbTelopPlayerSprRes.x, 0U);
    SprPrioSet(mbTelopPlayerSprGrp, 0, 0x10);
    SprAttrSet(mbTelopPlayerSprGrp, 0, 0x1000U);
    SprPosSet(mbTelopPlayerSprGrp, 0, 0xA0, 0x78);
    obj = omAddObj(-0x8000, 0, 0, -1, &MBTelopPlayerMain);
    mbTelopPlayerObj = obj;
    obj->scale.x = 0.0f;
    obj->rot.x = 180.0f;
    obj->work[2] = 0x1E;
    obj->work[0] = 1;
    obj->work[1] = 0xC;
    if (mbTelopLast5Obj != NULL) {
        obj->work[1] = 0x18;
    }
    obj->work[3] = arg0;
}

s32 MBTelopPlayerSlideStatGet(void) {
    return mbTelopStat & 4;
}

void MBTelopPlayerKill(void) {
    SprKill(mbTelopPlayerSprGrp);
    SprAnimKill(mbTelopPlayerSprRes.x);
    SprAnimKill(mbTelopPlayerSprRes.y);
    omDelObj(mbTelopPlayerObj);
    mbTelopPlayerObj = NULL;
    mbTelopStat &= ~0x3C;
}

void MBTelopMgTypeCreate(s32 arg0) {
    s32 var_s1;

    if (!(mbTelopStat & 4) && ((var_s1 = MBStatusMgTypeGet(), (((~var_s1 == 0) | (arg0 != 0)) == 0)) || (var_s1 = 3, (arg0 != 0)))) {
        sMBTelopSprCreate(-1);
        mbTelopMgTypeMesNo = GMesFontMesCreate(mbTelopMgTypeMes, (char*) mbTelopMgTypeNameTbl[var_s1], 0, 0, 0);
        SprPosSet(mbTelopMgTypeSprGrp[mbTelopMgTypeMesNo], 0, 0x1C0, 0x4A);
        mbTelopPlayerObj = omAddObj(-0x8000, 0, 0, -1, &sMBTelopMgTypeInMain);
        mbTelopPlayerObj->trans.x = 384.0f;
        mbTelopPlayerObj->trans.y = 74.0f;
        mbTelopPlayerObj->rot.x = mbTelopMgTypeOfsXTbl[var_s1];
        mbTelopStartTime = 0;
        mbTelopStat = 54;
        
        if (var_s1 == 3) {
            MBMgCallListCreate(3);
        } else {
            MBMgCallListCreate(-1);
        }
        
        PlaySound(0x32);
    }
}

s32 MBTelopMgTypeStatGet(void) {
    return mbTelopStat & 0xC;
}

void MBTelopMgTypeKill(void) {
    SprKill(mbTelopPlayerSprGrp);
    SprAnimKill(mbTelopPlayerSprRes.x);
    SprAnimKill(mbTelopPlayerSprRes.y);
    omDelObj(mbTelopPlayerObj);
    mbTelopPlayerObj = NULL;
    GMesKillAllSpr(mbTelopMgTypeMes);
    mbTelopStat &= ~0x3C;
}

void sMBTelopKoopaProc(void) {
    unkUserData* temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;
    while (1) {
        switch (temp_s0->unk0) {
        case 0:
            MBTelopPlayerCreate(temp_s0->unk4);
            temp_s0->unk0++;
            break;
        case 1:
            if (mbTelopPlayerSprGrp == -1) {
                EndProcess(NULL);
            }
            break;
        }
        
        HuPrcVSleep();       
    }
}

Process* MBTelopGameEndCreate(void) {
    Process* temp_v0;
    unkUserData* temp_v0_2;

    temp_v0 = omAddPrcObj(sMBTelopKoopaProc, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(unkUserData));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk0 = 0;
    temp_v0_2->unk4 = 6;
    return temp_v0;
}

Process* func_80047EAC(void) {
    Process* temp_v0;
    unkUserData* temp_v0_2;

    temp_v0 = omAddPrcObj(sMBTelopKoopaProc, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(unkUserData));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk0 = 0;
    temp_v0_2->unk4 = 5;
    return temp_v0;
}

void MBTelopMain(void) {
    unkUserData* temp_s0 = HuPrcCurrentGet()->user_data;
    
    while (1) {  
        switch (temp_s0->unk0) {
        case 0:
            PlaySound(0x5A);
            if (temp_s0->unk4 == 0) {
                mbTelopTurnsLeft = GwSystem.maxTurns - GwSystem.currentTurn;
                switch (mbTelopTurnsLeft) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 9:
                        MBTelopLast5Create();
                        break;
                }
            }
            MBTelopPlayerCreate(temp_s0->unk4);
            temp_s0->unk0++;
            break;
        case 1:
            if (mbTelopPlayerSprGrp == -1) {
                EndProcess(NULL);
            }
            break;
        }
        
        HuPrcVSleep();        
    }
}

Process* MBTelopCreate(s32 arg0) {
    Process* temp_v0;
    unkUserData* temp_v0_2;

    temp_v0 = omAddPrcObj(MBTelopMain, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(unkUserData));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk0 = 0;
    temp_v0_2->unk4 = arg0;
    return temp_v0;
}

void sMBTelopLast5Proc(void) {
    s32 temp_v0;
    s32 temp_v1;
    unkUserData* temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;
    mbTelopTurnsLeft = GwSystem.maxTurns - GwSystem.currentTurn;
    switch (mbTelopTurnsLeft) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            break;
        default:
            temp_s0->unk0 = 1;
    }

    while (1) {
        switch (temp_s0->unk0) {
            case 0:
                PlaySound(0x59);
                MBTelopLast5Create();
                temp_s0->unk0 += 1;
                break;
            case 1:
                if (mbTelopPlayerObj == 0) {
                    EndProcess(0);
                }
                break;

        } 
        HuPrcVSleep();    
    }
}

Process* MBTelopLast5ProcCreate(void) {
    Process* temp_v0;
    unkUserData* temp_v0_2;

    temp_v0 = omAddPrcObj(sMBTelopLast5Proc, 0, 0, 64);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(unkUserData));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk0 = 0;
    return temp_v0;
}
