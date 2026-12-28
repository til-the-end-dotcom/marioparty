// Musical Mushroom: the main function, and the creation of the stage, the mushrooms and the players.

#include "MusicalMushroom.h"

typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0x16]; s8 unk_52; char pad_53[3]; u8 padNo; char pad_57; u8 playerNo; char pad_59[0x4B]; f32 unk_A4; } PlayerWork;
typedef struct { omObjData *obj; PlayerWork *work; } PlayerData;
extern PlayerData musicalMushroom_PlayerTbl[];

extern s32 musicalMushroom_FadeModelF;
extern u32 musicalMushroom_OpeningState;
extern u32 musicalMushroom_OpeningTime;
extern u32 musicalMushroom_ResultTimer;
extern s32 musicalMushroom_ResultMesF;
extern u32 musicalMushroom_TimeLeft;
extern s32 musicalMushroom_DispAttrF;
extern s32 musicalMushroom_ExitState;
extern u32 musicalMushroom_ExitTimer;
extern s32 musicalMushroom_StopWaitMax;
extern s32 musicalMushroom_ResultF;
extern s32 musicalMushroom_FirstPlayer;
extern u16 musicalMushroom_EndF;
extern s32 musicalMushroom_TreasurePlayer;
extern s32 musicalMushroom_WinPlayer;
extern omObjData *musicalMushroom_TreeObj[];
typedef struct { char pad_00[0x58]; s8 playerNo; } PlayerNoWork;
void musicalMushroom_Dummy(void);
void musicalMushroom_WinCameraInit(omObjData *arg0);
u8 musicalMushroom_PlayerStandCheck(u16);

// Runs the phases of the minigame.
void musicalMushroom_Main(omObjData *obj) {
    s32 i;
    s32 moveF;

    MgPlayStatUpdate();
    musicalMushroom_Dummy();
    switch (mgPlayStat) {
        case 0:
            switch (musicalMushroom_StartState) {
                case 0:
                    if (WipeStatGet() == 0) {
                        if (musicalMushroom_OpeningState < 2) {
                            if (musicalMushroom_OpeningState == 0) {
                                PlaySound(418);
                                musicalMushroom_OpeningState = 1;
                            }
                            if (musicalMushroom_OpeningTime == 32) {
                                for (i = 0; i < 9; i++) {
                                    Hu3DModelAttrChange(musicalMushroom_TreeObj[i]->model[0], 4, 4);
                                    Hu3DModelAttrChange(musicalMushroom_TreeObj[i]->model[1], 4, 0);
                                }
                            }
                            if (musicalMushroom_OpeningTime < 16) {
                                musicalMushroom_FadeModelF = 1;
                            }
                            if (musicalMushroom_OpeningTime-- != 0) {
                                break;
                            }
                            GMesCreate(0);
                            musicalMushroom_OpeningState = 2;
                        }
                        if (GMesStatAllGet() == 0) {
                            PlayMusic(29);
                            GMesCreate(8, 30, 160, 24);
                            musicalMushroom_StartState = 1;
                        }
                    }
                    break;
                case 2:
                    if (musicalMushroom_StartState == 2 && musicalMushroom_CircleAngle[musicalMushroom_FirstPlayer] >= musicalMushroom_StopAngle) {
                        HuAudSeqFadeOut(5);
                        musicalMushroom_StartState = 3;
                    }
                    break;
            }
            break;
        case 1:
            if (musicalMushroom_TimeLeft < 29) {
                if (musicalMushroom_TreasurePlayer == -1) {
                    musicalMushroom_EndF = 1;
                    moveF = 0;
                    for (i = 0; i < MgPlayerNum; i++) {
                        if (musicalMushroom_PlayerStandCheck(i) == 0) {
                            moveF = 1;
                        }
                    }
                    if (moveF == 0 || --musicalMushroom_StopWaitMax == 0) {
                        musicalMushroom_ResultF = 1;
                        MgPlayStatFinishSet();
                    }
                }
            } else {
                GMesTimerValueSet(musicalMushroom_TimeLeft / 30);
                musicalMushroom_TimeLeft--;
                if (musicalMushroom_DispAttrF == 0) {
                    musicalMushroom_DispAttrF = 1;
                    Hu3DModelAttrChange(obj->model[0], 0x1C00, 0x400);
                    HmfModelData[obj->model[0]].hmf->sortNo = 0;
                }
            }
            break;
        case 2:
            if (musicalMushroom_ResultF == 0) {
                break;
            }
            Hu3DModelAttrChange(obj->model[0], 0x1C00, 0);
            HmfModelData[obj->model[0]].hmf->sortNo = 0;
            if (musicalMushroom_WinPlayer == 4) {
                MgSeStopAll();
                for (i = 0; i < MgPlayerNum; i++) {
                    if (musicalMushroom_TreasurePlayer == i) {
                        musicalMushroom_WinPlayer = i;
                        if (_CheckFlag(FLAG_ISLAND) == 0) {
                            PlayMusic(50);
                            MgPlayerMotionSet(musicalMushroom_PlayerTbl[i].obj, 13);
                        }
                    } else if (_CheckFlag(FLAG_ISLAND) == 0) {
                        MgPlayerMotionSet(musicalMushroom_PlayerTbl[i].obj, 14);
                    }
                    MgPlayerMotionUpdate(musicalMushroom_PlayerTbl[i].obj);
                }
                if (musicalMushroom_WinPlayer != 4) {
                    GwPlayer[((PlayerNoWork *) MgPlayerObjs[musicalMushroom_WinPlayer]->data)->playerNo].coins_mg += 10;
                    if (_CheckFlag(FLAG_ISLAND) == 0) {
                        omAddObj(10, 0, 0, -1, musicalMushroom_WinCameraInit);
                    }
                } else {
                    musicalMushroom_WinPlayer = 5;
                }
            }
            if (musicalMushroom_WinPlayer == 5 || ++musicalMushroom_ResultTimer > 20) {
                if (musicalMushroom_ResultMesF == 0) {
                    musicalMushroom_ResultMesF = 1;
                    if (musicalMushroom_WinPlayer != 5) {
                        if (_CheckFlag(FLAG_ISLAND) == 0) {
                            CharFXPlayPlayer(1105, musicalMushroom_WinPlayer);
                            GMesCreate(4, GwPlayer[musicalMushroom_WinPlayer].character);
                        }
                    } else {
                        GMesTimerEnd();
                        GMesCreate(_CheckFlag(FLAG_ISLAND) != 0 ? 2 : 16);
                    }
                }
                if (musicalMushroom_WinPlayer == 5) {
                    if (GMesStatAllGet() != 0 && !(GMesStatAllGet() & 2)) {
                        break;
                    }
                    if (musicalMushroom_WinPlayer == 5 && _CheckFlag(FLAG_ISLAND) == 0) {
                        PlayMusic(52);
                    }
                }
                MgPlayStatExitSet();
            }
            break;
        case 3:
            switch (musicalMushroom_ExitState) {
                case 0:
                    if (_CheckFlag(FLAG_ISLAND) != 0) {
                        if (GMesWait() == 1) {
                            break;
                        }
                    } else if (musicalMushroom_WinPlayer != 5) {
                        if (++musicalMushroom_ExitTimer < 84) {
                            break;
                        }
                    } else {
                        if (++musicalMushroom_ExitTimer < 95) {
                            break;
                        }
                    }
                    InitFadeOut(0, 20);
                    musicalMushroom_ExitState = 1;
                    break;
                case 1:
                    if (WipeStatGet() == 0) {
                        Hu3DBGColorSet(0, 0, 0);
                        omOvlReturnEx(1);
                    }
                    break;
            }
            break;
    }
}

// Creates the stage and chooses when the music stops.
void musicalMushroom_StageCreate(omObjData* obj) {
    u32 angle;
    u32 random;
    unkGlobalStruct_02* work;
    u32 angleMin;
    u32 angleMax;

    obj->model[0] = ModelRead(0x1D0000, 0x299);
    obj->trans.x = obj->trans.y = obj->trans.z = 0;
    obj->data = HuMemAllocTag(sizeof(unkGlobalStruct_02), 31000);
    work = obj->data;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    obj->func_ptr = &musicalMushroom_Main;
    random = rand8() % 100;
    angleMin = 140;
    
    if (random < 20) {
        angleMax = 200;
    } else {
        angleMin = 200;
        if (random < 80) {
            angleMax = 270;
        } else {
            angleMin = 270;
            angleMax = 360;
        }
    }
    
    angle = (rand8() << 8) | rand8();
    angle = angleMin + (angle % (angleMax - angleMin)); //phi_s1 - phi_s2 will always be 60, 70, or 90
    
    musicalMushroom_StopAngle = angle;
    work->unk_04 = 1;
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorTiltScaleSet(obj, 20.0f);
    work->unk_05 = 0;
}

extern u16 musicalMushroom_SpriteAnim;

// Used only by PlayerSpriteCreate.
s32 musicalMushroom_SpriteCreate(s32 dataNum, s32 attr, s32 arg2, u16 reuseF) {
    void *data;
    s16 id;

    if (reuseF == 0) {
        data = DataRead(dataNum);
        id = HmfSprModelCreate(data, (u16) attr, arg2);
        musicalMushroom_SpriteAnim = HmfSprData[id].texture;
        HuMemDirectFree(data);
    } else {
        id = HmfSprModelCreate((void *) -1, (u16) attr, arg2);
        if (id != -1) {
            HmfSprData[id].texture = musicalMushroom_SpriteAnim;
        }
    }
    return (u16) id;
}

typedef struct PlayerSpr {
    char unk_00[0x21];
    u8 spriteNos[1];
} PlayerSpr;
void HmfSprAttrChange(u8 spr, s32 arg1, s32 arg2);

// Unused in the game.
void musicalMushroom_PlayerSpriteCreate(omObjData *obj, u8 index, s32 dataNum, s32 attr, s32 arg4, u16 reuseF) {
    PlayerSpr *work = (PlayerSpr *)obj->data;
    s32 spr = musicalMushroom_SpriteCreate(dataNum, attr, arg4, reuseF);
    u16 no = (u8)spr;

    obj->model[index] = HmfSprData[no].model;
    work->spriteNos[index] = spr;
    HmfModelObjAttrSet(HmfSprData[no].model, 0x70000000, 0x70000000);
    HmfSprAttrChange(spr, 4, 4);
}

void musicalMushroom_TreasureMain(omObjData *arg0);

void musicalMushroom_TreasureInit(omObjData *obj) {
    obj->func_ptr = musicalMushroom_TreasureMain;
}

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} ObjPos;
typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 floorNo;
} BigMushroomWork;

// Loads the big mushroom in the middle of the circle.
void musicalMushroom_BigMushroomCreate(omObjData *obj, void *pos) {
    ObjPos *posPtr = pos;
    BigMushroomWork *work;

    *obj->model = ModelRead(0x1D0001, 0x899);
    obj->trans.x = posPtr->x;
    obj->trans.y = posPtr->y;
    obj->trans.z = posPtr->z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    MgFloorSlowdownSet(obj, 0.5f);
    work->unk_04 = 1;
    work->floorNo = 1;
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgObjFlagSet(obj, 4, 0.0f);
}

typedef struct { s32 unk_00; s8 unk_04; s8 floorNo; char pad_06[0x26]; } MushroomWork;
extern s32 musicalMushroom_MushroomModel;
extern Vec musicalMushroom_MushroomPos[];

// One of the mushrooms in the circle.
void musicalMushroom_MushroomCreate(omObjData *obj, s32 no, f32 angle) {
    MushroomWork *work;

    if (musicalMushroom_MushroomModel == 0x80) {
        obj->model[0] = ModelRead(0x1D0002, 0x899);
        musicalMushroom_MushroomModel = obj->model[0];
    } else {
        obj->model[0] = Hu3DModelLink((s16) musicalMushroom_MushroomModel);
    }
    obj->trans.x = sindf(angle) * 390.0f;
    obj->trans.z = cosdf(angle) * 390.0f;
    obj->trans.x += 0.0f;
    obj->trans.z += 475.0f;
    musicalMushroom_MushroomPos[no].x = obj->trans.x;
    musicalMushroom_MushroomPos[no].y = 0.0f;
    musicalMushroom_MushroomPos[no].z = obj->trans.z;
    work = obj->data = HuMemAllocTag(0x2C, 0x7918);
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    MgFloorSlowdownSet(obj, 0.5f);
    work->unk_04 = 1;
    work->floorNo = no + 2;
    MgObjFlagSet(obj, 4, 0.0f);
}

typedef struct { s32 motion[6]; } WinMotions;
void MgPlayerHeightSet(omObjData *arg0, f32 arg1);
void MgPlayerPunchReachSet(omObjData *arg0, f32 arg1);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void musicalMushroom_ComInit(omObjData *);
void musicalMushroom_PlayerMain(omObjData *arg0);

// Loads the character with the motions and sets the start values.
void musicalMushroom_PlayerCreate(omObjData *obj, s32 file, s32 modelFile, u16 playerNo, f32 angle) {
    WinMotions motions = { { 15, 56, 56, 56, 15, 56 } };
    PlayerWork *work;

    MgShadowTypeSet(0);
    MgPlayerCreate(obj, file, modelFile, playerNo, 0xA99, 0xA99);
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    obj->model[6] = LoadFormFile(0x1B, 0xA8D);
    obj->model[5] = LoadFormFile(0x1C, 0xA8D);
    obj->model[7] = LoadFormFile(0x1E, 0xA8D);
    obj->model[8] = LoadFormFile(0x1D, 0xA8D);
    work = obj->data;
    MgPlayerMotionRegisterData(obj, 0, file, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, file | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, file | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, file | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, file | 5, 1, 19);
    MgPlayerMotionRegisterData(obj, 8, file | 9, 1, 29);
    MgPlayerMotionRegisterData(obj, 13, file | motions.motion[GwPlayer[playerNo].character], 1, 120);
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 14, file | 0x10, 1, 120);
    } else {
        MgPlayerMotionRegisterData(obj, 14, file | 0x3C, 1, 120);
    }
    MgPlayerMotionRegisterData(obj, 17, file | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 18, file | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 21, file | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, file | 0x60, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, file | 0x61, 1, 0);
    MgPlayerMotionRegisterData(obj, 30, file | 0x63, 2, 0);
    MgPlayerMotionRegisterData(obj, 31, file | 0x64, 0, 0);
    MgPlayerMotionRegisterData(obj, 32, file | 0x67, 0, 0);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerHitFlagSet(obj, 5, 2);
    MgPlayerHitFlagSet(obj, 6, 2);
    MgPlayerHitFlagSet(obj, 7, 2);
    obj->work[0] = playerNo;
    obj->work[1] = 0;
    obj->work[2] = 0;
    musicalMushroom_ComInit(obj);
    obj->trans.x = sindf(angle) * 600.0f;
    obj->trans.z = cosdf(angle) * 600.0f;
    obj->trans.x += 0.0f;
    obj->trans.z += 475.0f;
    musicalMushroom_ShadowSet(obj, 1.0f, 0.0f, 1);
    obj->func_ptr = musicalMushroom_PlayerMain;
    work->unk_52 = 0;
    work->fallSpeed = 1000.0f;
    work->unk_A4 = 1.0f;
    work->playerNo = playerNo;
    work->padNo = GwPlayer[playerNo].port;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    musicalMushroom_PlayerTbl[playerNo].obj = obj;
    musicalMushroom_PlayerTbl[playerNo].work = work;
    MgPlayerMotionSet(obj, 2);
}

// Makes the model visible in 16 frames.
void musicalMushroom_FadeModelMain(omObjData *obj) {
    HmfData *hmf;
    s32 i;

    if (mgPlayStat == 0 && musicalMushroom_FadeModelF != 0) {
        hmf = HmfModelData[obj->model[0]].hmf;
        if (obj->work[0] != 0) {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            for (i = 0; i < hmf->objNum; i++) {
                hmf->objs[i].tpLvl = (16.0f - obj->work[0]) / 16.0f * 255.0f;
            }
            obj->work[0]--;
        } else {
            for (i = 0; i < hmf->objNum; i++) {
                hmf->objs[i].tpLvl = 0xFF;
            }
        }
    }
}

extern s32 musicalMushroom_FadeModel;

// One of five models on the ground that are invisible in the opening.
void musicalMushroom_FadeModelCreate(omObjData *obj, Vec *pos, Vec *scale) {
    HmfData *hmf;
    s32 i;

    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    if (musicalMushroom_FadeModel == 0x80) {
        obj->model[0] = LoadFormFile(0x1D0005, 0x1A8D);
        musicalMushroom_FadeModel = obj->model[0];
        HmfModelObjAttrSet(obj->model[0], 0x10000, 0x10000);
        hmf = HmfModelData[obj->model[0]].hmf;
        for (i = 0; i < hmf->matNum; i++) {
            hmf->materials[i].attr |= 5;
            hmf->materials[i].tpLvl = 0;
        }
        Hu3DModelRemakeStatic(obj->model[0]);
        Hu3DModelDynamicFree(obj->model[0]);
    } else {
        obj->model[0] = Hu3DModelLink((s16) musicalMushroom_FadeModel);
    }
    obj->func_ptr = musicalMushroom_FadeModelMain;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    obj->scale.x = scale->x;
    obj->scale.y = scale->y;
    obj->scale.z = scale->z;
    obj->work[0] = 16;
}

typedef struct {
    /* 0x00 */ s16 model;
    /* 0x02 */ u16 model2;
} TreeModels;
extern s32 musicalMushroom_TreeModel;
extern s32 musicalMushroom_TreeModel2;

// One of nine trees. The second model is shown after the opening.
void musicalMushroom_TreeCreate(omObjData *obj, void *pos) {
    ObjPos *posPtr = pos;
    f32 posZ;
    void *data;

    data = HuMemAllocTag(0xE8, 0x7918);
    obj->data = data;
    memset(data, 0, 0xE8);
    if (musicalMushroom_TreeModel == 0x80) {
        ((TreeModels *) obj->model)->model = LoadFormFile(0x1D0004, 0x1E19);
        ((TreeModels *) obj->model)->model2 = LoadFormFile(0x1D0004, 0x1E9D);
        musicalMushroom_TreeModel = (s32) ((TreeModels *) obj->model)->model;
        musicalMushroom_TreeModel2 = (s32) (s16) ((TreeModels *) obj->model)->model2;
        obj->func_ptr = NULL;
    } else {
        ((TreeModels *) obj->model)->model = Hu3DModelLink((s16) musicalMushroom_TreeModel);
        ((TreeModels *) obj->model)->model2 = Hu3DModelLink((s16) musicalMushroom_TreeModel2);
        obj->func_ptr = NULL;
    }
    obj->trans.x = posPtr->x;
    obj->trans.y = posPtr->y;
    posZ = posPtr->z;
    obj->trans.z = posZ;
    Hu3DModelPosSet((s16) ((TreeModels *) obj->model)->model2, obj->trans.x, obj->trans.y, posZ);
    obj->scale.z = 0.7f;
    obj->scale.y = 0.7f;
    obj->scale.x = 0.7f;
    Hu3DModelScaleSet((s16) ((TreeModels *) obj->model)->model2, 0.7f, obj->scale.y, obj->scale.z);
}

void musicalMushroom_BigMushroomInit(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 475.0f);
    musicalMushroom_BigMushroomCreate((omObjData *) obj, posPtr);
}

void musicalMushroom_Mushroom1Init(omObjData *obj) {
    musicalMushroom_MushroomCreate(obj, 0, 0);
}

void musicalMushroom_Mushroom2Init(omObjData *obj) {
    musicalMushroom_MushroomCreate(obj, 1, 360.0f / (f32) (MgFloorObjNum - 2));
}

void musicalMushroom_Mushroom3Init(omObjData *obj) {
    musicalMushroom_MushroomCreate(obj, 2, 2.0f * (360.0f / (f32) (MgFloorObjNum - 2)));
}

void musicalMushroom_Mushroom4Init(omObjData *obj) {
    musicalMushroom_MushroomCreate(obj, 3, (360.0f / (f32) (MgFloorObjNum - 2)) * 3.0f);
}

void musicalMushroom_Mushroom5Init(omObjData *obj) {
    musicalMushroom_MushroomCreate(obj, 4, (360.0f / (f32) (MgFloorObjNum - 2)) * 4.0f);
}

void musicalMushroom_Mushroom6Init(omObjData *obj) {
    musicalMushroom_MushroomCreate(obj, 5, (360.0f / (f32) (MgFloorObjNum - 2)) * 5.0f);
}

extern u16 musicalMushroom_StartPlace[];
extern f32 musicalMushroom_StartAngleTbl[];

void musicalMushroom_Player1Init(s32 obj) {
    f32 angle;
    u8 charNo;

    angle = musicalMushroom_StartAngleTbl[musicalMushroom_StartPlace[0]];
    *musicalMushroom_CircleAngle = angle;
    charNo = GwPlayer[0].character;
    musicalMushroom_PlayerCreate((omObjData *) obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 0, angle);
}

extern u16 musicalMushroom_StartPlace2;
extern f32 musicalMushroom_CircleAngle2;

void musicalMushroom_Player2Init(s32 obj) {
    f32 angle;
    u8 charNo;

    angle = musicalMushroom_StartAngleTbl[musicalMushroom_StartPlace2];
    musicalMushroom_CircleAngle2 = angle;
    charNo = GwPlayer[1].character;
    musicalMushroom_PlayerCreate((omObjData *) obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 1, angle);
}

extern u16 musicalMushroom_StartPlace3;
extern f32 musicalMushroom_CircleAngle3;

void musicalMushroom_Player3Init(s32 obj) {
    f32 angle;
    u8 charNo;

    angle = musicalMushroom_StartAngleTbl[musicalMushroom_StartPlace3];
    musicalMushroom_CircleAngle3 = angle;
    charNo = GwPlayer[2].character;
    musicalMushroom_PlayerCreate((omObjData *) obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 2, angle);
}

extern u16 musicalMushroom_StartPlace4;
extern f32 musicalMushroom_CircleAngle4;

void musicalMushroom_Player4Init(s32 obj) {
    f32 angle;
    u8 charNo;

    angle = musicalMushroom_StartAngleTbl[musicalMushroom_StartPlace4];
    musicalMushroom_CircleAngle4 = angle;
    charNo = GwPlayer[3].character;
    musicalMushroom_PlayerCreate((omObjData *) obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 3, angle);
}

void musicalMushroom_FadeModel1Init(s32 obj) {
    Vec pos;
    Vec scale;
    Vec *posPtr = &pos;
    Vec *scalePtr;

    HuVecCopyXYZ(posPtr, -330.0f, 0.0f, 64.0f);
    scalePtr = &scale;
    HuVecCopyXYZ(scalePtr, 2.0f, 1.0f, 1.0f);
    musicalMushroom_FadeModelCreate(obj, posPtr, scalePtr);
}

void musicalMushroom_FadeModel2Init(s32 obj) {
    Vec pos;
    Vec scale;
    Vec *posPtr = &pos;
    Vec *scalePtr;

    HuVecCopyXYZ(posPtr, -160.0f, 0.0f, -100.0f);
    scalePtr = &scale;
    HuVecCopyXYZ(scalePtr, 1.0f, 1.0f, 1.0f);
    musicalMushroom_FadeModelCreate(obj, posPtr, scalePtr);
}

void musicalMushroom_FadeModel3Init(s32 obj) {
    Vec pos;
    Vec scale;
    Vec *posPtr = &pos;
    Vec *scalePtr;

    HuVecCopyXYZ(posPtr, 220.0f, 0.0f, 100.0f);
    scalePtr = &scale;
    HuVecCopyXYZ(scalePtr, 1.0f, 1.0f, 1.0f);
    musicalMushroom_FadeModelCreate(obj, posPtr, scalePtr);
}

void musicalMushroom_FadeModel4Init(s32 obj) {
    Vec pos;
    Vec scale;
    Vec *posPtr = &pos;
    Vec *scalePtr;

    HuVecCopyXYZ(posPtr, -570.0f, 0.0f, 621.0f);
    scalePtr = &scale;
    HuVecCopyXYZ(scalePtr, 1.0f, 1.0f, 1.0f);
    musicalMushroom_FadeModelCreate(obj, posPtr, scalePtr);
}

void musicalMushroom_FadeModel5Init(s32 obj) {
    Vec pos;
    Vec scale;
    Vec *posPtr = &pos;
    Vec *scalePtr;

    HuVecCopyXYZ(posPtr, 740.0f, 0.0f, 340.0f);
    scalePtr = &scale;
    HuVecCopyXYZ(scalePtr, 1.0f, 1.0f, 1.0f);
    musicalMushroom_FadeModelCreate(obj, posPtr, scalePtr);
}

void musicalMushroom_Tree1Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, -500.0f, 0.0f, 1450.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}

void musicalMushroom_Tree2Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 550.0f, 0.0f, 1400.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}

void musicalMushroom_Tree3Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, -650.0f, 0.0f, 1250.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}

void musicalMushroom_Tree4Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 650.0f, 0.0f, 1150.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}

void musicalMushroom_Tree5Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, -780.0f, 0.0f, 350.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}

void musicalMushroom_Tree6Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 820.0f, 0.0f, 300.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}

void musicalMushroom_Tree7Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 700.0f, 0.0f, 0.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}

void musicalMushroom_Tree8Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, -400.0f, 0.0f, -150.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}

void musicalMushroom_Tree9Init(s32 obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 100.0f, 0.0f, -300.0f);
    musicalMushroom_TreeCreate((void *) obj, posPtr);
}
