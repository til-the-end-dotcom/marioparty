#include "common.h"
#include "engine/process.h"

typedef struct unkStruct4 {
    /* 0x00 */ char pad0[4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ s16 unk_06;                            /* inferred */
    /* 0x08 */ char pad8[2];                     /* maybe part of unk6[0x13]? */
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ char unk_0C[0x20];
    /* 0x2C */ void* unk2C;                         /* inferred */
    /* 0x30 */ char pad30[0x10];                    /* maybe part of unk2C[5]? */
} unkStruct4;

typedef struct unkStruct3 {
/* 0x00 */ s16 unk_00;
/* 0x02 */ char unk_02[0x52];
/* 0x54 */ GAMEMES unk_54;
} unkStruct3;

extern unkStruct4 mbStatusData[4];
extern s16 PlayerBoardStatusRootPosition[][2];
extern f32 mbStatusMemberScaleTbl[];
extern s32 mbCoinTakeObj[];
extern s32 mbStatusPairNo2;
extern Process* mbStatusProc;
extern s16 mbVsSprGrp;
extern s16 mbVsSprResNo;
extern s32 mbStatusPairNo1;
extern s16 islandMgLevel;
extern s16 islandMgIndex;
extern s16 islandStatusWorldSprGrp;
extern s16 D_800D8654;
extern s16 islandStatusLifeNumSprGrp;
extern s16 islandStatusCoinNumSprGrp;
extern unkStruct3 D_800D85EC;
extern GAMEMES islandStatusWorldStr[];
extern GAMEMES islandStatusWorldDashStr[];
extern s16 islandStatusWorldSprRes;
extern Process* islandStatusWorldProc;
extern s16 islandStatusFaceSprGrp;
extern s16 islandStatusFaceSprRes;
extern s16 islandStatusLifeNumSprGrp;
extern s16 islandStatusLifeNumSprRes;
extern s16 islandStatusLifeMarkSprGrp;
extern s16 islandStatusLifeMarkSprRes;
extern s32 islandStatusFaceFileTbl[];
extern GAMEMES islandStatusLifeStr[];
extern Process* islandStatusLifeProc;
extern s16 D_800D8504;
extern s16 islandStatusCoinNumSprGrp;
extern s16 islandStatusCoinNumSprRes;
extern s16 islandStatusCoinSprGrp;
extern s16 islandStatusCoinSprRes;
extern GAMEMES islandStatusCoinStr[];
extern s16 D_800D857C;
extern Process* islandStatusCoinProc;
void sMBStatusCreate(s32);
void sMBStatusKill(s32);
extern void AdjustPlayerCoins(s32, s32);
void sMBStatusPulseMain(omObjData* arg0);
void MBStatusMain(void);
void MBStatusPosSet(s32, s32, s16);
void MBCoinTakeCreateSound(s32 arg0, s32 arg1, s32);
void MBVsSprKill(void);
void HuSprAnmSpeedSet(s16, s32, f32);

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusNumUpdate);

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusMain);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusFaceSprCreate);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusIconSprCreate);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusNumSprCreate);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusBackSprCreate);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusRankSprCreate);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusComSprCreate);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusCreate);

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusInit);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusKill);

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusClose);

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusColorSet);

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusColorGet);

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusRankSet);

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusPosSet);

INCLUDE_ASM("asm/nonmatchings/54120", HidePlayerHUDVisibility);

void MBStatusSideSet(s32 arg0, s32 arg1) {
    MBStatusPosSet(arg0, PlayerBoardStatusRootPosition[arg1][0], PlayerBoardStatusRootPosition[arg1][1]);
}

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusDispMoveSet);

s32 MBStatusMoveCheck(void) {
    s32 i;
    s32 ret = 0;

    for (i = 0; i < 4; i++) {
        if (mbStatusData[i].unk_0A != -2) {
            ret = 1;
        }
    }

    return ret;
}

INCLUDE_ASM("asm/nonmatchings/54120", MBStatusMgTypeGet);

INCLUDE_ASM("asm/nonmatchings/54120", MBVsSprCreate);

INCLUDE_ASM("asm/nonmatchings/54120", MBVsSprKill);

INCLUDE_ASM("asm/nonmatchings/54120", sMBStatusPulseMain);

void MBStatusPulseStart(s32 arg0) {
    omObjData* temp_v0;
    unkStruct4* temp_s0;
    s32 i;
    s32 j;

    temp_s0 = &mbStatusData[arg0];
    if (temp_s0->unk2C == NULL) {
        temp_v0 = omAddObj(-0x8000, 0, 0, -1, &sMBStatusPulseMain);
        temp_s0->unk2C = temp_v0;
        temp_v0->rot.x = 0.0f;
        temp_v0->work[0] = arg0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 0x0B; j++){
                SprScaleSet(mbStatusData[i].unk_06, j, mbStatusMemberScaleTbl[j], mbStatusMemberScaleTbl[j]);
            }
            
        }
    }
}

void MBStatusPulseStop(s32 arg0) {
    unkStruct4* temp_s1;
    s32 i;

    temp_s1 = &mbStatusData[arg0];
    
    if (temp_s1->unk2C != NULL) {
        omDelObj(temp_s1->unk2C);
        temp_s1->unk2C = NULL;
        for (i = 0; i < 0xB; i++) {
            SprScaleSet(temp_s1->unk_06, i, mbStatusMemberScaleTbl[i], mbStatusMemberScaleTbl[i]);
        }
    }
}

void sMBCoinTakeMain(omObjData* arg0) {
    u32 var_s1 = 0;

    while (arg0->scale.y <= 0.0f) {
        if (arg0->trans.x > 0.0f) {
            AdjustPlayerCoins(arg0->work[0], 1);
            if (((arg0->work[3] != 0) & (var_s1 == 0)) && (arg0->scale.z >= 3.0f)) {
                PlaySound(0x43);
                var_s1 = 1;
                arg0->scale.z -= 3.0f;
            }
            
            arg0->trans.x -= 1.0f;

        } else {
            AdjustPlayerCoins(arg0->work[0], -1);
            arg0->trans.x += 1.0f;
            
            if (arg0->work[3] != 0) {
                if ((var_s1 == 0) && (arg0->scale.z >= 3.0f)) {
                    PlaySound(0x57);
                    var_s1 = 1;
                    arg0->scale.z -= 3.0f;
                }
                if (arg0->trans.x == 0.0f || GwPlayer[arg0->work[0]].coins == 0) {
                    PlaySound(0x58);
                }
            }                
        }
        
        if (arg0->trans.x == 0.0f || GwPlayer[arg0->work[0]].coins == 0) {
            mbCoinTakeObj[arg0->work[0]] = 0;
            omDelObj(arg0);
            return;
        }
        
        arg0->scale.y += arg0->scale.x;
    }         
    arg0->scale.y = arg0->scale.y - 1.0f;
    arg0->scale.z = arg0->scale.z + 2.0f;
}

INCLUDE_ASM("asm/nonmatchings/54120", MBCoinTakeCreateSound);

void MBCoinTakeCreate(s32 arg0, s32 arg1) {
    MBCoinTakeCreateSound(arg0, arg1, 1);
}

s32 MBCoinTakeCheck(s32 arg0) {
    if (mbCoinTakeObj[arg0] != 0) {
        return 1;
    } else {
        return 0;
    }
}

void MBStatusFaceReset(s32 arg0) {
    mbStatusData[arg0].unk_04 = 0;
}

s32 MBStatusHideCheck(void) {
    if (mbStatusData[0].unk_05 & 1) {
        return 0;
    } else {
        return 1;
    }
}

void MBStatusHideAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mbStatusData[i].unk_05 |= 1;
    }
}

void MBStatusShowAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mbStatusData[i].unk_05 &= ~1;
    }
}

void MBStatusPairNo2Set(s32 arg0) {
    mbStatusPairNo2 = arg0;
}

void MBStatusDuelMapInit(s32 arg1) {
    s32 i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        sMBStatusCreate(i);
        MBStatusPosSet(i, PlayerBoardStatusRootPosition[i + 4][0], PlayerBoardStatusRootPosition[i + 4][1]);
        MBStatusColorSet(i, GwPlayer[i].turn_status);
    }

    mbStatusProc = omAddPrcObj(MBStatusMain, 0U, 0x2000, 0);
    omPrcSetStatBit(mbStatusProc, 0x80);
    mbVsSprResNo = -1;
    mbVsSprGrp = -1;
}

void MBStatusDuelClose(void) {
    sMBStatusKill(mbStatusPairNo1);
    sMBStatusKill(mbStatusPairNo2);
    HuPrcKill(mbStatusProc);
    MBVsSprKill();
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
}

void MBStatusDuelPlayerSet(s32 arg0, s32 arg1) {
    mbStatusPairNo1 = arg0;
    mbStatusPairNo2 = arg1;
}

void MBStatusTradeFirstMove(void) {
    MBStatusDispMoveSet(0x16);
}

void MBStatusTradeSecondMove(void) {
    MBStatusDispMoveSet(0x17);
}

void islandStatus_WorldProc(void) {
    s32 i;

    while (1) {
        if ((islandMgIndex == -1) || (islandMgLevel == -1)) {
            SprAttrSet(islandStatusWorldSprGrp, 0, 0x8000);
            SprAttrSet(islandStatusWorldSprGrp, 1, 0x8000);
            
            for (i = 0; i < 5; i++) {
                SprAttrSet(D_800D85EC.unk_00, i + 1, 0x8000);
            }
            
            SprAttrSet(D_800D8654, 1, 0x8000);
        } else {
            SprAttrReset(islandStatusWorldSprGrp, 0, 0x8000);
            SprAttrReset(islandStatusWorldSprGrp, 1, 0x8000);
            for (i = 0; i < 5; i++) {
                SprAttrReset(D_800D85EC.unk_00, i + 1, 0x8000);
            }
            SprAttrReset(D_800D8654, 1, 0x8000);
            HuSprAnmModeSet(islandStatusWorldSprGrp, 0, 1);
            HuSprAnmSet(islandStatusWorldSprGrp, 0, (u16) islandMgIndex, 0);
            HuSprAnmModeSet(islandStatusWorldSprGrp, 1, 1);
            HuSprAnmSet(islandStatusWorldSprGrp, 1, (u16) islandMgLevel, 0);
        }
        HuPrcVSleep();        
    }
}

void islandStatus_LifeProc(void) {
    s32 lives;

    while (1) {
        lives = GwQuest.lifeNum;
        if (lives < 0) {
            lives = 0;
        }
        
        if (lives >= 100) {
            lives = 99;
        }
        
        HuSprAnmModeSet(islandStatusLifeNumSprGrp, 0, 1);
        HuSprAnmSet(islandStatusLifeNumSprGrp, 0, (lives / 10), 0);
        HuSprAnmModeSet(islandStatusLifeNumSprGrp, 1, 1);
        HuSprAnmSet(islandStatusLifeNumSprGrp, 1, (lives % 10), 0);
        HuPrcVSleep();      
    }
}

void islandStatus_CoinProc(void) {
    s32 coins;

    while (1) {
        coins = GwQuest.coinNum;
        if (coins < 0) {
            coins = 0;
        }
        
        if (coins >= 100) {
            coins = 99;
        }
        
        HuSprAnmModeSet(islandStatusCoinNumSprGrp, 0, 1);
        HuSprAnmSet(islandStatusCoinNumSprGrp, 0, (coins / 10), 0);
        HuSprAnmModeSet(islandStatusCoinNumSprGrp, 1, 1);
        HuSprAnmSet(islandStatusCoinNumSprGrp, 1, (coins % 10), 0);
        HuPrcVSleep();      
    }
}

void islandStatus_WorldCreate(void) {
    void* file;
    s32 i;

    GMesFontMesCreate(islandStatusWorldStr, "WORLD", 0, -1, -1);
    SprPosSet(D_800D85EC.unk_00, 0, 0xA0, 0x18);
    GMesFontMesCreate(&D_800D85EC.unk_54, "=", 0, -1, -1);
    SprPosSet(D_800D85EC.unk_54.strGId[0], 0, 0xA0, 0x28);
    file = DataRead(0x7C);
    islandStatusWorldSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusWorldSprGrp = SprCreate(2, 5);
    
    for (i = 0; i < 2; i++) {
        SprAnimSet(islandStatusWorldSprGrp, i, islandStatusWorldSprRes, 0);
        HuSprAnmModeSet(islandStatusWorldSprGrp, i, 1);
        SprPrioSet(islandStatusWorldSprGrp, i, 0xA);
        SprAttrSet(islandStatusWorldSprGrp, i, 0x1000);
        if (i == 0) {
            SprPosSet(islandStatusWorldSprGrp, 0, 0x90, 0x28);
        } else {
            SprPosSet(islandStatusWorldSprGrp, i, 0x20, 0);
        }
    }
    
    islandStatusWorldProc = omAddPrcObj(&islandStatus_WorldProc, 0U, 0, 0);
    omPrcSetStatBit(islandStatusWorldProc, 0x80);
}

void islandStatus_LifeCreate(void) {
    Process* process;
    void* file;
    s32 i;

    islandStatusFaceSprGrp = SprCreate(1, 5);
    SprPosSet(islandStatusFaceSprGrp, 0, 0x2A, 0x22);
    file = DataRead(islandStatusFaceFileTbl[GwQuest.charNo]);
    islandStatusFaceSprRes = SprAnimRead(file);
    DataClose(file);
    SprAnimSet(islandStatusFaceSprGrp, 0, islandStatusFaceSprRes, 0);
    HuSprAnmModeSet(islandStatusFaceSprGrp, 0, 1);
    SprPrioSet(islandStatusFaceSprGrp, 0, 0x10);
    SprAttrSet(islandStatusFaceSprGrp, 0, 0x1000);
    file = DataRead(0xA0163);
    islandStatusLifeMarkSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusLifeMarkSprGrp = SprCreate(1, 5);
    SprAnimSet(islandStatusLifeMarkSprGrp, 0, islandStatusLifeMarkSprRes, 0);
    HuSprAnmModeSet(islandStatusLifeMarkSprGrp, 0, 1);
    SprPrioSet(islandStatusLifeMarkSprGrp, 0, 0x11);
    SprAttrSet(islandStatusLifeMarkSprGrp, 0, 0x1000);
    SprScaleSet(islandStatusLifeMarkSprGrp, 0, 0.5f, 0.5f);
    SprPosSet(islandStatusLifeMarkSprGrp, 0, 0x2A, 0x22);
    GMesFontMesCreate(islandStatusLifeStr, "X", 0, -1, -1);
    SprPosSet(D_800D8504, 0, 0x44, 0x22);
    file = DataRead(0x7C);
    islandStatusLifeNumSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusLifeNumSprGrp = SprCreate(2, 5);
    
    for (i = 0; i < 2; i++) {
        SprAnimSet(islandStatusLifeNumSprGrp, i, islandStatusLifeNumSprRes, 0);
        HuSprAnmModeSet(islandStatusLifeNumSprGrp, i, 1);
        SprPrioSet(islandStatusLifeNumSprGrp, i, 0xA);
        SprAttrSet(islandStatusLifeNumSprGrp, i, 0x1000);
        if (i == 0) {
            SprPosSet(islandStatusLifeNumSprGrp, 0, 0x54, 0x22);
        } else {
            SprPosSet(islandStatusLifeNumSprGrp, i, i * 16, 0);
        }
    }

    islandStatusLifeProc = omAddPrcObj(&islandStatus_LifeProc, 0, 0, 0);
    omPrcSetStatBit(islandStatusLifeProc, 0x80);
}

void islandStatus_CoinCreate(void) {
    Process* process;
    void* file;
    s32 i;

    file = DataRead(0xA0013);
    islandStatusCoinSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusCoinSprGrp = SprCreate(1, 5);
    SprAnimSet(islandStatusCoinSprGrp, 0, islandStatusCoinSprRes, 0);
    HuSprAnmModeSet(islandStatusCoinSprGrp, 0, 1);
    SprPrioSet(islandStatusCoinSprGrp, 0, 0x11);
    SprAttrSet(islandStatusCoinSprGrp, 0, 0x1000);
    SprPosSet(islandStatusCoinSprGrp, 0, 0xE2, 0x22);
    HuSprAnmSpeedSet(islandStatusCoinSprGrp, 0, 0.0f);
    GMesFontMesCreate(islandStatusCoinStr, "X", 0, -1, -1);
    SprPosSet(D_800D857C, 0, 0xFC, 0x22);
    file = DataRead(0x7C);
    islandStatusCoinNumSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusCoinNumSprGrp = SprCreate(2, 5);
    
    for (i = 0; i < 2; i++) {
        SprAnimSet(islandStatusCoinNumSprGrp, i, islandStatusCoinNumSprRes, 0);
        HuSprAnmModeSet(islandStatusCoinNumSprGrp, i, 1);
        SprPrioSet(islandStatusCoinNumSprGrp, i, 0xA);
        SprAttrSet(islandStatusCoinNumSprGrp, i, 0x1000);
        if (i == 0) {
            SprPosSet(islandStatusCoinNumSprGrp, 0, 0x10C, 0x22);
        } else {
            SprPosSet(islandStatusCoinNumSprGrp, i, i * 16, 0);
        }
    }

    islandStatusCoinProc = omAddPrcObj(islandStatus_CoinProc, 0, 0, 0);
    omPrcSetStatBit(islandStatusCoinProc, 0x80);
}

void islandStatus_Create(void) {
    islandStatus_LifeCreate();
    islandStatus_CoinCreate();
    islandStatus_WorldCreate();
}

void islandStatus_WorldKill(void) {
    GMesKillAllSpr(islandStatusWorldStr);
    GMesKillAllSpr(islandStatusWorldDashStr);
    SprAnimKill(islandStatusWorldSprRes);
    SprKill(islandStatusWorldSprGrp);
    EndProcess(islandStatusWorldProc);
}

void islandStatus_LifeKill(void) {
    SprAnimKill(islandStatusFaceSprRes);
    SprKill(islandStatusFaceSprGrp);
    GMesKillAllSpr(islandStatusLifeStr);
    SprAnimKill(islandStatusLifeNumSprRes);
    SprKill(islandStatusLifeNumSprGrp);
    SprAnimKill(islandStatusLifeMarkSprRes);
    SprKill(islandStatusLifeMarkSprGrp);
    EndProcess(islandStatusLifeProc);
}


void islandStatus_CoinKill(void) {
    GMesKillAllSpr(islandStatusCoinStr);
    SprAnimKill(islandStatusCoinNumSprRes);
    SprKill(islandStatusCoinNumSprGrp);
    SprAnimKill(islandStatusCoinSprRes);
    SprKill(islandStatusCoinSprGrp);
    EndProcess(islandStatusCoinProc);
}

void islandStatus_Kill(void) {
    islandStatus_LifeKill();
    islandStatus_CoinKill();
    islandStatus_WorldKill();
}

// const char D_800CB2A4[] = "X";
const char pad_54120[] = "\0\0\0\0\0";
