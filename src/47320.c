// The banners of the board: whose turn it is, the kind of minigame and the last turns.
// Mario Party 2: the MBTelop functions.

#include "common.h"
#include "47320.h"

// Memory of the processes that show a banner.
typedef struct TelopWork {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 type; // player, or a banner of its own
    /* 0x08 */ char unk8[8];
} TelopWork; // sizeof 0x10

extern s16 mbTelopMgTypeMesNo;
extern u8 mbTelopStat;
extern Vec2s mbTelopPlayerSprRes;
extern omObjData* mbTelopPlayerObj;
extern omObjData* mbTelopLast5Obj;
extern GAMEMES mbTelopMgTypeMes[];
extern s16 mbTelopLast5StrGId3[];
extern s16 mbTelopLast5StrNo3;
extern s16 mbTelopLast5StrGId[];
extern s16 mbTelopLast5StrNo[];
extern s16 mbTelopLast5StrGId2[];
extern GAMEMES mbTelopLast5Str[];
extern GAMEMES mbTelopLast5Str2[];
extern GAMEMES mbTelopLast5Str3[];
extern s16 mbTelopMgTypeSprGrp[];
extern s32 mbTelopStartTime;
extern s32 nnRetraceCount;


enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

// Forget all banner sprites and objects. Run at board setup.
void MBTelopInit(void) {
    mbTelopMgTypeMesNo = -1;
    mbTelopStat = 0;
    mbTelopPlayerSprGrp = -1;
    mbTelopPlayerSprRes.x = mbTelopPlayerSprRes.y = -1;
    mbTelopPlayerObj = 0;
    mbTelopLast5Obj = 0;
}

// Free whatever banner sprites and objects still exist. Run when the board closes.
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

char *mbTelopMgTypeNameTbl[] = { "4PLAYER  GAME", "  1  VS  3  GAME", "  2  VS  2  GAME", "1PLAYER  GAME" };
char *mbTelopLast5MesTbl[] = { "LAST", "TURNS", "TURN" };
s8 mbTelopMgTypeOfsXTbl[] = { 0, -8, -8 };
s8 mbTelopCharOfsXTbl[] = { 84, 84, 80, 80, 84, 84 };
s8 mbTelopOtherOfsX = 84;

s16 mbTelopLast5PosTbl[][2] = {
    { 80, 88 },
    { 240, 88 },
    { 155, 88 },
    { 104, 88 },
    { 216, 88 },
    { 640, 480 }
};

// Last turns banner: pulse the number (state 0), fade out (1), or delete the sprites and itself (2).
void MBTelopLast5Main(omObjData* obj) {
    s32 i;
    
    switch (obj->work[0]) {
    case 0:
        obj->rot.x =  obj->rot.x + 30.0f;
        obj->scale.x = sinf(obj->rot.x * (M_PI/180)) * 0.5f + 1.0f;
        
        for (i = 1; (((mbTelopTurnsLeft + 1) / 10) + 1) >= i; i++) {
            SprScaleSet(mbTelopLast5StrGId3[mbTelopLast5StrNo3], i, obj->scale.x, obj->scale.x);
        }
        
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -=  360.0f;
        }

        return;
    case 1:
        
        for (i = 1; (((mbTelopTurnsLeft + 1) / 10) + 1) >= i; i++) {
            HuSprAlphaSet(mbTelopLast5StrGId3[mbTelopLast5StrNo3], i, obj->work[1]);
        }

        for (i = 1; i < 5; i++) {
            HuSprAlphaSet(mbTelopLast5StrGId[mbTelopLast5StrNo[0]], i, obj->work[1]);
            HuSprAlphaSet(mbTelopLast5StrGId2[mbTelopLast5StrNo[1]], i, obj->work[1]);
        }

        obj->work[1] -=  0xA;
        
        if (obj->work[1] == 0) {
            obj->work[0] = 2;
            return;
        }
        break;
    case 2:
        GMesKillAllSpr(mbTelopLast5Str);
        GMesKillAllSpr(mbTelopLast5Str2);
        GMesKillAllSpr(mbTelopLast5Str3);
        mbTelopLast5Obj = 0;
        omDelObj(obj);
        break;
    }
}

// The banner of a turn: grow it, hold it until a button (or a time limit), then remove it.
void MBTelopPlayerMain(omObjData *obj) {
    s32 i;

    switch (obj->work[0]) {
        case 0:
            obj->scale.x += 0.2f;
            SprScaleSet(mbTelopPlayerSprGrp, 0, obj->scale.x, obj->scale.x);
            if (obj->scale.x >= 1.0f) {
                obj->work[0] = 1;
                obj->work[1] = 12;
            }
            break;
        case 1:
            if (obj->work[3] == 6) {
                obj->work[1]--;
                for (i = 0; i < 4; i++) {
                    if (!(GwPlayer[i].flags & PLAYER_IS_CPU)) {
                        break;
                    }
                }
                if (i != 4) {
                    for (i = 0; i < 4; i++) {
                        if (!(GwPlayer[i].flags & PLAYER_IS_CPU) && (ContBtnTrg[GwPlayer[i].port] & (A_BUTTON | B_BUTTON))) {
                            obj->work[0] = 2;
                        }
                    }
                } else if (obj->work[1] == 0) {
                    obj->work[0] = 2;
                }
                if (obj->work[2] == 0) {
                    SprPosSet(mbTelopPlayerSprGrp, 0, 160, (s32)(sinf(obj->rot.x * 0.017453292519943295) * 5.0f + 0.5f) + 120);
                    obj->rot.x += 10.0f;
                    if (obj->rot.x >= 360.0f) {
                        obj->rot.x -= 360.0f;
                    }
                } else {
                    obj->work[2]--;
                }
            } else {
                if (obj->work[1] != 0) {
                    obj->work[1]--;
                } else if ((GwPlayer[obj->work[3]].flags & PLAYER_IS_CPU) || (ContBtnTrg[GwPlayer[obj->work[3]].port] & (A_BUTTON | B_BUTTON))) {
                    obj->work[0] = 2;
                }
            }
            break;
        case 2:
            SprKill(mbTelopPlayerSprGrp);
            SprAnimKill(mbTelopPlayerSprRes.x);
            mbTelopPlayerSprGrp = -1;
            mbTelopPlayerSprRes.x = -1;
            if (mbTelopLast5Obj != NULL) {
                GMesKillAllSpr(&mbTelopLast5Str);
                GMesKillAllSpr(&mbTelopLast5Str2);
                GMesKillAllSpr(&mbTelopLast5Str3);
                omDelObj(mbTelopLast5Obj);
                mbTelopLast5Obj = NULL;
            }
            mbTelopPlayerObj = NULL;
            omDelObj(obj);
            break;
    }
}

// The sliding banner: it swings in from the right, waits, and leaves to the left once it was sent away.
void sMBTelopPlayerSlideMain(omObjData *obj) {
    s32 count;

    count = 2;
    if (mbTelopPlayerSlideEndF == 0) {
        count = 1;
    }
    while (count != 0) {
        obj->trans.y += 2.0f * sinf(obj->work[0] * 2 * 0.017453292519943295);
        obj->work[0] += 4;
        if (obj->work[0] >= 180) {
            obj->work[0] -= 180;
        }
        if (obj->work[3] != 0) {
            if (obj->rot.z < 20.0f) {
                obj->rot.z += 2.0f;
            }
        } else if (obj->work[1] >= 90) {
            if (obj->rot.z > -10.0f) {
                obj->rot.z -= sinf((obj->work[1] - 90) * 2 * 0.017453292519943295);
            }
        } else if (obj->rot.z < 10.0f) {
            obj->rot.z += sinf(obj->work[1] * 2 * 0.017453292519943295);
        }
        if (mbTelopPlayerSlideEndF != 0 && obj->work[1] < 4) {
            if (obj->work[3] == 0) {
                PlaySound(0x33);
            }
            obj->work[3] = 1;
        }
        if (obj->work[1] >= 90) {
            obj->trans.x -= 2.0f * sinf(obj->work[1] * 2 * 0.017453292519943295);
            obj->work[2] = 2;
        } else {
            obj->trans.x -= sinf(obj->work[1] * 2 * 0.017453292519943295) * obj->work[2];
            if (obj->work[3] == 0 && obj->work[2] >= 3) {
                obj->work[2]--;
            } else if (obj->work[3] == 1) {
                obj->work[2] += 2;
            }
        }
        obj->work[1] += 4;
        if (obj->work[1] >= 180) {
            obj->work[1] -= 180;
        }
        count--;
        if (obj->trans.x <= -240.0f) {
            omDelObj(obj);
            mbTelopPlayerObj = NULL;
            SprKill(mbTelopPlayerSprGrp);
            SprAnimKill(mbTelopPlayerSprRes.x);
            SprAnimKill(mbTelopPlayerSprRes.y);
            mbTelopStat = 0;
            return;
        }
    }
    SprRotSet(mbTelopPlayerSprGrp, 1, obj->rot.z);
    SprPosSet(mbTelopPlayerSprGrp, 0, (s32) obj->trans.x + 84, (s32) obj->trans.y - 35);
}

// Send the sliding banner away.
void MBTelopPlayerSlideEnd(void) {
    mbTelopPlayerSlideEndF = 1;
}

// The banner of the kind of minigame bobs up and down in its place.
void sMBTelopMgTypeWaitMain(omObjData* obj) {
    obj->trans.y = 74.0f - (sinf((obj->rot.y * (M_PI/180))) * 5.0f);
    obj->rot.y += 8.0f;
    
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -=  360.0f;
    }
    
    SprPosSet(mbTelopMgTypeSprGrp[mbTelopMgTypeMesNo], 0, (obj->trans.x + obj->rot.x), obj->trans.y);
    SprPosSet(mbTelopPlayerSprGrp, 0, (s32)obj->trans.x + 0x54, (s32)obj->trans.y - 0x23);
}

// The banner of the kind of minigame slides in from the right.
void sMBTelopMgTypeInMain(omObjData* obj) {
    obj->trans.x -= 19.0f;
    
    if (obj->trans.x == 80.0f) {
        obj->func_ptr = &sMBTelopMgTypeWaitMain;
        mbTelopStartTime = nnRetraceCount;
        obj->scale.x = obj->trans.x;
        obj->scale.y = obj->trans.y;
        obj->rot.y = 0.0f;
    }
    
    SprPosSet(mbTelopMgTypeSprGrp[mbTelopMgTypeMesNo], 0, obj->trans.x + obj->rot.x, obj->trans.y);
    SprPosSet(mbTelopPlayerSprGrp, 0, (s32)obj->trans.x + 0x54, (s32) obj->trans.y - 0x23);
}

// Make the sprites of a sliding banner with the picture of a player (-1, 4 and 5 have pictures of their own).
void sMBTelopSprCreate(s32 playerNo) {
    void* data;
    u16 fileTbl[] = {0x0016, 0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E};

    if (playerNo == -1) {
        playerNo = 0;
    } else if (playerNo == 4) {
        playerNo = 7;
    } else if (playerNo == 5) {
        playerNo = 8;
    } else {
        playerNo = GwPlayer[playerNo].character + 1;
    }
    
    mbTelopPlayerSprGrp = SprCreate(2, 5);
    HuSprParentSet(mbTelopPlayerSprGrp, 0, -1);
    HuSprParentSet(mbTelopPlayerSprGrp, 1, 0);
    data = DataRead(0xA0015);
    mbTelopPlayerSprRes.x = SprAnimRead(data);
    DataClose(data);
    data = DataRead(fileTbl[playerNo] + 0xA0000);
    mbTelopPlayerSprRes.y = SprAnimRead(data);
    DataClose(data);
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

// Make the sliding banner of a player.
void MBTelopPlayerSlideCreate(s32 playerNo) {
    omObjData* obj;

    if (!(mbTelopStat & 4)) {
        sMBTelopSprCreate(playerNo);
        obj = omAddObj(-0x8000, 0, 0, -1, &sMBTelopPlayerSlideMain);
        mbTelopPlayerObj = obj;
        obj->trans.x = 380.0f;
        obj->trans.y = 100.0f;
        
        if (playerNo >= 4) {
            obj->rot.x = mbTelopOtherOfsX;
        } else {
            obj->rot.x = mbTelopCharOfsXTbl[GwPlayer[playerNo].character];
        }

        obj->mdlcnt = 0;
        obj->rot.z = 0.001f;
        obj->work[0] = 0;
        obj->work[1] = 0x2D;
        obj->work[2] = 0x2D;
        obj->work[3] = 0;
        mbTelopStartTime = 0;
        mbTelopStat = 0x15;
        mbTelopPlayerSlideEndF = 0;
        PlaySound(0x32);
    }
}

// Extra banner for the last turns.
void MBTelopLast5Create(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (i != 2) {
            if (i == 1 && mbTelopTurnsLeft == 0) {
                mbTelopLast5StrNo[i] = GMesFontMesCreate(&mbTelopLast5Str[i], mbTelopLast5MesTbl[2], 1, -1, -1);
            } else {
                mbTelopLast5StrNo[i] = GMesFontMesCreate(&mbTelopLast5Str[i], mbTelopLast5MesTbl[i], 1, -1, -1);
            }
        } else {
            sprintf(mbTelopLast5NumStr, "%d", mbTelopTurnsLeft + 1);
            mbTelopLast5StrNo[i] = GMesFontMesCreate(&mbTelopLast5Str[i], mbTelopLast5NumStr, 1, -1, -1);
        }
        if (mbTelopTurnsLeft == 0) {
            SprPosSet(mbTelopLast5Str[i].strGId[mbTelopLast5StrNo[i]], 0, mbTelopLast5PosTbl[i + 3][0], mbTelopLast5PosTbl[i + 3][1]);
        } else {
            SprPosSet(mbTelopLast5Str[i].strGId[mbTelopLast5StrNo[i]], 0, mbTelopLast5PosTbl[i][0], mbTelopLast5PosTbl[i][1]);
        }
    }
    mbTelopLast5Obj = omAddObj(0x8000, 0, 0, -1, MBTelopLast5Main);
    mbTelopLast5Obj->rot.x = 0.0f;
    mbTelopLast5Obj->work[0] = 0;
}

// Makes the turn banner for a player. 6 and 7 are banners with a picture of their own.
void MBTelopPlayerCreate(s32 playerNo) {
    omObjData* obj;
    void* file;
    u16 copyTempTest[] = {0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x001C, 0x001D};

    mbTelopPlayerSprGrp = SprCreate(1, 5);
    
    if (playerNo == 6) {
        file = DataRead(copyTempTest[6] | 0xA0000);
    } else {
        file = DataRead(copyTempTest[GwPlayer[playerNo].character] | 0xA0000);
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
    obj->work[3] = playerNo;
}

// Not 0 while the sliding banner is on the screen.
s32 MBTelopPlayerSlideStatGet(void) {
    return mbTelopStat & 4;
}

// Delete the turn banner at once.
void MBTelopPlayerKill(void) {
    SprKill(mbTelopPlayerSprGrp);
    SprAnimKill(mbTelopPlayerSprRes.x);
    SprAnimKill(mbTelopPlayerSprRes.y);
    omDelObj(mbTelopPlayerObj);
    mbTelopPlayerObj = NULL;
    mbTelopStat &= ~0x3C;
}

// Make the banner with the kind of the coming minigame, and the list of minigames with it.
void MBTelopMgTypeCreate(s32 onePlayerF) {
    s32 mgType;

    if (!(mbTelopStat & 4) && ((mgType = MBStatusMgTypeGet(), (((~mgType == 0) | (onePlayerF != 0)) == 0)) || (mgType = 3, (onePlayerF != 0)))) {
        sMBTelopSprCreate(-1);
        mbTelopMgTypeMesNo = GMesFontMesCreate(mbTelopMgTypeMes, mbTelopMgTypeNameTbl[mgType], 0, 0, 0);
        SprPosSet(mbTelopMgTypeSprGrp[mbTelopMgTypeMesNo], 0, 0x1C0, 0x4A);
        mbTelopPlayerObj = omAddObj(-0x8000, 0, 0, -1, &sMBTelopMgTypeInMain);
        mbTelopPlayerObj->trans.x = 384.0f;
        mbTelopPlayerObj->trans.y = 74.0f;
        mbTelopPlayerObj->rot.x = mbTelopMgTypeOfsXTbl[mgType];
        mbTelopStartTime = 0;
        mbTelopStat = 54;
        
        if (mgType == 3) {
            MBMgCallListCreate(3);
        } else {
            MBMgCallListCreate(-1);
        }
        
        PlaySound(0x32);
    }
}

// Not 0 while the banner with the kind of minigame is on the screen.
s32 MBTelopMgTypeStatGet(void) {
    return mbTelopStat & 0xC;
}

// Remove the banner with the kind of minigame.
void MBTelopMgTypeKill(void) {
    SprKill(mbTelopPlayerSprGrp);
    SprAnimKill(mbTelopPlayerSprRes.x);
    SprAnimKill(mbTelopPlayerSprRes.y);
    omDelObj(mbTelopPlayerObj);
    mbTelopPlayerObj = NULL;
    GMesKillAllSpr(mbTelopMgTypeMes);
    mbTelopStat &= ~0x3C;
}

// Shows the banner for a turn that belongs to no player.
void sMBTelopKoopaProc(void) {
    TelopWork* work;

    work = HuPrcCurrentGet()->user_data;
    while (1) {
        switch (work->state) {
        case 0:
            MBTelopPlayerCreate(work->type);
            work->state++;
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

// Starts the process that shows the banner after the last turn.
Process* MBTelopGameEndCreate(void) {
    Process* process;
    TelopWork* work;

    process = omAddPrcObj(sMBTelopKoopaProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(TelopWork));
    process->user_data = work;
    work->state = 0;
    work->type = 6;
    return process;
}

// Unused in the game: starts the process that shows banner 5.
Process* func_80047EAC(void) {
    Process* process;
    TelopWork* work;

    process = omAddPrcObj(sMBTelopKoopaProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(TelopWork));
    process->user_data = work;
    work->state = 0;
    work->type = 5;
    return process;
}

// Start of turn: play a sound, show the player's banner (and the last turns one for player 0 with 0 to 4 or 9 turns left), then end.
void MBTelopMain(void) {
    TelopWork* data = HuPrcCurrentGet()->user_data;
    
    while (1) {  
        switch (data->state) {
        case 0:
            PlaySound(0x5A);
            if (data->type == 0) {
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
            MBTelopPlayerCreate(data->type);
            data->state++;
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

// Show the banner for a player's turn (with the last turns banner when due).
Process* MBTelopCreate(s32 playerNo) {
    Process* proc;
    TelopWork* telopData;

    proc = omAddPrcObj(MBTelopMain, 0, 0, 0x40);
    telopData = HuMemMemoryAlloc(proc->heap, sizeof(TelopWork));
    proc->user_data = telopData;
    telopData->state = 0;
    telopData->type = playerNo;
    return proc;
}

// Process for the announcement of the last turns alone.
void sMBTelopLast5Proc(void) {
    TelopWork* work;

    work = HuPrcCurrentGet()->user_data;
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
            work->state = 1;
    }

    while (1) {
        switch (work->state) {
            case 0:
                PlaySound(0x59);
                MBTelopLast5Create();
                work->state += 1;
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

// Unused in the game: starts the announcement of the last turns alone.
Process* MBTelopLast5ProcCreate(void) {
    Process* proc;
    TelopWork* data;

    proc = omAddPrcObj(sMBTelopLast5Proc, 0, 0, 64);
    data = HuMemMemoryAlloc(proc->heap, sizeof(TelopWork));
    proc->user_data = data;
    data->state = 0;
    return proc;
}
