// Crane Game, one against three: the game itself.
// One player steers the crane and drops it on the coin, the bag, the chest or another player, who presses A to break free. What falls into the hole
// gives coins. The counterpart in Mario Party 2 is ovl_10_CraneGame.
#include "common.h"
#include "CraneGame.h"

typedef struct MotionData {
/* 0x00 */ char unk_00[2];
/* 0x00 */ s16 frameNum;
/* 0x00 */ char unk_04[0x14];
} MotionData; //sizeof 0x18
extern MotionData* Hu3DMotionData;
extern s32 craneGame_PressNum[];
extern s16 craneGame_IsTextDone;
extern s16 craneGame_TextWait;
extern omObjData* craneGame_TimerObj;
extern s16 craneGame_Phase;
extern s16 D_800FFE26_CraneGame;
extern s16 craneGame_IsCaught; // something fell into the hole
extern s16 craneGame_IntroTimer;
extern s16 craneGame_BgTexSize[][2];
extern f32 craneGame_BgTexX[];
extern f32 craneGame_BgTexY[];
extern s16 D_800FFE86_CraneGame[];
extern u16 craneGame_FaceSpr[];
extern u16 craneGame_CountSpr[];
extern omObjData* craneGame_ScoreObj;
extern omObjData* MgFloorObjs[];
extern s16 craneGame_WorkNum;
extern omObjData* craneGame_MainObj;
extern void* D_800FFE38_CraneGame;
extern void* D_800FFE3C_CraneGame;
extern s16 craneGame_WorkNum;

// One of the things in the pile; another view of MgPlayerData.
typedef struct PrizeWork {
    /* 0x00 */ char pad0[4];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 no;
    /* 0x05 */ char pad6[0x2E];
    /* 0x34 */ f32 width;
    /* 0x38 */ f32 height;
    /* 0x3C */ char pad3C[4];
    /* 0x40 */ f32 velY;
    /* 0x44 */ char pad44[0xC];
    /* 0x50 */ u16 state;
    /* 0x52 */ u8 isInHole;
    /* 0x53 */ char pad53[3];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char pad57[0x55];
    /* 0xAC */ u16 freeTime;
    /* 0xAE */ u16 isLandSound;
    /* 0xB0 */ s8 pressTime;
    /* 0xB1 */ char padB1[3];
    /* 0xB4 */ s16 wait;
    /* 0xB6 */ char padB6[0xA];
} PrizeWork;                                             /* size = 0xC0 */

// Another view of CraneGame_Crane.
typedef struct CraneWork {
    /* 0x00 */ s16 init;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ char pad4[4];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ char pad30[0xC];
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 grip;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ s16 unk4E;
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
} CraneWork;                                            /* size = 0x5C */

extern CraneWork* craneGame_Works[256];

void Hu3DModelObjTexScrollSet(s16 arg0, f32 arg1, f32 arg2, u16 arg3, u16 arg4, char* arg5, u8 arg6);
f64 fmod(f64, f64);
void craneGame_StageMain(omObjData*);
void craneGame_StageInit(omObjData* obj);
void craneGame_TimerMain(omObjData* obj);
void craneGame_WorkKill(void);
void craneGame_ExitAfterFade(void);
void craneGame_ScoreShow(void);
void craneGame_TimerInit(omObjData*);
void craneGame_GameMain(void);
void craneGame_GameInit(omObjData*);
void craneGame_StageInit(omObjData*);
void omVibrate(s16, s32, s32, s32);
s32 craneGame_OverHoleCheck(omObjData*);
s16 craneGame_HoleStretch(f32);
void craneGame_ShadowFade(s16, s32);

extern Gfx craneGame_ShadowRdpDl[];
extern Gfx craneGame_ShadowRspDl[];
extern Gfx craneGame_ShadowInitDl[];

s16 craneGame_NumberPos[][2] = {
    { 56, 38 },
    { 264, 38 },
    { 56, 216 },
    { 264, 216 },
};

s32 craneGame_ShownCoins[4] = { 0 };
s16 craneGame_IsTextDone = 0;
s16 craneGame_TextWait = 90;
s16 craneGame_GripLimit[] = { 6, 9, 12, 0 };
s16 craneGame_GripBonus[] = { 0, 0, 0, 0, 2, 5 }; // for each thing in the pile
f32 craneGame_GripHeight[] = { 0.0f, 20.0f, 40.0f, 20.0f, -50.0f, -100.0f }; // for each character

// presses in a second needed to break free, for each grip; the values after the third belong to a picture
s32 craneGame_PressNum[] = {
    0x80008, 0x60006, 0x50005, 0, 0, 0, 0, 0, 0, 4386, 0x22111000, 0, 0, 0x223344, 0x43333211, 0, 0,
    0x12334555, 0x55544432, 0x10000000, 2, 0x34455666, 0x66765543, 0x32000000, 35, 0x45667777, 0x78777665,
    0x43200000, 564, 0x56678888, 0x79887776, 0x54220000, 4933, 0x6678899A, 0x99A98776, 0x64431000, 0x12456,
    0x7789999B, 0xBB999997, 0x76542000, 0x13566, 0x7889ADEF, 0xFFEDA998, 0x77643100, 0x24567, 0x789AEFFF,
    -5224, 0x87653200, 0x124678, 0x8AAEFFFF, -344, 0x88764310, 0x135687, 0x99DFFFFF, -38, 0x97754310, 0x235678,
    0x9AEFFFFF, -23, 0x98765420, 0x245778, 0x8BFFFFFF, -5, 0x98765420, 0x245678, 0x9CFFFFFF, -5, 0x98765320,
    0x235678, 0x9BFFFFFF, -5, 0x98865320, 0x235678, 0x8AEFFFFF, -22, 0x98765320, 0x134678, 0x99DFFFFF, -39,
    0x98754310, 0x134578, 0x99AEFFFF, -343, 0x97654310, 0x24567, 0x789BEFFF, -5463, 0x86654200, 0x13466,
    0x8899ADEF, 0xFFECA997, 0x76643100, 0x12446, 0x78789AAB, 0xCB999877, 0x75532100, 4933, 0x6778998A,
    0x99999887, 0x65431000, 292, 0x56677888, 0x79988775, 0x54320000, 35, 0x45567878, 0x87877654, 0x42200000, 2,
    0x33455666, 0x66666453, 0x32000000, 0, 0x12344455, 0x55554432, 0x10000000, 0, 0x1123333, 0x44333211, 0, 0,
    4386, 0x22211000, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

Gfx craneGame_ShadowRdpDl[] = {
    gsSPSegment(0, 0x0),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_1PRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTileSize(0, 0, 0, 0, 0),
    gsDPSetTileSize(1, 0, 0, 0, 0),
    gsDPSetTile(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
    gsDPSetTile(0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetDepthSource(G_ZS_PIXEL),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsDPNoOp(),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

Gfx craneGame_ShadowRspDl[] = {
    gsSPClearGeometryMode(0xFFFFFFFF),
    gsSPTexture(0x0, 0x0, 0, 0, G_OFF),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPClipRatio(FRUSTRATIO_2),
    gsSPEndDisplayList(),
};

Gfx craneGame_ShadowInitDl[] = {
    gsSPDisplayList(craneGame_ShadowRspDl),
    gsSPDisplayList(craneGame_ShadowRdpDl),
    gsSPEndDisplayList(),
};

Gfx craneGame_ShadowDl[] = {
    gsDPPipeSync(),
    gsSPDisplayList(craneGame_ShadowInitDl),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPSetGeometryMode(G_ZBUFFER | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH),
    gsDPSetBlendColor(0, 0, 0, 0),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 255),
    gsSPTexture(0xFFFF, 0xFFFF, 0, 0, G_ON),
    gsSPEndDisplayList(),
};

Vtx craneGame_ShadowFloorVtx[] = { // the fourth entry holds the first point of the camera path as f32
    { { { -100, 0, 100 }, 0, { 0 }, { 0 } } },
    { { { 300, 0, 100 }, 0, { 2048, 0 }, { 0 } } },
    { { { -100, 0, -300 }, 0, { 0, 2048 }, { 0 } } },
    { { { -15401, 0, 17455 }, 0, { 17402, 0 }, { 195, 215, 0, 0 } } },
};

f32 craneGame_PathCenter1Y[] = { 750.0f, 550.0f }; // y and z of the second point
f32 craneGame_PathCenter2X[1] = { 0.0f };
f32 craneGame_PathCenter2Y = 0.0f;
f32 craneGame_PathCenter2Z = 0.0f;
f32 craneGame_PathPos[] = { -430.0f, 500.0f, 200.0f, 500.0f, 750.0f, 0.0f };
f32 craneGame_PathPos2X[1] = { 0.0f };
f32 craneGame_PathPos2Y = 0.0f;
f32 craneGame_PathPos2Z = 0.0f;
PathZoom craneGame_PathZooms = { 700.0f, 300.0f };
f32 D_800FF930_CraneGame[] = { 1000.0f, 0.0f, 0.0f, 0.0f };

// Sets up the minigame.
void craneGame_OvlEntry(void) {
    s16 j;
    u8 view;
    s16 i;

    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    craneGame_Phase = 0;
    D_800FFE26_CraneGame = 0;
    craneGame_IntroTimer = 0x78;
    craneGame_ExitState = 0;
    craneGame_IsStopped = 1;
    craneGame_IsCaught = 0;
    craneGame_IsIsland = _CheckFlag(FLAG_ISLAND);
    craneGame_WorkNum = 0;
    for (i = 0; i < ARRAY_COUNT(craneGame_Works); i++) {
        craneGame_Works[i] = 0;
    }
    craneGame_Timer = 0x384;
    craneGame_MainObj = omAddObj(3, 0, 0, -1, craneGame_GameInit);
    MgFloorObjs[MgFloorObjNum] = omAddObj(1, 2, 0, -1, craneGame_StageInit);
    omSetStatBit(MgFloorObjs[MgFloorObjNum], 0xA0);
    MgFloorObjNum++;
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 2, 0x32, -1, craneGame_CraneInit);
    craneGame_PrizeInitNo = 0;

    for (i = 0; i < ARRAY_COUNT(craneGame_PrizeOrder); i++) {
        craneGame_PrizeOrder[i] = i;
    }

    for (i = 0; i < 36; i++) {
        u32 index1;
        u32 index2;
        s16 temp;

        index1 = rand8() * 3;
        index1 >>= 7;
        index2 = rand8() * 3;

        temp = craneGame_PrizeOrder[index1];
        index2 >>= 7;

        craneGame_PrizeOrder[index1] = craneGame_PrizeOrder[index2];
        craneGame_PrizeOrder[index2] = temp;
    }

    for (i = 0; i < ARRAY_COUNT(MgObjs); i++) {
        MgObjs[MgObjNum] = omAddObj(5, 1, 0, -1, craneGame_PrizeInit);
        omSetStatBit(MgObjs[MgObjNum], 0xA0);
        MgObjNum++;
    }

    omAddObj(4, 0, 0, -1, craneGame_ScoreInit);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 64.0f, 192.0f);
    D_800FFE86_CraneGame[0] = D_800FFE86_CraneGame[1] = 0;
    CZoom = 2200.0f;
    CRot.x = -35.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 420.0f;
    Center.z = 300.0f;
    craneGame_HitInit();
    craneGame_ShadowInit();
    craneGame_ShadowFloorSet(0.0f);
    craneGame_CameraInit();
    craneGame_CameraStart();
    craneGame_CameraPathStart(30, 30);
    for (i = 0, j = 0; i < MAX_PLAYERS; i++) {
        if (GwPlayer[i].group == 0) {
            craneGame_CranePlayerNo = i;
        } else {
            craneGame_CatcherPlayerNo[j++] = i;
        }
    }
}

// First step of the game: fades in.
void craneGame_GameInit(omObjData* obj) {
    obj->func_ptr = &craneGame_GameMain;
    SetFadeInTypeAndTime(0, 0x10);
}

// The phases of the game.
void craneGame_GameMain(void) {
    switch (craneGame_Phase) {
    case 0:
        if (--craneGame_IntroTimer == 0) {
            craneGame_Phase++;
            craneGame_IntroTimer = 0x3C;
            GMesCreate(0);
        }
        if (craneGame_IntroTimer == 0x1E) {
            craneGame_TimerObj = omAddObj(7, 0U, 0U, -1, &craneGame_TimerInit);
        }
        if (craneGame_IntroTimer == 0x38) {
            PlayMusic(0x1D);
        }
        break;
    case 1:
        if (--craneGame_IntroTimer == 0) {
            craneGame_Phase++;
            craneGame_IsStopped = 0;
            craneGame_ScoreShow();
        }
        break;
    case 2:
        if ((craneGame_IsStopped == 0) && (craneGame_Timer != 0)) {
            craneGame_Timer--;
        }
        if (craneGame_ExitState != 0) {
            craneGame_IsStopped = 1;
            if (craneGame_IsIsland == 0) {
                craneGame_Phase++;
                if (craneGame_IsCaught == 0) {
                    GMesCreate(0xE);
                } else {
                    GMesCreate(2);
                    craneGame_CameraModeSet(0);
                }
            } else {
                craneGame_Phase = 5;
                GMesCreate(2);
                if (craneGame_IsCaught != 0) {
                    craneGame_CameraModeSet(0);
                }
            }
            HuAudSeqFadeOut(0x28);
            craneGame_ScoreHide();
        }
        break;
    case 3:
        if (GMesStatAllGet() == 2) {
            craneGame_Phase++;
            if (craneGame_IsCaught == 0) {
                PlayMusic(0x34);
                craneGame_IntroTimer = 0x78;
            } else {
                PlayMusic(0x33);
                craneGame_IntroTimer = 0x7D;
            }
        }
        break;
    case 4:
        if (craneGame_IntroTimer != 0) {
            craneGame_IntroTimer--;
        }
        if (craneGame_TextWait != 0) {
            craneGame_TextWait--;
        }
        if (GMesWait() == 0) {
            craneGame_IsTextDone = 1;
        }
        if ((craneGame_IntroTimer == 0) || ((craneGame_IsTextDone != 0) && (craneGame_TextWait == 0))) {
            craneGame_Phase = -1;
            craneGame_ExitState = -1;
            if (craneGame_IsIsland == 0) {
                HuAudFXAllFadeOut(0x28);
                HuAudSeqFadeOut(0x28);
            }
            InitFadeOut(0, 0x14);
        }
        break;
    case 5:
        if (GMesStatAllGet() == 2) {
            craneGame_Phase = 4;
            craneGame_IntroTimer = 0x3C;
            craneGame_TextWait = 0;
        }
        break;
    }
    craneGame_CameraMain();
    if (omSysExitReq != 0) {
        craneGame_ExitState = -1;
    }
    craneGame_ExitAfterFade();
}

// Frees two buffers. Nothing in these files makes them.
void craneGame_BufFree(void) {
    HuMemDirectFree(D_800FFE3C_CraneGame);
    HuMemDirectFree(D_800FFE38_CraneGame);
}

// Leaves the minigame after the fade.
void craneGame_ExitAfterFade(void) {
    if ((craneGame_ExitState < 0) && (WipeStatGet() == 0)) {
        craneGame_HitKill();
        craneGame_ShadowKill();
        craneGame_WorkKill();
        craneGame_BufFree();
        HuAudSeqStop();
        omOvlReturnEx(1);
    }
}

// Shows the clock.
void craneGame_TimerInit(omObjData* obj) {
    obj->work[0] = GMesCreate(8, craneGame_Timer / 30, 0xA0, 0x18);
    obj->func_ptr = &craneGame_TimerMain;
}

// Keeps the clock up to date.
void craneGame_TimerMain(omObjData* obj) {
    GMesTimerValueSet((craneGame_Timer + 29) / 30);
    if ((craneGame_Timer == 0) || (craneGame_ExitState != 0)) {
        obj->func_ptr = NULL;
        GMesTimerEnd();
    }
}

// Gives an object its work data.
f32 *craneGame_WorkCreate(omObjData *obj) {
    CraneWork* work;

    work = HuMemDirectMalloc(sizeof(CraneWork));
    craneGame_Works[craneGame_WorkNum] = work;
    obj->work[0] = (u32)work >> 0x18;
    obj->work[1] = (u32)work >> 0x10;
    obj->work[2] = (u32)work >> 8;
    obj->work[3] = (u32)work;
    work->init = 0;
    work->unk2 = 0;
    work->unk8 = 0;
    work->unkA = craneGame_WorkNum;
    work->unkC = work->unk10 = work->unk14 = 0.0f;
    work->unk18 = work->unk1C = work->unk20 = 0.0f;
    work->unk24 = work->unk28 = work->unk2C = 0.0f;
    work->unk3C = work->unk3E = work->grip = work->unk42 = 0;
    work->unk44 = work->unk46 = work->unk48 = work->unk4A = 0;
    work->unk4C = work->unk4E = work->unk50 = work->unk52 = 0;
    work->unk54 = work->unk56 = work->unk58 = work->unk5A = 0;
    craneGame_WorkNum++;
}

// Frees all work data.
void craneGame_WorkKill(void) {
    s16 i;

    for (i = 0; i < craneGame_WorkNum; i++) {
        if (craneGame_Works[i] != NULL) {
            HuMemDirectFree(craneGame_Works[i]);
        }
    }
}

// Returns the work data of an object.
void* craneGame_WorkGet(omObjData* obj) {
    return (void* ) ((obj->work[0] << 0x18) | (obj->work[1] << 0x10) | (obj->work[2] << 8) | obj->work[3]);
}

// Returns 1 when the object is over the hole.
s32 craneGame_OverHoleCheck(omObjData* obj) {
    f32 square;
    s32 result;
    HmfNodeData* node;

    node = HmfModelData[craneGame_HoleModel].hmf->nodes;
    square = (node->basePos.x - obj->trans.x) * (node->basePos.x - obj->trans.x) + (node->basePos.z - obj->trans.z) * (node->basePos.z - obj->trans.z);
    result = 0;
    if (sqrtf(square) < 180.0) {
        result = 1;
    }
    return result;
}

// Stretches the hole while something falls through it.
s16 craneGame_HoleStretch(f32 y) {
    f32 cos;
    f32 angle;
    s16 result;
    HmfData* hmf;
    HmfVtx* dst;
    HmfVtx* src;
    s16 i;

    result = 0;
    hmf = HmfModelData[craneGame_HoleModel].hmf;
    src = hmf->vtx;
    dst = hmf->vtxBuf[Hu3DBufNo];

    for (i = 0; i < hmf->vtxNum; i++) {
        angle = (hmf->nodes->basePos.y + dst->y - y) / 4.0;
        if (angle < -90.0) {
            angle = -90.0f;
        }
        if (angle > 90.0) {
            angle = 90.0f;
        }
        cos = cosdf(angle);
        if (cos != 0.0) {
            result = 1;
        }
        dst->x = src->x + (src->x * 0.8 * cos);
        dst->z = src->z + (src->z * 0.8 * cos);
        src++;
        dst++;
    }

    return result;
}

// Keeps a position on the field and out of the wall of the hole.
s16 craneGame_FieldLimit(f32 *x, f32 *y, f32 *z, f32 velX, f32 velY, f32 velZ, f32 radius, s16 type) {
    s16 result = 0;
    HmfData *hmf;
    Vec dir;
    f32 dist;
    f32 depth;
    f32 push;

    if (type != 2) {
        hmf = HmfModelData[craneGame_HoleModel].hmf;
        dir.x = hmf->nodes->basePos.x - *x;
        dir.z = hmf->nodes->basePos.z - *z;
        dist = DIST2(dir.x, dir.z);
        if (dist < radius + 180.0 && *y - radius < 300.0) {
            if (type == 0 && *y - radius - velY >= 300.0) {
                *y = radius + 300.0;
            } else {
                depth = 300.0 - (*y - radius);
                if (depth > radius) {
                    depth = radius;
                }
                push = sindf(depth / radius * 90.0) * radius + 180.0;
                if (dist != 0.0) {
                    dir.x /= dist;
                    dir.z /= dist;
                    *x = hmf->nodes->basePos.x + -dir.x * push;
                    *z = hmf->nodes->basePos.z + -dir.z * push;
                }
            }
            result = 2;
        }
    }
    if (*x < -420.0) {
        *x = -420.0f;
        result |= 1;
    }
    if (*x > 500.0) {
        *x = 500.0f;
        result |= 1;
    }
    if (*z < -480.0) {
        *z = -480.0f;
        result |= 1;
    }
    if (*z > 640.0) {
        *z = 640.0f;
        result |= 1;
    }
    return result;
}

// Loads the machine and the hole.
void craneGame_StageInit(omObjData* obj) {
    PrizeWork* work;

    obj->func_ptr = craneGame_StageMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.z = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.x = 1.0f;
    obj->model[0] = ModelRead(0x360000, 0xDB);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0U, 0x2CU);
    work->type = 1;
    work->no = 0;
    Hu3DModelVtxBufferCopy(obj->model[0]);
    HuTexSizeGet("crgbg03_DEF", craneGame_BgTexSize[work->no]);
    craneGame_BgTexX[work->no] = craneGame_BgTexY[work->no] = 0;
    obj->model[1] = craneGame_HoleModel = ModelRead(0x36000B, 0xA9);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    craneGame_ShadowAdd(obj->model[1]);
}

// Moves the picture of the background.
void craneGame_StageMain(omObjData* obj) {
    PrizeWork* work;

    work = obj->data;
    Hu3DModelObjTexScrollSet(obj->model[0], craneGame_BgTexX[work->no], craneGame_BgTexY[work->no], craneGame_BgTexSize[work->no][0], craneGame_BgTexSize[work->no][1], "doom", 1);
    if ((omPauseChk() + omAllPauseF) == 0) {
        craneGame_BgTexX[work->no] = fmod(craneGame_BgTexX[work->no] + 0.4, craneGame_BgTexSize[work->no][0]);
        craneGame_BgTexX[work->no] += 0.1;
    }
}

// Returns the number of the closest thing that the crane can take, or -1.
s16 craneGame_PrizeFind(f32 x, f32 y, f32 z, f32 radius) {
    s16 result = -1;
    f32 best = 9999.0f;
    MgPlayerData *data;
    omObjData *obj;
    f32 size;
    f32 dist;
    f32 dx;
    f32 dz;
    s16 i;

    for (i = 0; i < MgObjNum; i++) {
        obj = MgObjs[i];
        data = obj->data;
        size = data->height > data->velY ? data->height : data->velY;
        if ((s16)data->stateFlags >= 0) {
            dx = obj->trans.x - x;
            if (__builtin_fabs(dx) < size + radius) {
                dz = obj->trans.z - z;
                if (__builtin_fabs(dz) < size + radius) {
                    dist = sqrtf(dx * dx + dz * dz);
                    if (dist < best && dist < 120.0) {
                        best = dist;
                        result = i;
                    }
                }
            }
        }
    }
    if (result >= 0) {
        obj = MgObjs[result];
        if (obj->trans.x != x) {
            if (obj->trans.x > x) {
                obj->trans.x -= 2.0;
                if (obj->trans.x < x) {
                    obj->trans.x = x;
                }
            } else {
                obj->trans.x += 2.0;
                if (obj->trans.x > x) {
                    obj->trans.x = x;
                }
            }
        }
    }
    return result;
}

// Returns how well the crane has taken a thing: 0 is the best grip, -1 is a miss.
s16 craneGame_GripGet(f32 x, f32 z, f32 radius, s16 no) {
    f32 dist;
    s16 ret;
    omObjData* obj;

    obj = MgObjs[no];
    dist = sqrtf(((obj->trans.x - x) * (obj->trans.x - x)) + ((obj->trans.z - z) * (obj->trans.z - z)));

    dist -= radius;
    if (dist < 0.0) {
        dist = 0.0f;
    }
    if (dist < 40.0) {
        ret = 0;
    } else if (dist < 80.0) {
        ret = 1;
    } else if (dist < 120.0) {
        ret = 2;
    } else {
        ret = -1;
    }
    return ret;
}

// Loads the crane and its player. A computer player chooses its target: a rich player or the chest.
void craneGame_CraneInit(omObjData *obj) {
    s16 list[4];
    PlayerWork *work;
    CraneGame_Crane *crane;
    s16 i;
    s16 num;
    s16 max;
    s16 coins;

    obj->model[0] = LoadFormFile(CharFileNoTbl[GwPlayer[craneGame_CranePlayerNo].character].motionDir | CharFileNoTbl[GwPlayer[craneGame_CranePlayerNo].character].model[1], 0x299);
    work = HuMemAllocTag(0xE8, 0x7918);
    obj->data = work;
    memset(work, 0, 0xE8);
    work->motions = HuMemAllocTag(obj->mtncnt * 0xE8, 0x7918);
    memset(work->motions, 0, obj->mtncnt * 0xE8);
    MgPlayerMotionRegister(obj, 0, CharFileNoTbl[GwPlayer[craneGame_CranePlayerNo].character].motionDir | 0x57, 1, 0);
    MgPlayerMotionRegister(obj, 1, CharFileNoTbl[GwPlayer[craneGame_CranePlayerNo].character].motionDir | 0x58, 2, 0);
    MgPlayerMotionRegister(obj, 2, CharFileNoTbl[GwPlayer[craneGame_CranePlayerNo].character].motionDir | 0x59, 0, 0);
    obj->model[1] = ModelRead(0x360001, 0xD9);
    obj->func_ptr = craneGame_CraneMain;
    MgObjTransSet((s32) obj, -420.0f, 600.0f, 640.0f);
    ((void (*)(omObjData *, f32, f32, f32)) MgObjRotSet)(obj, 0.0f, 180.0f, 0.0f);
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    work = obj->data;
    work->stateFlags = 0;
    work->motionLockF = 0;
    work->character = GwPlayer[craneGame_CranePlayerNo].character;
    work->padNo = GwPlayer[craneGame_CranePlayerNo].port;
    *(u16 *) &work->loopCount = 0xFFFF;
    work->angle = -1.0f;
    crane = craneGame_WorkCreate(obj);
    crane->x = obj->trans.x;
    crane->y = obj->trans.y + 1700.0;
    crane->z = obj->trans.z;
    Hu3DModelPosSet(obj->model[1], crane->x, crane->y, crane->z);
    if (GwPlayer[craneGame_CranePlayerNo].flags & 1) {
        num = 0;
        max = 0;
        for (i = 0; i < 3; i++) {
            coins = GwPlayer[(craneGame_CatcherPlayerNo)[i]].coins;
            if (coins >= max) {
                if (coins > max) {
                    max = coins;
                    num = 0;
                }
                list[num++] = i;
            }
        }
        max /= 3;
        if (max >= 11) {
            crane->comTarget = list[((rand8()) * num) >> 8];
        } else {
            crane->comTarget = 5;
        }
    }
    MgPlayerMotionSet(obj, 0);
    Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[work->motionNo] & 0x3FFF), 0, Hu3DModelMotionMaxTimeGet(obj->motion[work->motionNo] & 0x3FFF), 2);
    if (craneGame_IsIsland == 0) {
        craneGame_ScoreSet(craneGame_CranePlayerNo, GwPlayer[craneGame_CranePlayerNo].coins);
    } else {
        craneGame_ScoreSet(craneGame_CranePlayerNo, GwQuest.coinNum);
    }
}

// The crane: aiming, dropping, pulling something up and carrying it to the hole.
void craneGame_CraneMain(omObjData *obj) {
    PlayerWork *prizeWork;
    Vec pos;
    Vec vec2;
    Vec rot;
    PlayerWork *playerWork;
    CraneGame_Crane *crane;
    omObjData *target;
    f32 oldX;
    f32 oldY;
    f32 oldZ;
    f32 angle;
    f32 length;
    s16 moving;
    u16 button;
    s16 stickX;
    s16 stickZ;
    s16 i;
    s32 stick;

    playerWork = obj->data;
    moving = 0;
    crane = craneGame_WorkGet(obj);
    if (crane->init == 0) {
        crane->init |= 1;
        crane->flags = 0;
        crane->radius = crane->unk_06 = 100;
        crane->state = 0;
        crane->unk_18 = crane->unk_20 = 0.0f;
        crane->time = 0;
        crane->moveTime = 0;
        crane->grip = 0;
        crane->moveSe = -1;
        crane->moveSeTime = 0;
        crane->liftSe = -1;
        crane->gripTimeMax = crane->gripTime = 32;
        crane->target = -1;
    }
    oldX = obj->trans.x;
    oldY = obj->trans.y;
    oldZ = obj->trans.z;
    pos.x = crane->x;
    pos.y = crane->y;
    pos.z = crane->z;
    button = 0;
    if (craneGame_IsStopped == 0) {
        switch (crane->state) {
            case 0:
                MgPlayerMotionSet(obj, 0);
                if (!(GwPlayer[craneGame_CranePlayerNo].flags & 1)) {
                    stick = MgStickSmooth(obj, ContStkX[playerWork->padNo], ContStkY[playerWork->padNo]);
                    stickX = stick >> 16;
                    stickZ = stick;
                    button = ContBtnTrg[playerWork->padNo];
                } else {
                    stickX = stickZ = 0;
                    target = MgObjs[crane->comTarget];
                    if (fabs(pos.x - target->trans.x) >= 10.0) {
                        stickX = (pos.x < target->trans.x) ? 1 : -1;
                    } else if (fabs(pos.z - target->trans.z) >= 10.0) {
                        stickZ = (pos.z < target->trans.z) ? -1 : 1;
                    } else {
                        button |= 0x8000;
                    }
                }
                angle = fmod(atan2df(stickX, stickZ) + 180.0, 360.0);
                if (stickX | stickZ) {
                    if (crane->moveSe < 0 && playerWork->angle == -1.0) {
                        crane->moveSe = PlaySound(0x2BE);
                    }
                    angle = (s16) (fmod(angle + 45.0, 360.0) / 90.0) * 90.0;
                    if (angle != playerWork->angle) {
                        crane->moveTime = 0;
                        playerWork->angle = angle;
                    } else {
                        if (crane->moveTime < 8) {
                            playerWork->speed = (f32) crane->moveTime * 0.1 * 10.0;
                        } else {
                            playerWork->speed = 8.0f;
                        }
                        pos.x -= sindf(angle) * playerWork->speed;
                        pos.z = cosdf(angle) * playerWork->speed + pos.z;
                        crane->moveTime++;
                    }
                    moving = 1;
                } else {
                    playerWork->angle = -1.0f;
                }
                if ((button & 0x8000) || craneGame_Timer == 0) {
                    crane->flags &= ~4;
                    crane->state = 1;
                    crane->time = 16;
                    length = 0.0f;
                    for (i = 0; i < 33; i++) {
                        if (i == 0) {
                            vec2.x = pos.x;
                            vec2.z = pos.z;
                        } else if (i < 17) {
                            f32 turn = (f32) (i - 1) * 22.5;

                            vec2.x = pos.x + cosdf(turn) * 10.0 * 10.0;
                            vec2.z = pos.z + sindf(turn) * 10.0 * 10.0;
                        } else {
                            f32 turn = (f32) (i - 17) * 22.5;

                            vec2.x = pos.x + cosdf(turn) * 5.0 * 10.0;
                            vec2.z = pos.z + sindf(turn) * 5.0 * 10.0;
                        }
                        vec2.y = 600.0f;
                        if (craneGame_HitMove((f32 *) &vec2, 0.0f, -800.0f, 0.0f, -1) != 0 && length < vec2.y) {
                            length = vec2.y;
                            if (i == 0) {
                                break;
                            }
                        }
                    }
                    crane->ground = length - 100.0;
                    crane->liftSe = PlaySound(0x2C0);
                }
                break;
            case 1:
                pos.y -= 15.0;
                if ((crane->flags & 2) || pos.y - 1700.0 <= crane->ground - craneGame_GripHeight[playerWork->character]) {
                    if (!(crane->flags & 2)) {
                        pos.y = crane->ground + 1700.0 - craneGame_GripHeight[playerWork->character];
                    }
                    crane->state++;
                    crane->time = 32;
                    if ((crane->flags & 2) || pos.y - 1700.0 <= -100.0) {
                        crane->flags |= 4;
                    }
                    HuAudFXStop(crane->liftSe);
                    crane->liftSe = -1;
                }
                if (crane->time != 0 && --crane->time == 0) {
                    MgPlayerMotionSet(obj, 1);
                }
                craneGame_CameraModeSet(2);
                break;
            case 2:
                if (--crane->time == 0) {
                    crane->state++;
                    if ((s8) crane->target >= 0) {
                        if ((s8) (crane->grip = (s8) craneGame_GripGet(obj->trans.x, obj->trans.z, 0.0f, crane->target)) >= 0) {
                            prizeWork = MgObjs[crane->target]->data;
                            prizeWork->stateFlags = 2;
                            crane->gripTimeMax = crane->gripTime = 90 / (craneGame_GripLimit[crane->grip] + craneGame_GripBonus[MgObjs[crane->target]->work[0]]);
                        } else {
                            crane->target = -1;
                        }
                    }
                    crane->liftSe = PlaySound(0x2C0);
                } else {
                    if ((s8) crane->target >= 0 && crane->time == 24) {
                        PlaySound(0x2C1);
                    }
                    if (!(crane->flags & 4)) {
                        crane->target = craneGame_PrizeFind(obj->trans.x, obj->trans.y, obj->trans.z, crane->radius);
                    }
                }
                break;
            case 3:
                pos.y += 15.0;
                if (pos.y >= 2300.0) {
                    pos.y = 2300.0f;
                    HuAudFXStop(crane->liftSe);
                    crane->liftSe = -1;
                    if ((s8) crane->target < 0) {
                        craneGame_ExitState = 1;
                    } else {
                        crane->state++;
                        crane->time = 8;
                        if (crane->moveSe < 0) {
                            crane->moveSe = PlaySound(0x2BE);
                        }
                    }
                }
                break;
            case 4:
                craneGame_CameraModeSet(1);
                moving = 1;
                if (pos.z != 640.0) {
                    if (crane->time == 0) {
                        if (pos.z > 640.0) {
                            pos.z -= 8.0;
                            if (pos.z <= 640.0) {
                                pos.z = 640.0f;
                                crane->time = 16;
                            }
                        } else {
                            pos.z += 8.0;
                            if (pos.z >= 640.0) {
                                pos.z = 640.0f;
                                crane->time = 16;
                            }
                        }
                    } else {
                        crane->time--;
                    }
                } else if (pos.x != -420.0) {
                    if (crane->time == 0) {
                        if (pos.x > -420.0) {
                            pos.x -= 8.0;
                            if (pos.x < -420.0) {
                                pos.x = -420.0f;
                            }
                        } else {
                            pos.x += 8.0;
                            if (pos.x > -420.0) {
                                pos.x = -420.0f;
                            }
                        }
                    } else {
                        crane->time--;
                    }
                } else {
                    crane->state++;
                    crane->time = 32;
                }
                break;
            case 5:
                if (crane->time == 24) {
                    MgPlayerMotionSet(obj, 1);
                }
                if (crane->time == 16 && (s8) crane->target >= 0) {
                    MgObjs[crane->target]->work[1] = 1;
                }
                if (--crane->time == 0) {
                    crane->state = -1;
                    craneGame_IsStopped = 1;
                }
                break;
        }
        craneGame_FieldLimit(&pos.x, &pos.y, &pos.z, 0.0f, 0.0f, 0.0f, 50.0f, 2);
        vec2.x = obj->trans.x - pos.x;
        vec2.y = obj->trans.y - pos.y + -128.0;
        vec2.z = obj->trans.z - pos.z;
        rot.x = fmod(atan2df(vec2.z, vec2.y) + 180.0, 360.0);
        rot.y = fmod(atan2df(vec2.y, vec2.x) + 90.0, 360.0);
        Hu3DModelRotSet(obj->model[1], rot.x, 0.0f, rot.y);
        length = sqrtf(vec2.x * vec2.x + vec2.y * vec2.y + vec2.z * vec2.z);
        if (length != 0.0) {
            vec2.x /= length;
            vec2.y /= length;
            vec2.z /= length;
            obj->trans.x = pos.x + vec2.x * 1700.0;
            obj->trans.y = pos.y + vec2.y * 1700.0;
            obj->trans.z = pos.z + vec2.z * 1700.0;
        }
        crane->flags = (crane->flags & 0xFFFC) | craneGame_FieldLimit(&obj->trans.x, &obj->trans.y, &obj->trans.z, obj->trans.x - oldX, obj->trans.y - oldY, obj->trans.z - oldZ, 50.0f, 0);
        if (crane->state >= 3 && crane->state <= 5) {
            if ((s8) crane->target >= 0) {
                target = MgObjs[crane->target];
                prizeWork = target->data;
                if (prizeWork->stateFlags == 2) {
                    target->trans.x += obj->trans.x - oldX;
                    target->trans.y += obj->trans.y - oldY;
                    target->trans.z += obj->trans.z - oldZ;
                }
            }
            if (GwPlayer[craneGame_CranePlayerNo].flags & 1) {
                if (rand8() < GwPlayer[craneGame_CranePlayerNo].cpu_difficulty * 8 + 88) {
                    button |= 0x8000;
                }
            } else {
                button = ContBtnTrg[playerWork->padNo];
            }
            if (crane->grip < 3 && (button & 0x8000)) {
                crane->gripTime = crane->gripTimeMax;
                MgPlayerMotionSet(obj, 2);
            }
            if ((s8) crane->target >= 0 && (--crane->gripTime == 0 || MgObjs[crane->target]->work[1] != 0)) {
                if (++crane->grip < 3) {
                    crane->gripTime = crane->gripTimeMax;
                } else if ((s8) crane->target >= 0) {
                    MgObjs[crane->target]->work[1] = 1;
                    crane->target = -1;
                    if (crane->moveSe >= 0) {
                        HuAudFXStop(crane->moveSe);
                        crane->moveSe = -1;
                    }
                }
            }
        }
    } else if (crane->liftSe >= 0) {
        HuAudFXStop(crane->liftSe);
        crane->liftSe = -1;
    }
    crane->x = pos.x;
    crane->y = pos.y;
    crane->z = pos.z;
    Hu3DModelPosSet(obj->model[1], crane->x, crane->y, crane->z);
    if (moving) {
        if (crane->moveSeTime < 6) {
            crane->moveSeTime++;
            if (crane->moveSe >= 0) {
                HuAudFXVolSet(crane->moveSe, crane->moveSeTime * 10 + 67);
                HuAudFXPitchSet(crane->moveSe, crane->moveSeTime * 100 - 600);
            }
        }
    } else if (crane->moveSeTime != 0) {
        if (--crane->moveSeTime == 0) {
            if (crane->moveSe >= 0) {
                HuAudFXStop(crane->moveSe);
                crane->moveSe = -1;
            }
        } else if (crane->moveSe >= 0) {
            HuAudFXVolSet(crane->moveSe, crane->moveSeTime * 10 + 67);
            HuAudFXPitchSet(crane->moveSe, crane->moveSeTime * 100 - 600);
        }
    }
    craneGame_ShadowPosSet(obj->trans.x, obj->trans.y, obj->trans.z);
    craneGame_CameraPointAdd(obj->trans.x, obj->trans.y + 300.0, obj->trans.z, 0.0f);
    if (crane->state >= 1 && crane->state <= 3) {
        craneGame_CameraPointAdd(obj->trans.x, -100.0f, obj->trans.z, 0.0f);
    } else {
        craneGame_CameraPointAdd(HmfModelData[craneGame_HoleModel].hmf->nodes->basePos.x, 100.0f, HmfModelData[craneGame_HoleModel].hmf->nodes->basePos.z, 0.0f);
    }
    MgPlayerMotionUpdate(obj);
}

// Finds the corners of an object that are under the floor.
s32 craneGame_CornerGet(omObjData *obj, Vec *points) {
    s32 num = 0;
    f32 mtx[4][4];
    f32 pointMtx[4][4];
    Vec rot;
    Vec2f corners3[3] = { { -1.0f, -1.0f }, { 1.0f, 0.0f }, { -1.0f, 1.0f } };
    Vec2f corners4[4] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { -1.0f, 1.0f }, { 1.0f, 1.0f } };
    MgPlayerData *data = obj->data;
    s32 cornerNum;
    s32 i;

    guRotateRPYF(mtx, obj->rot.x, obj->rot.y, obj->rot.z);
    MtxTranslate(mtx, 0.0f, 1.0f, 0.0f);
    rot.x = -atan2df(sqrtf(mtx[3][0] * mtx[3][0] + mtx[3][2] * mtx[3][2]), mtx[3][1]);
    rot.y = -(atan2df(mtx[3][2], mtx[3][0]) + 90.0f);
    guTranslateF(mtx, obj->trans.x, obj->trans.y, obj->trans.z);
    MtxRotate(mtx, rot.x, rot.y, 0.0f);
    cornerNum = 4;
    if (data->floorNo == 0) {
        cornerNum = 3;
    }
    for (i = 0; i < cornerNum; i++) {
        if (data->floorNo == 0) {
            guTranslateF(pointMtx, 0.0f, corners3[i].x * data->height, corners3[i].y * data->velY);
        } else {
            guTranslateF(pointMtx, 0.0f, corners4[i].x * data->height, corners4[i].y * data->velY);
        }
        guMtxCatF(pointMtx, mtx, pointMtx);
        if (pointMtx[3][1] < 0.0f) {
            points[num].x = pointMtx[3][0];
            points[num].y = pointMtx[3][1];
            points[num].z = pointMtx[3][2];
            num++;
        }
    }
    return num;
}

// Sorts points by their height.
void craneGame_PointSort(s16 num, Vec *points) {
    f32 x;
    f32 y;
    f32 z;
    s16 i;
    s16 j;

    for (i = 0; i < num - 1; i++) {
        for (j = num - 1; j > i; j--) {
            if (points[i].y > points[j].y) {
                x = points[i].x;
                y = points[i].y;
                z = points[i].z;
                points[i].x = points[j].x;
                points[i].y = points[j].y;
                points[i].z = points[j].z;
                points[j].x = x;
                points[j].y = y;
                points[j].z = z;
            }
        }
    }
}

// Keeps an object above the floor and tilts it over its lowest corner.
s16 craneGame_FloorHit(omObjData *obj) {
    f32 mtx[4][4];
    f32 tiltMtx[4][4];
    Vec rot;
    Vec points[64];
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 length;
    f32 oldX;
    f32 oldY;
    f32 oldZ;
    f32 newX;
    f32 newY;
    f32 newZ;
    f32 tilt;
    s32 num = craneGame_CornerGet(obj, points);
    s32 newNum;

    if (num != 0) {
        if (num > 1) {
            craneGame_PointSort(num, points);
            dist = 0.0 - points[1].y;
            obj->trans.y += dist;
            points[0].y += dist;
        }
        if (obj->trans.y < 0.0) {
            dist = 0.0 - points[0].y;
            obj->trans.y += dist;
            points[0].y += dist;
        } else {
            x = points[0].x;
            y = points[0].y;
            z = points[0].z;
            dx = obj->trans.x - x;
            dy = obj->trans.y - y;
            dz = obj->trans.z - z;
            if (num == 1 && dx == 0.0 && dz == 0.0) {
                if (obj->trans.x > 0.0f) {
                    obj->trans.x -= 1.0;
                } else {
                    obj->trans.x += 1.0;
                }
            }
            length = DIST3(dx, dy, dz);
            oldX = obj->trans.x;
            oldY = obj->trans.y;
            oldZ = obj->trans.z;
            dist = 0.0 - y;
            obj->trans.y += dist;
            y += dist;
            dx = oldX - x;
            dy = oldY - y;
            dz = oldZ - z;
            dist = DIST3(dx, dy, dz);
            if (dist != 0.0) {
                newX = x + dx / dist * length;
                newY = y + dy / dist * length;
                newZ = z + dz / dist * length;
                tilt = 90.0 - atan2df(y - obj->trans.y, DIST2(x - obj->trans.x, z - obj->trans.z));
                tilt -= (f32)(90.0 - atan2df(y - newY, DIST2(x - newX, z - newZ)));
                obj->trans.x = newX;
                obj->trans.y = newY;
                obj->trans.z = newZ;
                guRotateRPYF(mtx, obj->rot.x, obj->rot.y, obj->rot.z);
                x -= obj->trans.x;
                z -= obj->trans.z;
                dist = DIST2(x, z);
                if (dist != 0.0) {
                    x /= dist;
                    z /= dist;
                    guRotateF(tiltMtx, -tilt, z, 0.0f, -x);
                    guMtxCatF(mtx, tiltMtx, tiltMtx);
                    craneGame_MtxToRot(tiltMtx, &rot);
                    obj->rot.x = rot.x;
                    obj->rot.y = rot.y;
                    obj->rot.z = rot.z;
                }
            }
            newNum = craneGame_CornerGet(obj, points);
            if (newNum != 0) {
                craneGame_PointSort(newNum, points);
                obj->trans.y -= points[newNum - 1].y;
            }
        }
    }
    return num;
}

// Pushes an object out of the others in the pile.
void craneGame_PrizePush(omObjData *pushObj) {
    omObjData *obj;
    PrizeWork2 *work;
    f32 radius1;
    f32 radius2;
    f32 radiusSum;
    f32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 max;
    f32 dist;
    s16 i;

    work = pushObj->data;
    radius1 = (work->height > work->width) ? work->height : work->width;
    for (i = 0; i < MgObjNum; i++) {
        obj = (MgObjs)[i];
        work = obj->data;
        if ((pushObj != obj) && (((u8 *) work)[0x52] == 0) && (work->wait == 0)) {
            radius2 = (work->height > work->width) ? work->height : work->width;
            dy = fabsf(obj->trans.y - pushObj->trans.y);
            radiusSum = radius1 + radius2;
            if (dy < radiusSum) {
                max = cosdf((dy / radiusSum) * 90.0) * radiusSum;
                dx = obj->trans.x - pushObj->trans.x;
                dz = obj->trans.z - pushObj->trans.z;
                dist = sqrtf((dx * dx) + (dz * dz));
                if (dist < max) {
                    if (dist != 0.0) {
                        dx /= dist;
                        dz /= dist;
                    } else {
                        angle = (rand8() * 0x2D) >> 5;
                        dx = cosdf(angle);
                        dz = sindf(angle);
                    }
                    dist = max - dist;
                    pushObj->trans.x += -dx * dist;
                    pushObj->trans.z += -dz * dist;
                }
            }
        }
    }
}

// Angle of a direction, 0 to 360.
f32 craneGame_Atan2Deg(f32 x, f32 y) {
    f32 angle;

    if (x == 0.0 && y == 0.0) {
        angle = 0.0f;
    } else {
        angle = atan2df(y, x);
        if (angle < 0.0) {
            angle += 360.0;
        } else if (angle >= 360.0) {
            angle -= 360.0;
        }
    }
    return angle;
}

// Gets the angles of a rotation matrix.
void craneGame_MtxToRot(f32 (*mtx)[4], Vec *rot) {
    f32 sinY;
    f32 cosY;
    f64 square;

    rot->x = craneGame_Atan2Deg(mtx[2][2], mtx[1][2]);
    rot->z = craneGame_Atan2Deg(mtx[0][0], mtx[0][1]);
    sinY = -mtx[0][2];
    square = 1.0 - sinY * sinY;
    if (square < 0.0) {
        square = -square;
    }
    cosY = sqrtf(square);
    if (rot->x > 90.0 && rot->x < 270.0 && rot->z > 90.0 && rot->z < 270.0) {
        rot->x += 180.0;
        if (rot->x >= 360.0) {
            rot->x -= 360.0;
        }
        rot->z += 180.0;
        if (rot->z >= 360.0) {
            rot->z -= 360.0;
        }
        cosY = -cosY;
    }
    rot->y = craneGame_Atan2Deg(cosY, sinY);
}

// Loads one of the things in the pile: three players, a coin, a bag and a chest.
void craneGame_PrizeInit(omObjData *obj) {
    s16 files[9][4] = {
        { 2, 0, 15, 14 }, { 3, 0, 16, 12 }, { 4, 0, 16, 12 },
        { 5, 0, 16, 12 }, { 6, 0, 17, 16 }, { 7, 0, 19, 19 },
        { 9, 1, 4, 15 }, { 8, 0, 15, 18 }, { 10, 1, 16, 10 }
    };
    PrizeWork2 *work;
    s16 *row;
    s16 kind;

    work = HuMemAllocTag(0xE8, 0x7918);
    obj->data = work;
    memset(work, 0, 0xE8);
    if (craneGame_PrizeInitNo < 3) {
        kind = GwPlayer[craneGame_CatcherPlayerNo[craneGame_PrizeInitNo]].character;
        work->padNo = GwPlayer[craneGame_CatcherPlayerNo[craneGame_PrizeInitNo]].port;
        craneGame_ScoreSet(craneGame_CatcherPlayerNo[craneGame_PrizeInitNo], GwPlayer[craneGame_CatcherPlayerNo[craneGame_PrizeInitNo]].coins);
    } else {
        kind = craneGame_PrizeInitNo + 3;
    }
    row = files[kind];
    obj->model[0] = ModelRead(row[0] | 0x360000, 0xA9);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    HmfModelData[obj->model[0]].motionTime = Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].frameNum;
    obj->func_ptr = craneGame_PrizeMain;
    MgObjTransSet((s32) obj, ((f32) (craneGame_PrizeOrder[craneGame_PrizeInitNo] % 3) * 40.0 + ((f32) (s32) ((u32) (rand8() * 5) >> 6) + -10.0) - 45.0) * 10.0, 1500.0f, ((f32) (craneGame_PrizeOrder[craneGame_PrizeInitNo] / 3) * 50.0 + ((f32) (s32) ((u32) (rand8() * 5) >> 6) + -10.0) - 45.0) * 10.0);
    obj->rot.x = (rand8() * 45) >> 5;
    obj->rot.y = (rand8() * 45) >> 5;
    obj->rot.z = (rand8() * 45) >> 5;
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->shape = row[1];
    work->width = row[2] * 10.0;
    work->height = row[3] * 10.0;
    work->state = 0;
    work->isInHole = 0;
    work->velY = 0.0f;
    work->angle = -1.0f;
    work->isLandSound = 1;
    work->pressTime = 0;
    work->freeTime = 0;
    work->wait = craneGame_PrizeInitNo * 8 + 30;
    craneGame_HitAdd(obj->model[0]);
    craneGame_ShadowAdd(obj->model[0]);
    obj->work[0] = craneGame_PrizeInitNo;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    craneGame_PrizeInitNo++;
}

// Shakes a thing that struggles in the crane.
void craneGame_PrizeShake(omObjData *obj, s16 strength) {
    f32 mtx[4][4];
    f32 shakeMtx[4][4];
    Vec rot;

    guRotateRPYF(mtx, obj->rot.x, obj->rot.y, obj->rot.z);
    guRotateF(shakeMtx, sindf((f32)obj->work[2] * 11.25) * (2.0 * strength), 1.0f, 0.0f, 0.0f);
    guMtxCatF(mtx, shakeMtx, shakeMtx);
    craneGame_MtxToRot(shakeMtx, &rot);
    obj->rot.x = rot.x;
    obj->rot.y = rot.y;
    obj->rot.z = rot.z;
    obj->work[2] = (obj->work[2] + 1) & 0x1F;
}

// One of the things in the pile: it falls and lies there, or hangs from the crane until it breaks free.
void craneGame_PrizeMain(omObjData* obj) {
    f32 value;
    s16 coins;
    s32 button;
    s8 isPress;
    int new_var;
    HmfData* hmf;
    PrizeWork* work;
    CraneWork* crane;

    work = obj->data;
    isPress = 0;

    crane = craneGame_WorkGet(*MgPlayerObjs);
    if ((obj->work[0] < 3U) && (craneGame_IsStopped == 0)) {
        if (!(GwPlayer[craneGame_CatcherPlayerNo[obj->work[0]]].flags & 1)) {
            button = ContBtnTrg[work->padNo];
        } else {
            button = 0;
            if ((rand8()) < ((GwPlayer[craneGame_CatcherPlayerNo[obj->work[0]]].cpu_difficulty) * 8 + 56) ) {
                new_var = 0x8000;
                button = new_var;
            }
        }
        if (button & 0x8000) {
            isPress = 1;
        }
        if (isPress != 0) {
            if (HmfModelData[obj->model[0]].motionTime == Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].frameNum) {
                HmfModelData[obj->model[0]].motionSpeed = 1.0f;
                HmfModelData[*obj->model].motionTime = 0.0f;
            }
        }
    }
    switch (work->state) {
    case 0:
        if (((omPauseChk()) + omAllPauseF) == 0) {
            work->wait--;
            if (work->wait == 0) {
                work->state++;
                return;
            }
        }
        return;
    case 1:
        if (((omPauseChk()) + omAllPauseF) == 0) {
            value = obj->trans.y;
            work->velY += -4.0;
            obj->trans.y += work->velY;
            if (work->isInHole == 0) {
                if (craneGame_FloorHit(obj) != 0) {
                    work->velY = -16.0f;
                    if (work->isLandSound != 0) {
                        work->isLandSound = 0;
                        PlaySound(0x2C8);
                        if (obj->work[1] != 0) {
                            work->state = -1;
                            craneGame_ExitState = 1;
                        }
                    }
                } else {
                    work->isLandSound = 1;
                }
            } else {
                if (obj->trans.y < 300.0) {
                    hmf = HmfModelData[craneGame_HoleModel].hmf;
                    if (obj->trans.x != hmf->nodes->basePos.x) {
                        if (hmf->nodes->basePos.x < obj->trans.x) {
                            obj->trans.x -= 20.0;
                            if (obj->trans.x < hmf->nodes->basePos.x) {
                                obj->trans.x = hmf->nodes->basePos.x;
                            }
                        } else {
                            obj->trans.x += 20.0;
                            if (hmf->nodes->basePos.x < obj->trans.x) {
                                obj->trans.x = hmf->nodes->basePos.x;
                            }
                        }
                    }
                    if (obj->trans.z != hmf->nodes->basePos.z) {
                        if (hmf->nodes->basePos.z < obj->trans.z) {
                            obj->trans.z -= 20.0;
                            if (obj->trans.z < hmf->nodes->basePos.z) {
                                obj->trans.z = hmf->nodes->basePos.z;
                            }
                        } else {
                            obj->trans.z += 20.0;
                            if (hmf->nodes->basePos.z < obj->trans.z) {
                                obj->trans.z = hmf->nodes->basePos.z;
                            }
                        }
                    }
                }

                if ((value >= 300.0) && (obj->trans.y < 300.0)) {
                    PlaySound(0x2C9);
                    omVibrate(craneGame_CranePlayerNo, 20, 0, 20);
                    switch (obj->work[0]) {
                    default: //captured a player
                        coins = GwPlayer[craneGame_CatcherPlayerNo[obj->work[0]]].coins / 3;
                        GwPlayer[craneGame_CranePlayerNo].coins_mg += coins;
                        GwPlayer[craneGame_CatcherPlayerNo[obj->work[0]]].coins_mg = GwPlayer[craneGame_CatcherPlayerNo[obj->work[0]]].coins_mg - coins;
                        craneGame_ShownCoins[craneGame_CatcherPlayerNo[obj->work[0]]] += GwPlayer[craneGame_CatcherPlayerNo[obj->work[0]]].coins_mg;
                        break;
                    case 3: //captured single coin
                        GwPlayer[craneGame_CranePlayerNo].coins_mg++;
                        break;
                    case 4: //captured money bag
                        GwPlayer[craneGame_CranePlayerNo].coins_mg += 5;
                        break;
                    case 5: //captured treasure chest
                        GwPlayer[craneGame_CranePlayerNo].coins_mg += 10;
                        break;
                    }
                    if (craneGame_IsIsland == 0) {
                        craneGame_ShownCoins[craneGame_CranePlayerNo] += GwPlayer[craneGame_CranePlayerNo].coins_mg;
                    }
                }
                if (obj->trans.y < -2000.0) {
                    work->state = -1;
                    craneGame_ExitState = 1; //ends the game
                    craneGame_IsCaught = 1;
                }
            }
        }
        if ((work->isInHole != 0) && ((craneGame_HoleStretch(obj->trans.y)) != 0)) {
            craneGame_ShadowFade(craneGame_HoleModel, 0);
        }
        craneGame_PrizePush(obj);

        if (work->width > work->height) {
            value = work->width;
        } else {
            value = work->height;
        }
        craneGame_FieldLimit(&obj->trans.x, &obj->trans.y, &obj->trans.z, 0.0f, 0, 0, value, work->isInHole + 1);
        return;
    case 2:
        if (((omPauseChk()) + omAllPauseF) == 0) {
            if (obj->work[1] != 0) {
                work->state = 1;
                work->isInHole = craneGame_OverHoleCheck(obj);
                work->velY = 0.0f;
                return;
            }
            craneGame_ShadowFade(obj->model[0], 0);
                        if (isPress != 0) {
                work->pressTime = 30 / (s16)craneGame_PressNum[crane->grip];
                omVibrate(craneGame_CranePlayerNo, 5, 0, 5);
            } else {
                work->pressTime--;
            }
            if (work->pressTime <= 0) {
                work->pressTime = 30 / (s16)craneGame_PressNum[crane->grip];
                work->freeTime = 0;
            } else {
                work->freeTime++;
                if (work->freeTime >= 30) {
                    work->pressTime = 30 / (s16)craneGame_PressNum[crane->grip];
                    work->freeTime = 0;
                    obj->work[1] = 1;
                }
            }
            craneGame_PrizeShake(obj, crane->grip);
        }
        break;
    }
}

// Creates the score display.
void craneGame_ScoreInit(omObjData *obj) {
    s16 facePos[BAG_PLAYER_MAX][2] = { { 56, 24 }, { 264, 24 }, { 56, 202 }, { 264, 202 } };
    s16 countPos[BAG_PLAYER_MAX][2] = { { 39, 38 }, { 247, 38 }, { 39, 216 }, { 247, 216 } };
    s16 anim;
    s16 i;

    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        anim = InitSprite(GwPlayer[i].character + 0x6E);
        craneGame_FaceSpr[i] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(craneGame_FaceSpr[i], facePos[i][0], facePos[i][1]);
    }
    anim = InitSprite(0x74);
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        craneGame_CountSpr[i] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(craneGame_CountSpr[i], countPos[i][0], countPos[i][1]);
    }
    anim = InitSprite(0x87);
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        craneGame_NumberSpr[i][0] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(craneGame_NumberSpr[i][0], craneGame_NumberPos[i][0], craneGame_NumberPos[i][1]);
        craneGame_NumberSpr[i][1] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(craneGame_NumberSpr[i][1], craneGame_NumberPos[i][0] + 12, craneGame_NumberPos[i][1]);
        craneGame_NumberSpr[i][2] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(craneGame_NumberSpr[i][2], craneGame_NumberPos[i][0] + 24, craneGame_NumberPos[i][1]);
    }
    craneGame_ScoreObj = obj;
    obj->work[1] = 0;
    obj->func_ptr = craneGame_ScoreMain;
    craneGame_ScoreHide();
}

// Writes the coins of the players as numbers.
void craneGame_ScoreMain(omObjData *obj) {
    s32 i;
    s32 coins;
    s32 digit;
    s32 x;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                coins = craneGame_ShownCoins[i];
                if (coins >= 1000) {
                    coins = 999;
                }
                ShowBasicSprite(craneGame_NumberSpr[i][2]);
                x = 0;
                digit = coins / 100;
                if (digit == 0) {
                    espDispOff(craneGame_NumberSpr[i][2]);
                }
                espImageSet(craneGame_NumberSpr[i][2], digit);
                SetBasicSpritePos(craneGame_NumberSpr[i][2], craneGame_NumberPos[i][0] + x, craneGame_NumberPos[i][1]);
                if (digit != 0) {
                    x += 12;
                }
                ShowBasicSprite(craneGame_NumberSpr[i][1]);
                digit = coins % 100 / 10;
                if (digit == 0 && coins / 100 == 0) {
                    espDispOff(craneGame_NumberSpr[i][1]);
                }
                espImageSet(craneGame_NumberSpr[i][1], digit);
                SetBasicSpritePos(craneGame_NumberSpr[i][1], craneGame_NumberPos[i][0] + x, craneGame_NumberPos[i][1]);
                if (digit != 0 || coins / 100 != 0) {
                    x += 12;
                }
                espImageSet(craneGame_NumberSpr[i][0], coins % 10);
                SetBasicSpritePos(craneGame_NumberSpr[i][0], craneGame_NumberPos[i][0] + x, craneGame_NumberPos[i][1]);
            }
            break;
    }
}

// Shows the coins of the players.
void craneGame_ScoreShow(void) {
    s32 i;

    craneGame_ScoreObj->work[1] = 1;
    for (i = 0; i < MAX_PLAYERS; i++) {
        ShowBasicSprite(craneGame_NumberSpr[i][0]);
        ShowBasicSprite(craneGame_NumberSpr[i][1]);
        ShowBasicSprite(craneGame_NumberSpr[i][2]);
        ShowBasicSprite(craneGame_FaceSpr[i]);
        ShowBasicSprite(craneGame_CountSpr[i]);
    }
}

// Hides the coins of the players.
void craneGame_ScoreHide(void) {
    s32 i;

    craneGame_ScoreObj->work[1] = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        espDispOff(craneGame_NumberSpr[i][0]);
        espDispOff(craneGame_NumberSpr[i][1]);
        espDispOff(craneGame_NumberSpr[i][2]);
        espDispOff(craneGame_FaceSpr[i]);
        espDispOff(craneGame_CountSpr[i]);
    }
}

// Sets the coins that are shown for a player.
void craneGame_ScoreSet(s32 playerNo, s32 coins) {
    s32 value;

    value = (coins >= 0) ? coins : 0;
    if (value > 999) {
        value = 999;
    }
    craneGame_ShownCoins[playerNo] = value;
}
