// Hot Rope Jump, a minigame for four players. A rope of 13 flames turns faster and faster, and all have to jump over it 20 times, 40 times in the
// Minigame Island.
// If everybody makes it, each one gets 10 coins. The first player who is hit pays up to 15 coins, and the others get 5.
// Mario Party 2 has it as ovl_0C_HotRopeJump, with other rules.
#include "common.h"
#include "HotRopeJump.h"

s32 hotRopeJump_Goal = 20; // number of jumps
// 0 and 1: the players come in, 2: start, 3: game, 9: result, 10: result in the Minigame Island, 11: end
s32 hotRopeJump_State = 0;
s16 hotRopeJump_IsEnding = 0; // all stand on their places, or somebody was hit
s32 hotRopeJump_LoserNo = -1; // -1: nobody was hit
u16 hotRopeJump_ComPlayers = 0; // players of the computer, one bit each
s32 hotRopeJump_Places[4] = { 0 }; // place of each player on the rope
s32 hotRopeJump_PlaceOwners[] = { 0, 1, 2, 3 }; // places that are still free, -1: taken
f32 hotRopeJump_ZoomStep = 0.0f; // added to the camera and then cleared
s32 hotRopeJump_IsIsland = 0; // the game is played in the Minigame Island

s32 hotRopeJump_DigitPos[][2] = {
    { 240, 24 },
    { 256, 24 },
    { 272, 40 },
    { 288, 40 },
};

f32 hotRopeJump_PlaceZ[] = { -2.4f, -0.8f, 0.8f, 2.4f };
omObjData *hotRopeJump_FallenObj = NULL; // the player that the camera follows
s32 hotRopeJump_IntroTimer = 0;
s32 hotRopeJump_Unused = 0; // not used
s32 hotRopeJump_JumpCount = 0; // turns of the rope up to now
s32 hotRopeJump_TurnTime = 150; // gets shorter, 60 at the end
f32 hotRopeJump_LastSwing = -360.0f;
f32 hotRopeJump_IsTurnCounted = 1.0f;
s32 hotRopeJump_FinishTimer = 0;
s32 hotRopeJump_IsSkipped = 0;
s16 hotRopeJump_JumpTimes[4] = { 0 }; // how long each player held the button for the jump
u16 hotRopeJump_ReadyPlayers = 0; // players who stand on their place, one bit each
s16 hotRopeJump_EffectFilters[] = { 0, 12288, 8192, 0, 0, 0, 0, 0, 0, 0 }; // texture filter for each kind of effect

// Starts the minigame and adds its objects.
void hotRopeJump_OvlEntry(void) {
    s16 i;
    s32 pos;
    u8 cam;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    omInitObjMan(50, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    hotRopeJump_CameraSet(1600.0f, 0.0f, 100.0f, 100.0f, -30.0f, -50.0f, 0.0f);
    hotRopeJump_ExitState = 0;
    mgPlayStat = MG_PLAY_GAME;
    hotRopeJump_IsIsland = _CheckFlag(FLAG_ISLAND);
    if (hotRopeJump_IsIsland != 0) {
        hotRopeJump_Goal = 40;
    }
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    hotRopeJump_MainObj = omAddObj(1, 0, 0, -1, hotRopeJump_MainInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, hotRopeJump_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, hotRopeJump_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, hotRopeJump_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, hotRopeJump_Player4Init);
    hotRopeJump_StageCreate();
    hotRopeJump_OldMaxSpeed = MgSpeedMax;
    hotRopeJump_OldJumpSpeed = MgJumpSpeed;
    hotRopeJump_OldGravity = MgGravity;
    hotRopeJump_OldFallTimeMax = MgFallTimeMax;
    for (i = 0; i < ROPE_PLAYER_MAX; i++) {
        do {
            pos = rand8() & 3;
        } while (hotRopeJump_PlaceOwners[pos] == -1);
        hotRopeJump_Places[i] = hotRopeJump_PlaceOwners[pos];
        hotRopeJump_PlaceOwners[pos] = -1;
    }
    MgJumpSpeed = 1.6f;
    MgGravity = 0.175f;
    SetFadeInTypeAndTime(0, 16);
}

// Sets the start values of the game.
void hotRopeJump_MainInit(omObjData *obj) {
    void *data;
    s32 anim;
    s32 i;

    obj->func_ptr = hotRopeJump_Main;
    hotRopeJump_EffectInit(16);
    data = DataRead(0x420008);
    hotRopeJump_SmokeAnim = SprAnimRead(data);
    DataClose(data);
    hotRopeJump_EffectDraw();
    data = DataRead(0x7C);
    anim = SprAnimRead(data);
    DataClose(data);
    hotRopeJump_DigitGroup = SprCreate(4, 0);
    for (i = 0; i < 4; i++) {
        SprAnimSet(hotRopeJump_DigitGroup, i, anim, 0);
        SprPosSet(hotRopeJump_DigitGroup, i, hotRopeJump_DigitPos[i][0], hotRopeJump_DigitPos[i][1]);
        SprScaleSet(hotRopeJump_DigitGroup, i, 1.0f, 1.0f);
        HuSprAlphaSet(hotRopeJump_DigitGroup, i, 0x100);
        SprAttrSet(hotRopeJump_DigitGroup, i, HUSPR_ATTR_XLU);
        HuSprAnmModeSet(hotRopeJump_DigitGroup, i, HUSPR_ANM_STOP);
    }
    SprBankSet(hotRopeJump_DigitGroup, 2, hotRopeJump_Goal / 10);
    SprBankSet(hotRopeJump_DigitGroup, 3, hotRopeJump_Goal % 10);
    data = DataRead(0x420009);
    anim = SprAnimRead(data);
    DataClose(data);
    hotRopeJump_SlashGroup = SprCreate(1, 0);
    SprAnimSet(hotRopeJump_SlashGroup, 0, anim, 0);
    SprPosSet(hotRopeJump_SlashGroup, 0, 264, 32);
    SprScaleSet(hotRopeJump_SlashGroup, 0, 2.0f, 2.0f);
    HuSprAlphaSet(hotRopeJump_SlashGroup, 0, 0x100);
    SprAttrSet(hotRopeJump_SlashGroup, 0, HUSPR_ATTR_XLU);
    HuSprAnmModeSet(hotRopeJump_SlashGroup, 0, HUSPR_ANM_STOP);
}

// Waits for the end of the fade and leaves.
void hotRopeJump_ExitCheck(omObjData *obj) {
    hotRopeJump_EffectDraw();
    hotRopeJump_CameraUpdate(obj);
    if (WipeStatGet() == 0) {
        hotRopeJump_Cleanup();
        omOvlReturnEx(1);
    }
}

Gfx hotRopeJump_SetupRdpDl[] = {
    gsSPSegment(0, 0),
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

Gfx hotRopeJump_SetupRspDl[] = {
    gsSPClearGeometryMode(0xFFFFFFFF),
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPClipRatio(FRUSTRATIO_2),
    gsSPEndDisplayList(),
};

Gfx hotRopeJump_SetupDl[] = {
    gsSPDisplayList(hotRopeJump_SetupRspDl),
    gsSPDisplayList(hotRopeJump_SetupRdpDl),
    gsSPEndDisplayList(),
};

Gfx hotRopeJump_FloorSetupDl[] = { // settings for the floor
    gsDPPipeSync(),
    gsSPDisplayList(hotRopeJump_SetupDl),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPSetGeometryMode(G_ZBUFFER | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH),
    gsDPSetBlendColor(0, 0, 0, 0),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 255),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

Vtx_t hotRopeJump_TorchVtx[] = { // flame of a torch
    { { -120, 300, 0 }, 0, { 0, 0 }, { 255, 255, 255, 0 } },
    { { 120, 300, 0 }, 0, { 2048, 0 }, { 255, 255, 255, 0 } },
    { { 100, -100, 0 }, 0, { 2048, 4096 }, { 255, 255, 255, 16 } },
    { { -100, -100, 0 }, 0, { 0, 4096 }, { 255, 255, 255, 16 } },
    { { 0, 0, 0 }, 0, { 1024, 3072 }, { 255, 255, 255, 240 } },
    { { -100, 50, 50 }, 0, { 0, 0 }, { 0, 0, 0, 255 } },
    { { 100, 50, 50 }, 0, { 4096, 0 }, { 0, 0, 0, 255 } },
    { { 100, -50, 50 }, 0, { 4096, 2048 }, { 0, 0, 0, 255 } },
    { { -100, -50, 50 }, 0, { 0, 2048 }, { 0, 0, 0, 255 } },
};

s16 hotRopeJump_TorchStep = 0; // TORCH_...
s16 hotRopeJump_TorchTimer = 0;
s16 hotRopeJump_TorchTimes[] = { 80, 30, 0x7800, 0x7800, 30, 0, 0, 0 }; // length of each step, 0: the end

Vtx_t hotRopeJump_RopeVtx[] = { // flame of the rope
    { { -70, 150, 0 }, 0, { 0, 0 }, { 255, 255, 255, 0 } },
    { { 70, 150, 0 }, 0, { 2048, 0 }, { 255, 255, 255, 0 } },
    { { 50, -50, 0 }, 0, { 2048, 4096 }, { 255, 255, 255, 16 } },
    { { -50, -50, 0 }, 0, { 0, 4096 }, { 255, 255, 255, 16 } },
    { { 0, 0, 0 }, 0, { 1024, 3072 }, { 255, 255, 255, 240 } },
    { { -50, 25, 25 }, 0, { 0, 0 }, { 0, 0, 0, 255 } },
    { { 50, 25, 25 }, 0, { 4096, 0 }, { 0, 0, 0, 255 } },
    { { 50, -25, 25 }, 0, { 4096, 2048 }, { 0, 0, 0, 255 } },
    { { -50, -25, 25 }, 0, { 0, 2048 }, { 0, 0, 0, 255 } },
};

s16 hotRopeJump_RopeTimer = 0;
s16 hotRopeJump_RopeStep = 0;
s16 hotRopeJump_RopeTimes[] = { 90, 128, 128, 0 }; // length of each step, 0: the end

// Loads player 1.
void hotRopeJump_Player1Init(omObjData *obj) {
    hotRopeJump_PlayerInit(obj, 0);
    hotRopeJump_WorkSet(obj, &hotRopeJump_Players[0]);
    MgObjTransSet(obj, -800.0f, 0.0f, -800.0f);
    hotRopeJump_Players[0].target.x = 0.0f;
    hotRopeJump_Players[0].target.y = 0.0f;
    hotRopeJump_Players[0].target.z = hotRopeJump_PlaceZ[hotRopeJump_Places[0]] * 100.0;
    hotRopeJump_Players[0].speed = 20;
}

// Loads player 2.
void hotRopeJump_Player2Init(omObjData *obj) {
    hotRopeJump_PlayerInit(obj, 1);
    hotRopeJump_WorkSet(obj, &hotRopeJump_Players[1]);
    MgObjTransSet(obj, -800.0f, 0.0f, -800.0f);
    hotRopeJump_Players[1].target.x = 0.0f;
    hotRopeJump_Players[1].target.y = 0.0f;
    hotRopeJump_Players[1].target.z = hotRopeJump_PlaceZ[hotRopeJump_Places[1]] * 100.0;
    hotRopeJump_Players[1].speed = 20;
}

// Loads player 3.
void hotRopeJump_Player3Init(omObjData *obj) {
    hotRopeJump_PlayerInit(obj, 2);
    hotRopeJump_WorkSet(obj, &hotRopeJump_Players[2]);
    MgObjTransSet(obj, -800.0f, 0.0f, -800.0f);
    hotRopeJump_Players[2].target.x = 0.0f;
    hotRopeJump_Players[2].target.y = 0.0f;
    hotRopeJump_Players[2].target.z = hotRopeJump_PlaceZ[hotRopeJump_Places[2]] * 100.0;
    hotRopeJump_Players[2].speed = 20;
}

// Loads player 4.
void hotRopeJump_Player4Init(omObjData *obj) {
    hotRopeJump_PlayerInit(obj, 3);
    hotRopeJump_WorkSet(obj, &hotRopeJump_Players[3]);
    MgObjTransSet(obj, -800.0f, 0.0f, -800.0f);
    hotRopeJump_Players[3].target.x = 0.0f;
    hotRopeJump_Players[3].target.y = 0.0f;
    hotRopeJump_Players[3].target.z = hotRopeJump_PlaceZ[hotRopeJump_Places[3]] * 100.0;
    hotRopeJump_Players[3].speed = 20;
}

// Loads a player and its motions.
void hotRopeJump_PlayerInit(omObjData *obj, s32 playerNo) {
    s32 winFiles[5] = { 15, 56, 57, 58, 59 };
    s32 loseFiles[5] = { 16, 60, 61, 62, 63 };
    PlayerData *work;
    s32 rnd;
    s32 file;
    s32 dir;
    u8 charNo;

    charNo = GwPlayer[playerNo].character;
    dir = CharFileNoTbl[charNo].motionDir;
    file = CharFileNoTbl[charNo].model[0];
    MgShadowTypeSet(0);
    MgPlayerCreate(obj, dir, file, playerNo, 0xD9, 0x2D9);
    obj->func_ptr = hotRopeJump_PlayerMain;
    work = obj->data;
    work->unk_DC = 0;
    work->playerNo = playerNo;
    if (GwPlayer[playerNo].flags & 1) {
        hotRopeJump_ComPlayers |= 1 << playerNo;
    }
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 5, 1, 0x13);
    rnd = rand8() & 1;
    MgPlayerMotionRegister(obj, 0xD, dir | winFiles[rnd], 1, 0x78);
    MgPlayerMotionRegister(obj, 0xE, dir | loseFiles[rnd], 1, 0x78);
    MgPlayerMotionRegister(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 0x1E, dir | 0x63, 0, 0);
    MgPlayerMotionRegister(obj, 0x1F, dir | 0x64, 0, 0);
    MgPlayerMotionRegister(obj, 0x21, dir | 0x68, 2, 0);
    MgPlayerMotionRegister(obj, 0x22, dir | 0x69, 2, 0);
    MgPlayerMotionRegister(obj, 0x23, dir | 0x49, 1, 0);
    MgObjTransSet(obj, 0.0f, 0.0f, 0.0f);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    MgPlayerMotionSet(obj, 2);
    MgPlayerMotionUpdate(obj);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
}

// The rules: start, turns of the rope, result and end. The rope gets faster after every fifth turn.
void hotRopeJump_Main(omObjData *obj) {
    Vec pos;
    Vec screenPos;
    f32 angle;
    f32 diff;
    s32 i;
    s32 coins;

    hotRopeJump_BufferNo = (hotRopeJump_BufferNo + 1) % 3;
    if (omSysExitReq == 1) {
        hotRopeJump_ExitState = -1;
        HuAudSeqStop();
        obj->func_ptr = hotRopeJump_ExitCheck;
    }
    switch (hotRopeJump_State) {
    case 0:
        if (WipeStatGet() == 0) {
            if (hotRopeJump_IntroTimer != 0) {
                if (hotRopeJump_IntroTimer >= 60) {
                    hotRopeJump_State = 1;
                    hotRopeJump_IntroTimer = 0;
                }
            }
            hotRopeJump_IntroTimer++;
        }
        break;
    case 1:
        hotRopeJump_IntroTimer++;
        if (hotRopeJump_IsEnding != 0) {
            hotRopeJump_State = 2;
            hotRopeJump_IsEnding = 0;
            hotRopeJump_IntroTimer = 0;
        }
        break;
    case 2:
        if (hotRopeJump_IntroTimer == 0) {
            GMesCreate(0);
            if (hotRopeJump_IsIsland == 0) {
                PlayMusic(0x22);
            } else {
                PlayMusic(0x1C);
            }
            hotRopeJump_IntroTimer++;
        } else if (GMesStatAllGet() == 0) {
            hotRopeJump_State = 3;
            hotRopeJump_IntroTimer = 30;
            hotRopeJump_RopeStart();
            hotRopeJump_SpeedTarget = hotRopeJump_Speed = 360.0 / (hotRopeJump_TurnTime * 0.5) * 0.1;
            hotRopeJump_RopeSpeedSet(hotRopeJump_Speed);
        }
        break;
    case 3:
        angle = ((f32 *) hotRopeJump_Segments)[0x198];
        if (angle >= 270.0f) {
            if (hotRopeJump_IsTurnCounted == 0.0f) {
                hotRopeJump_JumpCount++;
            }
            if (hotRopeJump_JumpCount % 5 == 0 && hotRopeJump_JumpCount != 0) {
                if (hotRopeJump_IsTurnCounted != 0.0f) {
                    hotRopeJump_RopeSpeedSet((hotRopeJump_SpeedTarget - hotRopeJump_Speed) * cosdf(360.0f - angle) + hotRopeJump_Speed);
                } else if (hotRopeJump_IsIsland != 0 && hotRopeJump_JumpCount == 20) {
                    hotRopeJump_TurnTime = 150;
                    hotRopeJump_SpeedTarget = 0.48f;
                } else if (hotRopeJump_TurnTime > 60) {
                    hotRopeJump_TurnTime -= 30;
                    hotRopeJump_SpeedTarget = 360.0 / (hotRopeJump_TurnTime * 0.5) * 0.1;
                }
            }
            hotRopeJump_IsTurnCounted = 1.0f;
        } else if (angle < hotRopeJump_LastSwing) {
            hotRopeJump_Speed = hotRopeJump_SpeedTarget;
            hotRopeJump_RopeSpeedSet(hotRopeJump_Speed);
            hotRopeJump_IsTurnCounted = 0.0f;
            if (hotRopeJump_IsEnding == 0 && hotRopeJump_JumpCount < 100) {
                SprBankSet(hotRopeJump_DigitGroup, 0, hotRopeJump_JumpCount / 10);
                SprBankSet(hotRopeJump_DigitGroup, 1, hotRopeJump_JumpCount % 10);
            }
            if (hotRopeJump_JumpCount >= hotRopeJump_Goal || hotRopeJump_IsEnding != 0) {
                if (hotRopeJump_LoserNo != -1 && hotRopeJump_IsIsland == 0) {
                    GMesCreate(14);
                } else {
                    GMesCreate(2);
                }
                HuAudSeqFadeOut(90);
                if (hotRopeJump_IsIsland != 0) {
                    hotRopeJump_State = 10;
                } else {
                    hotRopeJump_State = 9;
                }
                hotRopeJump_RopeStop();
                hotRopeJump_IntroTimer = 30;
                if (hotRopeJump_FallenObj != NULL) {
                    hotRopeJump_CameraMoveTo(800.0f, hotRopeJump_FallenObj->trans.x, 200.0f, hotRopeJump_FallenObj->trans.z, -30.0f, -50.0f, 0.0f, 30);
                }
            }
        }
        hotRopeJump_LastSwing = angle;
        if (hotRopeJump_LoserNo != -1) {
            hotRopeJump_FallenObj = MgPlayerObjs[hotRopeJump_LoserNo];
        }
        break;
    case 9:
        if (hotRopeJump_FallenObj != NULL && hotRopeJump_FallenObj->trans.y <= 180.0) {
            hotRopeJump_CameraMoveTo(1800.0f, 0.0f, 100.0f, 0.0f, -30.0f, -90.0f, 0.0f, 45);
            hotRopeJump_FallenObj = NULL;
        }
        hotRopeJump_CameraAdd(hotRopeJump_ZoomStep, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        hotRopeJump_ZoomStep = 0.0f;
        if (hotRopeJump_FinishTimer == 0) {
            if (GMesStatAllGet() & 2) {
                if (hotRopeJump_LoserNo == -1) {
                    PlayMusic(0x33);
                    for (i = 0; i < 4; i++) {
                        GwPlayer[i].coins_mg += 10;
                    }
                } else {
                    PlayMusic(0x34);
                }
                for (i = 0; i < 4; i++) {
                    SprAttrSet(hotRopeJump_DigitGroup, i, 0x8000);
                }
                SprAttrSet(hotRopeJump_SlashGroup, 0, 0x8000);
                hotRopeJump_FinishTimer++;
            }
        } else {
            if (hotRopeJump_LoserNo == -1) {
                if (hotRopeJump_FinishTimer >= 95) {
                    hotRopeJump_State = 11;
                }
            } else {
                if (hotRopeJump_FinishTimer == 18) {
                    GMesCreate(5, GwPlayer[hotRopeJump_LoserNo].character);
                    CharFXPlay(0x449, GwPlayer[hotRopeJump_LoserNo].character + 1);
                    coins = GwPlayer[hotRopeJump_LoserNo].coins;
                    if (coins >= 15) {
                        coins = 15;
                    }
                    for (i = 0; i < 4; i++) {
                        if (i == hotRopeJump_LoserNo) {
                            GwPlayer[i].coins_mg -= coins;
                        } else {
                            GwPlayer[i].coins_mg += 5;
                        }
                    }
                } else if (hotRopeJump_FinishTimer >= 90) {
                    hotRopeJump_State = 11;
                }
            }
            for (i = 0; i < 4; i++) {
                if (ContBtnTrg[GwPlayer[i].port] & 0x9000) {
                    hotRopeJump_IsSkipped = 1;
                }
            }
            if (hotRopeJump_IsSkipped != 0 && hotRopeJump_FinishTimer >= 60) {
                HuSndSeFadeOut(90);
                hotRopeJump_State = 11;
            }
            hotRopeJump_FinishTimer++;
        }
        break;
    case 10:
        if (hotRopeJump_FallenObj != NULL) {
            if (hotRopeJump_FallenObj->trans.y <= 180.0) {
                hotRopeJump_CameraMoveTo(1800.0f, 0.0f, 100.0f, 0.0f, -30.0f, -90.0f, 0.0f, 45);
                hotRopeJump_FallenObj = NULL;
            }
            hotRopeJump_CameraAdd(hotRopeJump_ZoomStep, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            hotRopeJump_ZoomStep = 0.0f;
        }
        if (hotRopeJump_FinishTimer == 0) {
            if (hotRopeJump_LoserNo == -1) {
                for (i = 0; i < 4; i++) {
                    GwPlayer[i].coins_mg += 10;
                }
            } else {
                coins = GwPlayer[hotRopeJump_LoserNo].coins;
                if (coins >= 15) {
                    coins = 15;
                }
                for (i = 0; i < 4; i++) {
                    if (i == hotRopeJump_LoserNo) {
                        GwPlayer[i].coins_mg -= coins;
                    } else {
                        GwPlayer[i].coins_mg += 5;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                SprAttrSet(hotRopeJump_DigitGroup, i, 0x8000);
            }
            SprAttrSet(hotRopeJump_SlashGroup, 0, 0x8000);
        } else if (hotRopeJump_FinishTimer >= 60) {
            hotRopeJump_State = 11;
        }
        hotRopeJump_FinishTimer++;
        break;
    case 11:
        if (hotRopeJump_IsIsland == 0) {
            hotRopeJump_CameraAdd(hotRopeJump_ZoomStep, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        }
        hotRopeJump_ZoomStep = 0.0f;
        hotRopeJump_ExitState = -1;
        HuAudSeqFadeOut(90);
        if (hotRopeJump_IsIsland != 0) {
            HuAudFXAllFadeOut(40);
        }
        InitFadeOut(0, 20);
        obj->func_ptr = hotRopeJump_ExitCheck;
        break;
    }
    if (hotRopeJump_FallenObj != NULL) {
        pos.x = hotRopeJump_FallenObj->trans.x;
        pos.y = hotRopeJump_FallenObj->trans.y > 180.0 ? hotRopeJump_FallenObj->trans.y + 180.0 : 180.0f;
        pos.z = hotRopeJump_FallenObj->trans.z;
        hotRopeJump_ScreenPosGet(0, &pos, &screenPos.x);
        if (screenPos.y < 48.0f) {
            diff = -(screenPos.y - 48.0f) / 24.0f;
            hotRopeJump_CameraAdd(0.0f, 0.0f, diff * 10.0f, 0.0f, diff * 1.25, 0.0f, 0.0f);
        } else if (screenPos.y > 184.0f) {
            diff = -(screenPos.y - 184.0f) / 24.0f;
            hotRopeJump_CameraAdd(0.0f, 0.0f, diff * 10.0f, 0.0f, diff * 1.25, 0.0f, 0.0f);
        }
        if (screenPos.x < 56.0f) {
            diff = screenPos.x - 56.0f;
            hotRopeJump_CameraAdd(0.0f, 0.0f, 0.0f, diff / 28.0f, 0.0f, 0.0f, 0.0f);
        } else if (screenPos.x > 272.0f) {
            diff = screenPos.x - 264.0f;
            hotRopeJump_CameraAdd(0.0f, 0.0f, 0.0f, diff / 28.0f, 0.0f, 0.0f, 0.0f);
        }
    }
    hotRopeJump_EffectDraw();
    if (hotRopeJump_State >= 3) {
        hotRopeJump_CameraUpdate(obj);
    }
}

// Runs a player every frame: runs to the place, jumps, or flies away on fire after a hit.
void hotRopeJump_PlayerMain(omObjData *obj) {
    Vec3f old;
    Vec3f vec;
    Vec3f zoomNeed;
    PlayerData *data;
    RopePlayerWork *work;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 scale;
    s32 motionFlag;
    s32 hit;
    u16 jumpTime;
    u16 button;
    u16 trigger;
    s8 port;

    trigger = 0;
    button = 0;
    data = obj->data;
    work = hotRopeJump_WorkGet(obj);
    angle = obj->rot.y;
    port = data->port;
    jumpTime = hotRopeJump_JumpTimes[data->playerNo];
    motionFlag = MgPlayerStateGet((s32) obj);
    x = obj->trans.x;
    old.x = x;
    y = obj->trans.y;
    old.y = y;
    z = obj->trans.z;
    old.z = z;
    if (!(GwPlayer[data->playerNo].flags & 1) && hotRopeJump_State == 3) {
        trigger = ContBtnTrg[port];
        button = ContBtn[port];
    }
    switch (hotRopeJump_State) {
    case 0:
        work->state = work->work[0][0] = work->work[0][1] = work->work[0][2] = work->work[0][3] = 0;
        work->flags = 0x100;
        angle = atan2df(work->target.x - obj->trans.x, work->target.z - obj->trans.z);
        break;
    case 1:
        switch (work->work[0][0]) {
        case 0:
            if ((x - work->target.x) * (x - work->target.x) + (z - work->target.z) * (z - work->target.z) <= 22500.0) {
                work->time = 10;
                work->work[0][0] = 1;
                MgPlayerMotionSet(obj, 0x11);
                work->moveX = sindf(angle) * 0.7 * 100.0;
                work->moveZ = cosdf(angle) * 0.7 * 100.0;
                CharFXPlayPlayer(0x120, data->playerNo);
            }
            break;
        case 1:
            MgPlayerEffectPlay((s32) obj, 4, x + work->moveX, y, z + work->moveZ, 0, angle + 180.0f);
            if ((x - work->target.x) * (x - work->target.x) + (z - work->target.z) * (z - work->target.z) <= 100.0) {
                work->time = 0;
                work->work[0][0] = 2;
                x = work->target.x;
                y = work->target.y;
                z = work->target.z;
                work->flags = 1;
                MgPlayerMotionSet(obj, 0);
            }
            break;
        case 2:
            MgModelMotionEndHide(obj->model[4]);
            if (fabs(angle) <= 2.0) {
                hotRopeJump_ReadyPlayers |= 1 << data->playerNo;
                angle = 0.0f;
            } else {
                angle -= 2.0;
            }
            break;
        }
        x += sindf(angle) * work->time;
        z += cosdf(angle) * work->time;
        if (hotRopeJump_ReadyPlayers == 0xF) {
            hotRopeJump_IsEnding = 1;
        }
        break;
    case 3:
        hit = hotRopeJump_RopeHitCheck(obj);
        if (hit == 1 && hotRopeJump_LoserNo == -1) {
            data->jumpSpeed = 100.0f;
            work->state = 1;
            work->work[0][1] = 1;
            work->fallPos.x = x;
            work->fallPos.y = 0.0f;
            work->fallPos.z = z;
            work->flags = 8;
            MgPlayerMotionSet(obj, 0x23);
            hotRopeJump_LoserNo = data->playerNo;
            PlaySound(0x335);
            hotRopeJump_IsEnding = 1;
            omVibrate(data->playerNo, 30, 0, 30);
            CharFXPlay(0x45E, GwPlayer[data->playerNo].character + 1);
        } else {
            if (hit != 0 && (GwPlayer[data->playerNo].flags & 1)) {
                if (hotRopeJump_ComPlayers != 0xF || (rand8() & 3)) {
                    trigger |= 0x8000;
                }
                button |= 0x8000;
            }
            if (button & 0x8000) {
                if ((trigger & 0x8000) && (work->flags & 1)) {
                    if (MgPlayerMotionSet(obj, 6) == 1) {
                        data->jumpSpeed = -MgJumpSpeed * 0.55;
                        work->flags = 2;
                        CharFXPlayPlayer(0x127, data->playerNo);
                        jumpTime++;
                    }
                } else if (jumpTime != 0) {
                    if (jumpTime < 8) {
                        jumpTime++;
                        data->jumpSpeed -= MgJumpSpeed * 0.075;
                    } else {
                        jumpTime = 0;
                    }
                }
            } else if (jumpTime != 0) {
                jumpTime = 0;
            }
            hotRopeJump_JumpTimes[data->playerNo] = jumpTime;
        }
        break;
    case 9:
    case 11:
        if ((GMesStatAllGet() & 2) && work->state == 0 && (work->flags & 1)) {
            if (hotRopeJump_LoserNo == -1) {
                data->angle = angle = CRot.y;
                MgPlayerMotionSet(obj, 0xD);
                work->flags = 0x10;
            } else {
                MgPlayerMotionSet(obj, 0xE);
                work->flags = 0x20;
            }
        }
        vec.x = x;
        vec.y = 0.0f;
        vec.z = z;
        hotRopeJump_ZoomNeedGet(0, &vec, &zoomNeed, 0.7f, 0.7f);
        if (hotRopeJump_ZoomStep == 0.0 || hotRopeJump_ZoomStep < zoomNeed.z) {
            hotRopeJump_ZoomStep = zoomNeed.z;
        }
        if (hotRopeJump_ZoomStep >= 25.0) {
            hotRopeJump_ZoomStep = 25.0f;
        } else if (hotRopeJump_ZoomStep <= -25.0) {
            hotRopeJump_ZoomStep = -25.0f;
        }
        break;
    }
    switch (work->flags & 0xF) {
    case 2:
        y += data->jumpSpeed * data->jumpSpeed * ((data->jumpSpeed >= 0.0f) ? -35.0f : 35.0f);
        data->jumpSpeed += MgGravity;
        if (y <= 0.0) {
            data->jumpSpeed = 1000.0f;
            MgPlayerMotionSet(obj, 0x15);
            work->flags = 4;
            y = 0.0f;
        }
        break;
    case 4:
        if (motionFlag & 1) {
            MgPlayerMotionSet(obj, 0);
            work->flags = 1;
        }
        break;
    case 8:
        y += data->jumpSpeed;
        data->jumpSpeed -= 5.0;
        if (work->flags & 0x20) {
            x = sindf(work->work[0][1] * 1.5) * 2.5 * 100.0;
            z = sindf(work->work[0][1] * 3) * 2.5 * 100.0 + work->fallPos.z;
            data->angle = angle = atan2df(x - old.x, z - old.z);
            work->work[0][1] = (s16) (work->work[0][1] + 1) % 240;
        }
        if (y <= 0.0) {
            y = 0.0f;
            data->jumpSpeed = 40.0f;
            work->flags |= 0x20;
            HuAudFXPlayPlayerChecked(0x33B, 3);
        }
        if (work->work[0][1] & 1) {
            hotRopeJump_SmokeCreate(x, y, z);
        }
        break;
    }
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->rot.y = angle;
    scale = 1.0 - y / 2000.0;
    Hu3DModelPosSet(obj->model[1], x, 0.0f, z);
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    MgPlayerMotionUpdate(obj);
}

// Leaves a cloud of smoke behind a player who flies away.
void hotRopeJump_SmokeCreate(f32 x, f32 y, f32 z) {
    s16 effect = hotRopeJump_EffectCreate(hotRopeJump_SmokeAnim, ROPE_EFFECT_ONCE | 0x8);

    hotRopeJump_EffectPosSet(effect, x, y, z);
    hotRopeJump_EffectScaleSet(effect, 3.0f, 3.0f, 1.0f);
    hotRopeJump_EffectColorSet(effect, 0xC0, 0xC0, 0xC0, 0xFF);
    hotRopeJump_EffectSpeedSet(effect, 4.0f);
}

// Finds the part of the rope over a player and checks if it hits. A computer player jumps on ROPE_HIT_SOON.
s32 hotRopeJump_RopeHitCheck(omObjData *obj) {
    RopeSegment *segment = hotRopeJump_Segments;
    f32 x;
    f32 y;
    f32 z;
    f32 t;
    f32 px;
    f32 py;
    f32 pz;
    s32 i;

    for (i = 0; i < ROPE_SEGMENT_MAX - 1; i++, segment++) {
        t = -((segment->pos.x - obj->trans.x) * segment->dir.x + segment->dir.y * (segment->pos.y - (obj->trans.y + 50.0)) + (segment->pos.z - obj->trans.z) * segment->dir.z)
            / (segment->dir.x * segment->dir.x + segment->dir.y * segment->dir.y + segment->dir.z * segment->dir.z);
        if (t < 1.0 && t >= 0.0) {
            break;
        }
    }
    if (i == ROPE_SEGMENT_MAX - 1) {
        return ROPE_HIT_NONE;
    }
    px = t * segment->dir.x + segment->pos.x;
    py = t * segment->dir.y + segment->pos.y;
    pz = t * segment->dir.z + segment->pos.z;
    x = px - obj->trans.x;
    y = py - (obj->trans.y + 50.0);
    z = pz - obj->trans.z;
    if ((x * x + y * y + z * z) <= 2500.0) {
        return ROPE_HIT;
    }
    if (segment->swing >= 225.0 - hotRopeJump_Speed * 7.5 && segment->swing <= 270.0f) {
        return ROPE_HIT_SOON;
    }
    return ROPE_HIT_NONE;
}

// Puts the player settings back and frees the memory.
void hotRopeJump_Cleanup(void) {
    hotRopeJump_StageKill();
    MgSpeedMax = hotRopeJump_OldMaxSpeed;
    MgJumpSpeed = hotRopeJump_OldJumpSpeed;
    MgGravity = hotRopeJump_OldGravity;
    MgFallTimeMax = hotRopeJump_OldFallTimeMax;
    hotRopeJump_EffectKill();
}

// Keeps a pointer in the four work bytes of an object.
void hotRopeJump_WorkSet(omObjData *obj, void *work) {
    PtrBytes color;

    color.rgba = (u32)work;
    obj->work[0] = color.c.r;
    obj->work[1] = color.c.g;
    obj->work[2] = color.c.b;
    obj->work[3] = color.c.a;
}

// Returns the pointer that is kept in the work bytes.
RopePlayerWork *hotRopeJump_WorkGet(omObjData *obj) {
    return (RopePlayerWork *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

// Sets up the particle effects.
void hotRopeJump_EffectInit(u8 count) {
    s16 i;

    hotRopeJump_EffectMax = count;
    for (i = 0; i < ROPE_BUFFER_MAX; i++) {
        hotRopeJump_EffectVtx[i] = HuMemDirectMalloc(hotRopeJump_EffectMax * sizeof(Vtx[8]));
        hotRopeJump_EffectDl[i] = HuMemDirectMalloc(hotRopeJump_EffectMax * sizeof(Gfx[32]));
        hotRopeJump_EffectModelDl[i] = HuMemDirectMalloc(hotRopeJump_EffectMax * sizeof(Gfx[20]));
    }
    hotRopeJump_EffectModel = Hu3DDisplayListModelCreate(0x19, hotRopeJump_EffectModelDl[0], 4);
    D_80103298 = HuMemDirectMalloc(hotRopeJump_EffectMax * sizeof(RopeEffect));
    for (i = 0; i < hotRopeJump_EffectMax; i++) {
        RopeEffect *effect = &D_80103298[i];

        effect->dl = ROPE_EFFECT_FREE;
        effect->type = 0;
        effect->flags = 0;
        effect->anim = 0;
        effect->a = effect->r = effect->g = effect->b = 0xFF;
        effect->time = 0.0f;
        effect->pattern = 0;
        effect->tick = 0;
        effect->speed = 1.0f;
        effect->pos.x = effect->pos.y = effect->pos.z = 0.0f;
        effect->scale.x = effect->scale.y = 0.0f;
    }
}

// Creates a particle effect.
s16 hotRopeJump_EffectCreate(s16 anim, u8 flags) {
    s16 i;

    for (i = 0; i < hotRopeJump_EffectMax; i++) {
        if (D_80103298[i].dl == ROPE_EFFECT_FREE) {
            break;
        }
    }
    D_80103298[i].dl = NULL;
    D_80103298[i].anim = anim;
    D_80103298[i].flags = flags;
    return i;
}

// Sets the speed of an effect.
void hotRopeJump_EffectSpeedSet(s16 no, f32 speed) {
    RopeEffect *effect = &D_80103298[no];

    effect->speed = speed;
}

// Sets the place of an effect.
void hotRopeJump_EffectPosSet(s16 no, f32 x, f32 y, f32 z) {
    RopeEffect *effect = &D_80103298[no];

    effect->pos.x = x;
    effect->pos.y = y;
    effect->pos.z = z;
}

// Sets the size of an effect.
void hotRopeJump_EffectScaleSet(s16 no, f32 x, f32 y, f32 z) {
    RopeEffect *effect = &D_80103298[no];

    effect->scale.x = x;
    effect->scale.y = y;
    effect->scale.z = z;
}

// Adds flags to an effect.
void hotRopeJump_EffectAttrSet(s16 no, s32 flags) {
    RopeEffect *effect = &D_80103298[no];

    effect->flags |= flags;
}

// Sets the color of an effect.
void hotRopeJump_EffectColorSet(s16 no, u8 r, u8 g, u8 b, s32 a) {
    RopeEffect *effect = &D_80103298[no];

    effect->r = r;
    effect->g = g;
    effect->b = b;
    effect->a = a;
}

// Removes an effect.
void hotRopeJump_EffectReset(s16 no) {
    RopeEffect *effect = &D_80103298[no];

    effect->dl = ROPE_EFFECT_FREE;
    effect->hmf = NULL;
    effect->type = 0;
    effect->flags = 0;
    effect->anim = 0;
    effect->a = effect->r = effect->g = effect->b = 0xFF;
    effect->time = 0.0f;
    effect->pattern = 0;
    effect->tick = 0;
    effect->pos.x = effect->pos.y = effect->pos.z = 0.0f;
    effect->scale.x = effect->scale.y = effect->scale.z = 0.0f;
    effect->speed = 1.0f;
}

// Builds the draw commands of all effects and changes their pictures.
void hotRopeJump_EffectGfxBuild(void) {
    Vtx *vtx = hotRopeJump_EffectVtx[hotRopeJump_BufferNo];
    Gfx *gfx = hotRopeJump_EffectDl[hotRopeJump_BufferNo];
    RopeEffect *effect;
    HuSprRes *sprite;
    HuSprBitmap *frame;
    HuSprCelAnm *cel;
    s16 no;
    s16 i;
    s16 width;
    s16 height;
    s16 x;
    s16 y;
    s16 bottom;
    s32 count;
    s32 delay;

    for (no = 0; no < hotRopeJump_EffectMax; no++) {
        effect = &D_80103298[no];
        if (effect->dl == ROPE_EFFECT_FREE || effect->type != 0) {
            continue;
        }
        if (effect->flags & ROPE_EFFECT_HIDE) {
            effect->dl = NULL;
            continue;
        }
        effect->dl = gfx;
        gDPPipeSync(gfx++);
        sprite = HuSprResTbl[(u16)effect->anim];
        if (sprite->pixelBits & 0x8000) {
            gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            gDPSetBlendColor(gfx++, 0, 0, 0, 1);
            gDPSetPrimColor(gfx++, 0, 0, effect->r, effect->g, effect->b, effect->a);
        } else if (effect->a == 0xFF) {
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
            gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        } else {
            gDPSetBlendColor(gfx++, 0, 0, 0, 0);
            gDPSetPrimColor(gfx++, 0, 0, effect->r, effect->g, effect->b, effect->a);
            gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            gDPSetCombineLERP(gfx++, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
        }
        gDPSetTextureFilter(gfx++, hotRopeJump_EffectFilters[(effect->flags & ROPE_EFFECT_FILTER) >> 3]);
        frame = &sprite->images[effect->pattern];
        width = frame->width;
        height = frame->height;
        if (sprite->pixelBits & 0x8000) {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            gDPLoadTextureBlock_4b(gfx++, frame->pixels, G_IM_FMT_I, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ROPE_TILE_MASK(width), ROPE_TILE_MASK(height), G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            if (sprite->pixelBits <= 16) {
                gDPLoadTLUT_pal16(gfx++, 0, sprite->palette);
                gDPLoadTextureBlock_4b(gfx++, frame->pixels, G_IM_FMT_CI, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ROPE_TILE_MASK(width), ROPE_TILE_MASK(height), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(gfx++, sprite->palette);
                gDPLoadTextureBlock(gfx++, frame->pixels, G_IM_FMT_CI, G_IM_SIZ_8b, width, height, 0, G_TX_CLAMP, G_TX_CLAMP, ROPE_TILE_MASK(width), ROPE_TILE_MASK(height), G_TX_NOLOD, G_TX_NOLOD);
            }
        }
        gSPVertex(gfx++, osVirtualToPhysical(vtx), 4, 0);
        gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
        bottom = -height;
        x = -frame->centerX;
        y = frame->centerY;
        vtx->n.ob[0] = x;
        vtx->n.ob[1] = y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = 0;
        vtx->n.tc[1] = 0;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = x;
        vtx->n.ob[1] = bottom + y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = 0;
        vtx->n.tc[1] = (-bottom - 1) << 5;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = width + x;
        vtx->n.ob[1] = bottom + y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = (width - 1) << 5;
        vtx->n.tc[1] = (-bottom - 1) << 5;
        vtx->n.a = 0xFF;
        vtx++;
        vtx->n.ob[0] = width + x;
        vtx->n.ob[1] = y;
        vtx->n.ob[2] = 0;
        vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
        vtx->n.tc[0] = (width - 1) << 5;
        vtx->n.tc[1] = 0;
        vtx->n.a = 0xFF;
        vtx++;
        gDPSetTextureFilter(gfx++, hotRopeJump_EffectFilters[(u8)Hu3DFilterMode]);
        gSPEndDisplayList(gfx++);
        if (effect->flags & ROPE_EFFECT_STOP) {
            continue;
        }
        if (sprite->anims != NULL) {
            cel = *sprite->anims;
            delay = (s16)cel->frames[effect->pattern].time;
            count = cel->frameNum;
        } else {
            delay = 8;
            count = sprite->imageNum;
        }
        for (i = 0; i < 2; i++) {
            effect->time += effect->speed;
            if (delay < effect->time) {
                effect->pattern++;
                effect->time -= delay;
                if (effect->pattern + 1 >= count) {
                    if (effect->flags & ROPE_EFFECT_HIDE_END) {
                        hotRopeJump_EffectAttrSet(no, ROPE_EFFECT_HIDE);
                        break;
                    }
                    if (effect->flags & ROPE_EFFECT_ONCE) {
                        hotRopeJump_EffectReset(no);
                        break;
                    }
                    if ((effect->flags & ROPE_EFFECT_KEEP) || delay != -1) {
                        effect->pattern--;
                        break;
                    }
                    effect->pattern = 0;
                }
            }
        }
    }
}

// Draws all effects.
void hotRopeJump_EffectDraw(void) {
    Mtx view;
    f32 mtx[4][4];
    f32 inverse[4][4];
    f32 scale[4][4];
    Gfx *gfx;
    Mtx *effectMtx;
    s32 i;

    hotRopeJump_EffectGfxBuild();
    *HmfModelData[hotRopeJump_EffectModel].hmf->dispList = hotRopeJump_EffectModelDl[hotRopeJump_BufferNo];
    gfx = hotRopeJump_EffectModelDl[hotRopeJump_BufferNo];
    effectMtx = hotRopeJump_EffectMtx[hotRopeJump_BufferNo];
    view = gCameraList->mtxs[Hu3DCamBufNo].lookAtMtx;
    gSPClearGeometryMode(gfx++, G_CULL_BACK | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER);
    for (i = 0; i < hotRopeJump_EffectMax; i++) {
        RopeEffect *effect = &D_80103298[i];

        if (effect->dl != ROPE_EFFECT_FREE && !(effect->flags & ROPE_EFFECT_HIDE)) {
            guMtxL2F(mtx, &view);
            MtxTranslate(mtx, effect->pos.x, effect->pos.y, effect->pos.z);
            MtxScale(mtx, effect->scale.x, effect->scale.y, effect->scale.z);
            if (effect->type == 0) {
                scale[0][0] = effect->scale.x;
                scale[1][1] = effect->scale.y;
                scale[2][2] = effect->scale.z;
                scale[3][3] = 1.0f;
                scale[0][1] = scale[0][2] = scale[0][3] = scale[1][0] = scale[1][2] = scale[1][3] = scale[2][0] = scale[2][1] = scale[2][3] = scale[3][0] = scale[3][1] = scale[3][2] = 0.0f;
                MtxReset(mtx, inverse);
                MtxMult(scale, inverse, mtx);
            } else {
                gSPSegment(gfx++, 1, osVirtualToPhysical(effect->hmf->vtxBuf[Hu3DBufNo]));
            }
            HuMtxF2L(mtx, effectMtx);
            gSPMatrix(gfx++, osVirtualToPhysical(effectMtx++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(gfx++, effect->dl);
        }
    }
    gSPMatrix(gfx++, osVirtualToPhysical(&view), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPEndDisplayList(gfx++);
}

// Frees the memory of the effects.
void hotRopeJump_EffectKill(void) {
    s32 i;

    HuMemDirectFree(D_80103298);
    for (i = 0; i < ROPE_BUFFER_MAX; i++) {
        HuMemDirectFree(hotRopeJump_EffectDl[i]);
        HuMemDirectFree(hotRopeJump_EffectVtx[i]);
        HuMemDirectFree(hotRopeJump_EffectModelDl[i]);
    }
}

// Sets the camera.
void hotRopeJump_CameraSet(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ) {
    hotRopeJump_CameraTimer = hotRopeJump_CameraTime = 0;
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    hotRopeJump_CameraZoom = zoom;
    hotRopeJump_CameraRot.x = rotX;
    hotRopeJump_CameraRot.y = rotY;
    hotRopeJump_CameraRot.z = rotZ;
    hotRopeJump_CameraPos.x = x;
    hotRopeJump_CameraPos.y = y;
    hotRopeJump_CameraPos.z = z;
}

// Starts a camera move to a new view.
void hotRopeJump_CameraMoveTo(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, s16 time) {
    hotRopeJump_CameraZoomTarget = zoom;
    hotRopeJump_CameraPosTarget.x = x;
    hotRopeJump_CameraPosTarget.y = y;
    hotRopeJump_CameraPosTarget.z = z;
    hotRopeJump_CameraRotTarget.x = rotX;
    hotRopeJump_CameraRotTarget.y = rotY;
    hotRopeJump_CameraRotTarget.z = rotZ;
    if (hotRopeJump_CameraTimer != 0) {
        hotRopeJump_CameraMoveFromHere();
    }
    hotRopeJump_CameraTimer = hotRopeJump_CameraTime = time;
}

// Moves the camera, and the current camera move with it.
void hotRopeJump_CameraAdd(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ) {
    CZoom += zoom;
    hotRopeJump_CameraZoom += zoom;
    hotRopeJump_CameraZoomTarget += zoom;
    CRot.x += rotX;
    CRot.y += rotY;
    CRot.z += rotZ;
    hotRopeJump_CameraRot.x += rotX;
    hotRopeJump_CameraRot.y += rotY;
    hotRopeJump_CameraRot.z += rotZ;
    hotRopeJump_CameraRotTarget.x += rotX;
    hotRopeJump_CameraRotTarget.y += rotY;
    hotRopeJump_CameraRotTarget.z += rotZ;
    Center.x += x;
    Center.y += y;
    Center.z += z;
    hotRopeJump_CameraPos.x += x;
    hotRopeJump_CameraPos.y += y;
    hotRopeJump_CameraPos.z += z;
    hotRopeJump_CameraPosTarget.x += x;
    hotRopeJump_CameraPosTarget.y += y;
    hotRopeJump_CameraPosTarget.z += z;
}

// Ends a camera move: the next one starts where it was going.
void hotRopeJump_CameraMoveEnd(void) {
    hotRopeJump_CameraZoom = hotRopeJump_CameraZoomTarget;
    hotRopeJump_CameraRot.x = hotRopeJump_CameraRotTarget.x;
    hotRopeJump_CameraRot.y = hotRopeJump_CameraRotTarget.y;
    hotRopeJump_CameraRot.z = hotRopeJump_CameraRotTarget.z;
    hotRopeJump_CameraPos.x = hotRopeJump_CameraPosTarget.x;
    hotRopeJump_CameraPos.y = hotRopeJump_CameraPosTarget.y;
    hotRopeJump_CameraPos.z = hotRopeJump_CameraPosTarget.z;
}

// The next camera move starts at the current view.
void hotRopeJump_CameraMoveFromHere(void) {
    hotRopeJump_CameraZoom = CZoom;
    hotRopeJump_CameraRot.x = CRot.x;
    hotRopeJump_CameraRot.y = CRot.y;
    hotRopeJump_CameraRot.z = CRot.z;
    hotRopeJump_CameraPos.x = Center.x;
    hotRopeJump_CameraPos.y = Center.y;
    hotRopeJump_CameraPos.z = Center.z;
}

// Moves the camera each frame.
void hotRopeJump_CameraUpdate(omObjData *obj) {
    f32 t;

    if (hotRopeJump_CameraTimer != 0) {
        if (--hotRopeJump_CameraTimer == 0) {
            hotRopeJump_CameraMoveEnd();
        }
        t = (f32)(hotRopeJump_CameraTime - hotRopeJump_CameraTimer) / hotRopeJump_CameraTime;
        CZoom = (hotRopeJump_CameraZoomTarget - hotRopeJump_CameraZoom) * t + hotRopeJump_CameraZoom;
        CRot.x = hotRopeJump_CameraRot.x + (hotRopeJump_CameraRotTarget.x - hotRopeJump_CameraRot.x) * t;
        CRot.y = hotRopeJump_CameraRot.y + (hotRopeJump_CameraRotTarget.y - hotRopeJump_CameraRot.y) * t;
        CRot.z = hotRopeJump_CameraRot.z + (hotRopeJump_CameraRotTarget.z - hotRopeJump_CameraRot.z) * t;
        Center.x = hotRopeJump_CameraPos.x + (hotRopeJump_CameraPosTarget.x - hotRopeJump_CameraPos.x) * t;
        Center.y = hotRopeJump_CameraPos.y + (hotRopeJump_CameraPosTarget.y - hotRopeJump_CameraPos.y) * t;
        Center.z = hotRopeJump_CameraPos.z + (hotRopeJump_CameraPosTarget.z - hotRopeJump_CameraPos.z) * t;
    }
}

// Position on the screen of a point in the world.
void hotRopeJump_ScreenPosGet(s32 index, Vec *in, f32 *out) {
    HuCamera *camera = &gCameraList[index];
    Mtx *lookAt = &camera->mtxs[Hu3DCamBufNo].lookAtMtx;
    RopeMtx mtx;
    f32 viewX;
    f32 viewY;
    f32 viewZ;
    f32 depth;
    Mtx *m = &mtx.m;

    guTranslate(m, in->x, in->y, in->z);
    guMtxCatL(m, lookAt, m);
    viewX = (s32)((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    viewY = (s32)((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    viewZ = (s32)((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    viewZ = viewZ * sinf(gCameraList[index].fov * (3.14 / 180.0) / 2.0) / cosf(gCameraList[index].fov * (3.14 / 180.0) / 2.0);
    depth = fabs(viewZ);
    if (depth != 0.0) {
        out[0] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * viewX / depth / 1.3333333730697632) + camera->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        out[1] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -viewY / depth) + camera->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
        out[2] = depth;
    }
}

// Calculates how far the camera has to go back to see a point. out->z is the distance.
void hotRopeJump_ZoomNeedGet(s32 no, Vec3f *pos, Vec3f *out, f32 rateX, f32 rateY) {
    Mtx view;
    Mtx m;
    f32 dist[2];
    Vec eye;
    Vec center;
    Vec up;
    HuCamera *cam;
    Mtx *mtx;
    f32 rotX;
    f32 rotY;
    f32 x;
    f32 y;
    f32 z;
    f32 depth;
    f32 height;

    cam = &gCameraList[no];
    mtx = &m;
    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = Center.y + -sindf(rotX) * CZoom;
    eye.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    center.x = Center.x;
    center.y = Center.y;
    center.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    guLookAt(&view, eye.x, eye.y, eye.z, center.x, center.y, center.z, up.x, up.y, up.z);
    guTranslate(mtx, pos->x, pos->y, pos->z);
    guMtxCatL(mtx, &view, mtx);
    x = (((((u16 *) &m)[12] << 16) | ((u16 *) &m)[28]) >> 16);
    y = (((((u16 *) &m)[13] << 16) | ((u16 *) &m)[29]) >> 16);
    z = (((((u16 *) &m)[14] << 16) | ((u16 *) &m)[30]) >> 16);
    height = z * sindf(gCameraList[no].fov / 2.0) / cosdf(gCameraList[no].fov / 2.0);
    depth = fabsf(height);
    if (depth != 0.0) {
        ((f32 *) out)[0] = (s16) (cam->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * x / depth / (4.0f / 3.0f)) + cam->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        ((f32 *) out)[1] = (s16) (cam->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -y / depth) + cam->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
        ((f32 *) out)[2] = depth;
    }
    if (depth != 0.0f) {
        dist[0] = x * z / depth * (1.0f / rateX);
        dist[1] = y * z / depth * (1.0f / rateY);
        z = fabsf(z);
        dist[0] = fabsf(dist[0]);
        dist[1] = fabsf(dist[1]);
        if (dist[0] == 0.0f && dist[1] == 0.0f) {
            ((f32 *) out)[2] = 0.0f;
            return;
        }
        if (dist[0] > dist[1]) {
            ((f32 *) out)[2] = dist[0] - z;
        } else {
            ((f32 *) out)[2] = dist[1] - z;
        }
    }
}

// Sets up the lights on the floor and adds the stage, the torches and the rope.
void hotRopeJump_StageCreate(void) {
    RopeLight *light = hotRopeJump_Lights;
    s32 i;

    for (i = 0; i < ROPE_LIGHT_MAX; i++, light++) {
        light->active = 0;
        light->x = light->y = light->z = 0;
        light->radius = light->scale = light->radiusSquare = 0;
    }
    hotRopeJump_IsRopeTurning = 0;
    hotRopeJump_RopeSpeed = 1.0f;
    omAddObj(10, 1, 0, -1, hotRopeJump_StageInit);
    omAddObj(8, 2, 0, -1, hotRopeJump_TorchInit);
    omAddObj(9, 13, 0, -1, hotRopeJump_RopeInit);
}

// Frees the memory of the rope, the torches and the stage.
void hotRopeJump_StageKill(void) {
    HuMemFree(hotRopeJump_Segments);
    HuMemFree(hotRopeJump_Torches);
}

// Sets the lights of the scene. One light shines from the side of the rope.
void hotRopeJump_SceneLightSet(f32 angle) {
    f32 mtx[3][4];
    Vec pos;
    Vec lightDir;
    HuCamera *cam;

    cam = gCameraList;
    HmfLightColorSet(0, 0x60, 0x50, 0x40);
    HmfLightColorSet(2, 0xFF, 0xA0, 0x40);
    HuGuLookAtF((f32 (*)[4]) mtx, cam->pos.x, cam->pos.y, cam->pos.z, cam->at.x, cam->at.y, cam->at.z, cam->up.x, cam->up.y, cam->up.z);
    pos.x = pos.y = pos.z = 0.0f;
    hotRopeJump_MtxVecApply(mtx, cosdf(angle) * 100.0, sindf(angle) * 100.0, 0.0f, &lightDir);
    HmfLightDirSet(1, 0.0f, 0.0f, -100.0f);
    HmfLightDirSet(2, lightDir.x, lightDir.y, lightDir.z);
}

// Loads the floor.
void hotRopeJump_StageInit(omObjData *obj) {
    obj->func_ptr = hotRopeJump_StageMain;
    hotRopeJump_FloorAnim = InitSprite(0x420005);
    obj->model[0] = hotRopeJump_FloorModelCreate();
}

// Lets the light follow the rope.
void hotRopeJump_StageMain(omObjData *obj) {
    hotRopeJump_SceneLightSet(((f32 *) hotRopeJump_Segments)[0x198]);
}

// Adds a light on the floor.
s16 hotRopeJump_LightCreate(f32 x, f32 y, f32 z, f32 radius) {
    RopeLight *light = hotRopeJump_Lights;
    s32 i;

    for (i = 0; i < ROPE_LIGHT_MAX; i++, light++) {
        if (light->active == 0) {
            break;
        }
    }
    if (i < ROPE_LIGHT_MAX) {
        light->active = 1;
        hotRopeJump_LightPosSet(i, x, y, z);
        hotRopeJump_LightRadiusSet(i, radius, radius);
        hotRopeJump_LightNum++;
    } else {
        i = -1;
    }
    return i;
}

// Sets the place of a light.
void hotRopeJump_LightPosSet(s16 no, f32 x, f32 y, f32 z) {
    hotRopeJump_Lights[no].x = x;
    hotRopeJump_Lights[no].y = y;
    hotRopeJump_Lights[no].z = z;
}

// Sets the size of a light.
void hotRopeJump_LightRadiusSet(s16 no, f32 radiusX, f32 radiusZ) {
    hotRopeJump_Lights[no].radius = radiusX;
    hotRopeJump_Lights[no].scale = radiusX / radiusZ;
    hotRopeJump_Lights[no].radiusSquare = radiusX * radiusX;
}

// Switches a light off.
void hotRopeJump_LightOff(s16 no) {
    hotRopeJump_Lights[no].active = 0;
}

// Draws the floor with its light.
void hotRopeJump_FloorDraw(Gfx **gfx, s32 unused1, s32 unused2) {
    RopeLight *lights[ROPE_LIGHT_MAX + 1];
    RopeLight *light;
    RopeLight **lightPtr;
    HmfData *hmf;
    Vtx *vtx;
    f32 inner;
    f32 ratio;
    f32 total;
    s32 count;
    s32 range;
    s32 dx;
    s32 dz;
    s32 dist;
    s16 vtxCount;
    s32 i;

    count = 0;
    for (i = 0; i < ROPE_LIGHT_MAX; i++) {
        light = &hotRopeJump_Lights[i];
        if (light->active != 0 && light->radius > 10.0) {
            lights[count++] = light;
        }
    }
    lights[count] = NULL;
    hmf = HmfModelData[hotRopeJump_FloorModel].hmf;
    vtx = hmf->vtxBuf[Hu3DBufNo];
    vtxCount = ROPE_FLOOR_VTX_MAX;
    for (i = 0; i < vtxCount; i++, vtx++) {
        total = 0.0f;
            lightPtr = lights;
            while ((light = *lightPtr++) != NULL) {
                range = abs(light->y + 50) * 0.75 + light->radius;
                dx = abs(vtx->v.ob[0] - light->x);
                if (dx < range) {
                    dz = abs((s32)((vtx->v.ob[2] - light->z) * light->scale));
                    if (dz < range) {
                        dist = dx * dx + dz * dz;
                        if (dist < range * range) {
                            inner = light->radius - range * 2;
                            ratio = 1.0f;
                            if (inner <= 0.0f || inner * inner < dist) {
                                ratio -= (sqrtf(dist) - inner) / (range - inner);
                            }
                            total += ratio;
                        }
                    }
                }
            }
        if (total > 1.0) {
            total = 1.0f;
        }
        vtx->v.cn[0] = vtx->v.cn[1] = vtx->v.cn[2] = total * 255.0f;
    }
    gSPDisplayList((*gfx)++, osVirtualToPhysical(hotRopeJump_FloorSetupDl));
    Hu3DCamDisplayListSet(0, gfx);
    gSPSegment((*gfx)++, 1, osVirtualToPhysical(hmf->vtxBuf[Hu3DBufNo]));
    gSPDisplayList((*gfx)++, osVirtualToPhysical(hotRopeJump_FloorDl));
    gDPPipeSync((*gfx)++);
}

// Builds the model of the floor: 2 halves with 12 x 32 points.
s32 hotRopeJump_FloorModelCreate(void) {
    HuSprRes *res;
    HmfData *obj;
    HmfVtx *vtx;
    HmfVtx *src;
    Gfx *top;
    Gfx *gfx;
    s32 size;
    s32 no;
    s32 i;
    s32 j;
    s32 k;
    s32 x0;
    s32 u0;
    s16 x;
    s32 y;
    s16 z;
    s32 u;
    s16 v;
    s32 cur;
    s32 prev;
    s32 len;
    s16 n;

    size = 60;
    res = SprAnimGet(hotRopeJump_FloorAnim);
    top = gfx = HuMemAlloc(0x10000);
    no = hotRopeJump_FloorModel = Hu3DHookFuncCreate(0xC0, (s32) hotRopeJump_FloorDraw, 0);
    obj = HmfModelData[no].hmf;
    vtx = obj->vtxBuf[0] = obj->vtx = HuMemAllocTag(0x3640, obj->memTag);
    y = 0;
    x0 = -12 * size;
    u0 = 0;
    for (k = 0; k < 2; k++) {
        z = size * -16.0;
        v = 0;
        for (i = 0; i < 32; i++) {
            x = x0;
            u = u0;
            for (j = 0; j < 12; j++) {
                vtx->x = x;
                vtx->y = y;
                vtx->z = z;
                ((s16 *) vtx)[3] = 0;
                vtx->s = u;
                vtx->t = v;
                vtx->col.r = vtx->col.g = vtx->col.b = 255;
                vtx->a = 255;
                x += size;
                u += 0x200;
                vtx++;
            }
            z += size;
            v += 0x200;
        }
        x0 += size * 11;
        u0 += 0x1600;
    }
    for (i = 1; i < Hu3DBufNum; i++) {
        vtx = obj->vtxBuf[i] = HuMemAllocTag(0x3640, obj->memTag);
        src = obj->vtxBuf[0];
        for (j = 0; j < 0x300; j++) {
            *vtx++ = *src++;
        }
    }
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING | G_TEXTURE_GEN);
    gSPSetGeometryMode(gfx++, G_SHADE | G_SHADING_SMOOTH | G_TEXTURE_GEN_LINEAR);
    gDPSetRenderMode(gfx++, 0xC084000, 0);
    gDPSetCombineMode(gfx++, G_CC_MODULATERGB, G_CC_MODULATERGB);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gfx++, 0, res->palette);
    gDPLoadTextureBlock_4b(gfx++, res->firstPixels, G_IM_FMT_CI, 32, 32, 0, 0, 0, 5, 5, 0, 0);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, 0, 1);
    n = 0;
    for (k = 0; k < 2; k++) {
        gSPVertex(gfx++, 0x01000000 | (n * 16), 12, 0);
        n += 12;
        for (i = 1; i < 32; i++) {
            prev = (i - 1) & 1;
            cur = i & 1;
            gSPVertex(gfx++, 0x01000000 | (n * 16), 12, cur * 16);
            n += 12;
            for (j = 1; j < 12; j++) {
                gSP2Triangles(gfx++, cur * 16 + j, prev * 16 + j - 1, cur * 16 + j - 1, 0, prev * 16 + j, prev * 16 + j - 1, cur * 16 + j, 0);
            }
        }
    }
    gSPEndDisplayList(gfx++);
    len = (s32) gfx - (s32) top;
    hotRopeJump_FloorDl = HuMemAllocTag(len, obj->memTag);
    HuMemCopy((s32) top, (s32) hotRopeJump_FloorDl, len);
    HuMemFree(top);
    return no;
}

// Loads the torches.
void hotRopeJump_TorchInit(omObjData *obj) {
    s16 torchPos[ROPE_TORCH_MAX][4] = { { 0, 150, -600, 0 }, { 0, 150, 600, 180 } };
    RopeSegment *torch;
    HmfModel *model;
    s32 i;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->func_ptr = hotRopeJump_TorchMain;
    hotRopeJump_TorchShadowAnim = InitSprite(0x420006);
    hotRopeJump_FlameAnim = InitSprite(0x420007);
    torch = HuMemAllocTag(sizeof(RopeSegment) * ROPE_SEGMENT_MAX, OM_OBJ_TAG);
    obj->data = torch;
    hotRopeJump_Torches = torch;
    memset(torch, 0, sizeof(RopeSegment) * ROPE_SEGMENT_MAX);
    for (i = 0; i < ROPE_TORCH_MAX; i++, torch++) {
        obj->model[i] = torch->model = hotRopeJump_FlameModelCreate(hotRopeJump_TorchVtx, SprAnimGet(hotRopeJump_TorchShadowAnim), SprAnimGet(hotRopeJump_FlameAnim));
        model = &HmfModelData[torch->model];
        torch->pos.x = torch->trail.x = torchPos[i][0];
        torch->pos.y = torch->trail.y = torchPos[i][1];
        torch->pos.z = torch->trail.z = torchPos[i][2];
        model->rotY = torchPos[i][3];
        model->scaleX = model->scaleY = model->scaleZ = 0.0f;
        torch->frame = (rand16() / 1024) & 0x3C;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
        if (i == 0) {
            omSetTra(obj, torch->pos.x, torch->pos.y, torch->pos.z);
            omSetRot(obj, model->rotX, model->rotY, model->rotZ);
            omSetSca(obj, model->scaleX, model->scaleY, model->scaleZ);
        }
        torch->light = hotRopeJump_LightCreate(torch->pos.x, torch->pos.y - 50.0, torch->pos.z, 10.0f);
    }
    hotRopeJump_EndCenter.x = Center.x;
    hotRopeJump_EndCenter.y = Center.y;
    hotRopeJump_EndCenter.z = Center.z;
    hotRopeJump_EndRot.x = CRot.x;
    hotRopeJump_EndRot.y = CRot.y;
    hotRopeJump_EndRot.z = CRot.z;
    hotRopeJump_EndZoom = CZoom;
    hotRopeJump_StartCenter.x = Center.x = 0.0f;
    hotRopeJump_StartCenter.y = Center.y = 100.0f;
    hotRopeJump_StartCenter.z = Center.z = 0.0f;
    hotRopeJump_StartRot.x = CRot.x = -30.0f;
    hotRopeJump_StartRot.y = CRot.y = 0.0f;
    hotRopeJump_StartRot.z = CRot.z = 0.0f;
    hotRopeJump_StartZoom = CZoom = 1000.0f;
}

// Runs the torches and the camera at the start.
void hotRopeJump_TorchMain(omObjData *obj) {
    HuCamera *camera = gCameraList;
    HuSprRes *sprite;
    RopeSegment *torch;
    HmfModel *model;
    f32 t;
    f32 radius;
    s32 i;

    HuGuLookAtF(hotRopeJump_BillMtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    sprite = SprAnimGet(hotRopeJump_FlameAnim);
    if (!IS_PAUSED() && hotRopeJump_TorchTimes[hotRopeJump_TorchStep] != 0) {
        switch (hotRopeJump_TorchStep) {
            case TORCH_OFF:
                t = (f32)(hotRopeJump_TorchTimer - 40) * 0.025;
                if (t > 0.0) {
                    Center.x = (hotRopeJump_EndCenter.x - hotRopeJump_StartCenter.x) * t + hotRopeJump_StartCenter.x;
                    Center.y = (hotRopeJump_EndCenter.y - hotRopeJump_StartCenter.y) * t + hotRopeJump_StartCenter.y;
                    Center.z = (hotRopeJump_EndCenter.z - hotRopeJump_StartCenter.z) * t + hotRopeJump_StartCenter.z;
                    CRot.x = (hotRopeJump_EndRot.x - hotRopeJump_StartRot.x) * t + hotRopeJump_StartRot.x;
                    CRot.y = (hotRopeJump_EndRot.y - hotRopeJump_StartRot.y) * t + hotRopeJump_StartRot.y;
                    CRot.z = (hotRopeJump_EndRot.z - hotRopeJump_StartRot.z) * t + hotRopeJump_StartRot.z;
                    CZoom = (hotRopeJump_EndZoom - hotRopeJump_StartZoom) * t + hotRopeJump_StartZoom;
                }
                break;
            case TORCH_BURN:
                if (hotRopeJump_IsRopeTurning != 0) {
                    hotRopeJump_TorchStep++;
                    hotRopeJump_TorchTimer = 0;
                }
                break;
            case TORCH_GAME:
                if (hotRopeJump_IsRopeTurning == 0) {
                    hotRopeJump_TorchStep++;
                    hotRopeJump_TorchTimer = 0;
                    hotRopeJump_EndLight = hotRopeJump_LightCreate(0.0f, 100.0f, 0.0f, 10.0f);
                }
                break;
            case TORCH_ROOM_LIGHT:
                t = (f32)hotRopeJump_TorchTimer * (1.0 / 30.0);
                hotRopeJump_LightRadiusSet(hotRopeJump_EndLight, t * 400.0, t * 500.0);
                HmfLightMaxSet(3);
                HmfLightColorSet(3, t * 255.0f, t * 160.0f, t * 64.0f);
                HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
                break;
        }
        if (++hotRopeJump_TorchTimer >= hotRopeJump_TorchTimes[hotRopeJump_TorchStep]) {
            hotRopeJump_TorchTimer = 0;
            hotRopeJump_TorchStep++;
            if (hotRopeJump_TorchStep == TORCH_LIGHT_UP) {
                PlaySound(0x337);
            }
        }
    }
    torch = obj->data;
    for (i = 0; i < ROPE_TORCH_MAX; i++, torch++) {
        model = &HmfModelData[torch->model];
        if (!IS_PAUSED()) {
            if (hotRopeJump_TorchStep == TORCH_LIGHT_UP) {
                if (model->scaleX < 1.0) {
                    model->scaleZ = model->scaleX = model->scaleX + 0.1;
                    model->scaleY = model->scaleX * 1.4;
                } else if (model->scaleY > 1.0) {
                    model->scaleY -= 0.1;
                }
            }
            if (hotRopeJump_TorchStep > TORCH_OFF) {
                radius = (sindf((torch->frame & 0xF) * 11.25) * 0.4 * 100.0 + 180.0) * model->scaleX;
                hotRopeJump_LightRadiusSet(torch->light, radius, radius);
                torch->frame = (torch->frame + 2) & 0x3F;
                if (++torch->time >= 0x7800) {
                    torch->time -= 0x800;
                }
            }
        }
        if (i == 0) {
            omSetSca(obj, model->scaleX, model->scaleY, model->scaleZ);
        }
        hotRopeJump_FlameDraw(torch, hotRopeJump_TorchVtx, sprite);
    }
}

// Loads the 13 flames of the rope.
void hotRopeJump_RopeInit(omObjData *obj) {
    RopeSegment *segment;
    HmfModel *model;
    f32 t;
    f32 unused[6];
    s32 i;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->func_ptr = hotRopeJump_RopeMain;
    hotRopeJump_Segments = HuMemAllocTag(sizeof(RopeSegment) * ROPE_SEGMENT_MAX, OM_OBJ_TAG);
    memset(hotRopeJump_Segments, 0, sizeof(RopeSegment) * ROPE_SEGMENT_MAX);
    hotRopeJump_RopeShadowAnim = InitSprite(0x420006);
    hotRopeJump_RopeFlameAnim = InitSprite(0x420007);
    segment = hotRopeJump_Segments;
    for (i = 0; i < ROPE_SEGMENT_MAX; i++, segment++) {
        obj->model[i] = segment->model = hotRopeJump_FlameModelCreate(hotRopeJump_RopeVtx, SprAnimGet(hotRopeJump_RopeShadowAnim), SprAnimGet(hotRopeJump_RopeFlameAnim));
        model = &HmfModelData[segment->model];
        model->hmf->objs->attr |= 0x71010000;
        model->hmf->objs->attr &= ~0x2000;
        segment->pos.x = segment->trail.x = rand16() * 800.0 / 65536.0 - 400.0;
        segment->pos.y = segment->trail.z = 50.0f;
        segment->pos.z = segment->trail.z = rand16() * 800.0 / 65536.0 - 400.0;
        segment->radius = 150.0f;
        segment->frame = (rand16() / 2048) & 0x3C;
        t = (i - 6) / 6.0f;
        segment->swing = t * t * 30.0 - 15.0;
        segment->state = FLAME_HOP;
        segment->wait = i * 4 + 15;
        model->scaleX = model->scaleY = model->scaleZ = 0.0f;
        t = rand16() * 160 / 65536 - 80;
        model->rotY = t + 270.0f;
        if (i == 0) {
            segment->pos.x = segment->pos.z = 0.0f;
            model->rotY = 0.0f;
        } else {
            segment->wait += 16;
        }
        Hu3DModelPosSet(segment->model, segment->pos.x, segment->pos.y, segment->pos.z);
        if (i == 0) {
            model = &HmfModelData[segment->model];
            omSetTra(obj, segment->pos.x, segment->pos.y, segment->pos.z);
            omSetRot(obj, model->rotX, model->rotY, model->rotZ);
            omSetSca(obj, model->scaleX, model->scaleY, model->scaleZ);
        }
        segment->light = hotRopeJump_LightCreate(segment->pos.x, segment->pos.y, segment->pos.z, 10.0f);
        rand16();
    }
}

// Moves the flames: they light up, jump to their places, line up and turn as a rope. At the end they go out.
void hotRopeJump_RopeMain(omObjData *obj) {
    HuCamera *camera = gCameraList;
    f32 mtx[4][4];
    HuSprRes *sprite;
    RopeSegment *segment;
    HmfModel *model;
    f32 radius;
    f32 ratio;
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    s32 no;

    if (!IS_PAUSED()) {
        hotRopeJump_RopeTimer++;
        if (hotRopeJump_RopeTimes[hotRopeJump_RopeStep] != 0 && hotRopeJump_RopeTimer >= hotRopeJump_RopeTimes[hotRopeJump_RopeStep]) {
            hotRopeJump_RopeTimer = 0;
            hotRopeJump_RopeStep++;
        }
    }
    HuGuLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    sprite = SprAnimGet(hotRopeJump_FlameAnim);
    if (!IS_PAUSED()) {
        for (i = 0, segment = hotRopeJump_Segments; i < ROPE_SEGMENT_MAX; segment++, i++) {
            model = &HmfModelData[segment->model];
            ratio = (i - 6) / 6.0f;
            ratio = (1.0 - ratio * ratio) * 200.0 + 100.0;
            x = cosdf(segment->swing) * ratio;
            y = sindf(segment->swing) * ratio + 150.0;
            if (y < 50.0) {
                y = 50.0f;
            }
            z = (i - 6) * 80.0;
            switch (segment->state) {
                case 0:
                    if (segment->wait != 0) {
                        if (--segment->wait == 0) {
                            if (i == 0) {
                                PlaySound(0x336);
                            } else if (i <= 10) {
                                PlaySound(0x336);
                            }
                        }
                    } else if (model->scaleX < 1.0) {
                        model->scaleZ = model->scaleX = model->scaleX + 0.1;
                        model->scaleY = model->scaleX * 1.4;
                        radius = segment->radius;
                        radius *= model->scaleX;
                        hotRopeJump_LightRadiusSet(segment->light, radius, radius);
                    } else if (model->scaleY > 1.0) {
                        model->scaleY -= 0.1;
                    } else if (hotRopeJump_RopeStep != 0) {
                        segment->state = 1;
                        segment->time = 0;
                        if (i >= 6) {
                            no = 12 - i;
                        } else {
                            no = i;
                        }
                        segment->wait = no * 4 + 2;
                        segment->move.x = (x - segment->pos.x) * 0.05;
                        segment->move.z = (z - segment->pos.z) * 0.05;
                        segment->move.y = 50.0f;
                    }
                    break;
                case 1:
                    if (segment->wait != 0) {
                        if (--segment->wait == 0) {
                            segment->time = 0;
                            if (i == 0) {
                                HuAudFXPlayPlayerChecked(0x339, 3);
                            }
                        }
                    } else {
                        segment->pos.x += segment->move.x;
                        segment->pos.y += segment->move.y;
                        segment->pos.z += segment->move.z;
                        segment->move.y -= 5.0;
                        if (segment->time > 20) {
                            segment->state = 2;
                            segment->time = 0;
                        }
                    }
                    break;
                case 2:
                    ratio = segment->time < 31 ? (f32)segment->time / 30.0 : 1.0f;
                    segment->pos.x += (x - segment->pos.x) * ratio * 0.2;
                    segment->pos.y += (y - segment->pos.y) * ratio * 0.2;
                    segment->pos.z += (z - segment->pos.z) * ratio * 0.2;
                    angle = 270.0 - model->rotY;
                    if (angle <= -180.0) {
                        angle += 360.0;
                    } else if (angle > 180.0) {
                        angle -= 360.0;
                    }
                    model->rotY += angle * ratio * 0.2;
                    if (model->rotY >= 360.0) {
                        model->rotY -= 360.0;
                    } else if (model->rotY < 0.0) {
                        model->rotY += 360.0;
                    }
                    if (segment->light >= 0 && !(i & 1)) {
                        if (segment->time == 30) {
                            hotRopeJump_LightOff(segment->light);
                            segment->light = -1;
                        } else {
                            ratio = (f32)(30 - segment->time) * (1.0 / 30.0);
                            hotRopeJump_LightRadiusSet(segment->light, ratio * segment->radius, ratio * segment->radius);
                        }
                    }
                    if (hotRopeJump_IsRopeTurning != 0) {
                        segment->state = 3;
                    }
                    break;
                case 3:
                    segment->swing += hotRopeJump_RopeSpeed * 10.0;
                    if (segment->swing >= 360.0) {
                        segment->swing -= 360.0;
                    }
                    if (segment->swing < 0.0) {
                        segment->swing += 360.0;
                    }
                    segment->move.x = x - segment->pos.x;
                    segment->move.y = y - segment->pos.y;
                    segment->move.z = z - segment->pos.z;
                    segment->pos.x = x;
                    segment->pos.y = y;
                    segment->pos.z = z;
                    if (hotRopeJump_IsRopeTurning == 0) {
                        segment->state = 4;
                        segment->wait = 4;
                    }
                    break;
                case 4:
                    if (i == 0 && segment->wait != 0) {
                        if (--segment->wait == 0) {
                            PlaySound(0x33A);
                        }
                    }
                    if (model->scaleX > 0.0) {
                        segment->pos.x += segment->move.x;
                        segment->pos.y += segment->move.y;
                        segment->pos.z += segment->move.z;
                        model->scaleZ = model->scaleY = model->scaleX = model->scaleX - 0.1;
                        if (model->scaleX > 0.05) {
                            if (segment->light >= 0) {
                                hotRopeJump_LightRadiusSet(segment->light, segment->radius * model->scaleX, segment->radius * model->scaleX);
                            }
                        } else {
                            if (segment->light >= 0) {
                                hotRopeJump_LightOff(segment->light);
                                segment->light = -1;
                            }
                            Hu3DModelAttrChange(segment->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        }
                    }
                    break;
            }
        }
    }
    segment = hotRopeJump_Segments;
    for (i = 0; i < ROPE_SEGMENT_MAX; i++, segment++) {
        if (!IS_PAUSED()) {
            segment->trail.x -= (segment->trail.x - segment->pos.x) * 0.5;
            segment->trail.y -= (segment->trail.y - segment->pos.y) * 0.5;
            segment->trail.z -= (segment->trail.z - segment->pos.z) * 0.5;
            segment->frame = (segment->frame + 4) & 0x3F;
            if (++segment->time >= 0x7800) {
                segment->time -= 0x800;
            }
        }
        hotRopeJump_FlameDraw(segment, hotRopeJump_RopeVtx, sprite);
        Hu3DModelPosSet(segment->model, segment->pos.x, segment->pos.y, segment->pos.z);
        if (i == 0) {
            model = &HmfModelData[segment->model];
            omSetTra(obj, segment->pos.x, segment->pos.y, segment->pos.z);
            omSetRot(obj, model->rotX, model->rotY, model->rotZ);
            omSetSca(obj, model->scaleX, model->scaleY, model->scaleZ);
        }
        if (segment->light >= 0) {
            hotRopeJump_LightPosSet(segment->light, segment->pos.x, segment->pos.y, segment->pos.z);
        }
    }
    segment = hotRopeJump_Segments;
    for (i = 0; i < ROPE_SEGMENT_MAX - 1; i++, segment++) {
        segment->dir.x = segment[1].pos.x - segment->pos.x;
        segment->dir.y = segment[1].pos.y - segment->pos.y;
        segment->dir.z = segment[1].pos.z - segment->pos.z;
    }
}

// Builds the model of a flame.
s32 hotRopeJump_FlameModelCreate(Vtx_t *vtx, HuSprRes *shadow, HuSprRes *sprite) {
    Gfx *gfxStart;
    Gfx *gfx;
    HmfData *hmf;
    Vtx *dst;
    Vtx_t *src;
    s32 model;
    s32 size;
    s32 i;
    s32 j;

    gfxStart = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0xC0, gfxStart, 4);
    hmf = HmfModelData[model].hmf;
    hmf->objs->attr |= 0x71010000;
    hmf->objs->attr &= ~0x2000;
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x20, Hu3DMallocTag);
    for (i = 0; i < Hu3DBufNum; i++) {
        dst = hmf->vtxBuf[i] = HuMemAllocTag(sizeof(Vtx) * 10, hmf->memTag);
        src = vtx;
        for (j = 0; j < 10; j++, dst++) {
            dst->v = *src;
            src++;
        }
    }
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetBlendColor(gfx++, 1, 1, 1, 1);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal16(gfx++, 0, sprite->palette);
    gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_CI, 32, 64, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 6, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, 0x01000000, 5, 0);
    gSP2Triangles(gfx++, 0, 1, 4, 0, 1, 2, 4, 0);
    gSP2Triangles(gfx++, 0, 4, 3, 0, 4, 2, 3, 0);
    gSPEndDisplayList(gfx++);
    size = (u8 *)gfx - (u8 *)gfxStart;
    hmf->dispList[0] = hmf->dispList[4] = HuMemAllocTag(size, hmf->memTag);
    HuMemCopy(gfxStart, hmf->dispList[4], size);
    gfx = gfxStart;
    gDPPipeSync(gfx++);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_NOOP2);
    gDPLoadTLUT_pal16(gfx++, 0, shadow->palette);
    gDPLoadTextureBlock_4b(gfx++, shadow->firstPixels, G_IM_FMT_CI, 32, 32, 0, G_TX_MIRROR, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, 0x01000050, 4, 5);
    gSP2Triangles(gfx++, 5, 6, 7, 0, 5, 7, 8, 0);
    gSPEndDisplayList(gfx++);
    size = (u8 *)gfx - (u8 *)gfxStart;
    hmf->dispList[5] = HuMemAllocTag(size, hmf->memTag);
    HuMemCopy(gfxStart, hmf->dispList[5], size);
    HuMemFree(gfxStart);
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->dispList[i + 1] = HuMemAllocTag(sizeof(Gfx) * 32, hmf->memTag);
    }
    return model;
}

// Draws a flame: it always faces the camera, and its tip bends away from the movement.
void hotRopeJump_FlameDraw(RopeSegment *segment, Vtx_t *src, HuSprRes *sprite) {
    f32 mtx[4][4];
    Vec offset;
    HmfModel *model = &HmfModelData[segment->model];
    HmfData *hmf = model->hmf;
    Gfx *gfx;
    Vtx *vtx;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 radius;
    s32 i;

    x = segment->trail.x - segment->pos.x;
    y = segment->trail.y - segment->pos.y;
    z = segment->trail.z - segment->pos.z;
    offset.x = x * hotRopeJump_BillMtx[0][0] + y * hotRopeJump_BillMtx[1][0] + z * hotRopeJump_BillMtx[2][0];
    offset.y = x * hotRopeJump_BillMtx[0][1] + y * hotRopeJump_BillMtx[1][1] + z * hotRopeJump_BillMtx[2][1];
    offset.z = x * hotRopeJump_BillMtx[0][2] + y * hotRopeJump_BillMtx[1][2] + z * hotRopeJump_BillMtx[2][2];
    guTranslateF(mtx, segment->pos.x, segment->pos.y, segment->pos.z);
    MtxRotate(mtx, model->rotX, model->rotY, model->rotZ);
    MtxScale(mtx, model->scaleX, model->scaleY, model->scaleZ);
    guMtxCatF(mtx, hotRopeJump_BillMtx, mtx);
    HuMtxF2L(mtx, &segment->mtx[Hu3DBufNo]);
    gfx = *hmf->dispList = hmf->dispList[Hu3DBufNo + 1];
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 2, osVirtualToPhysical(sprite->images[segment->frame >> 2].pixels));
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[4]));
    gSPMatrix(gfx++, osVirtualToPhysical(&segment->mtx[Hu3DBufNo]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(gfx++, osVirtualToPhysical(hmf->dispList[5]));
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    vtx = hmf->vtxBuf[Hu3DBufNo];
    angle = (f32)((segment->frame & 0x3F) * 360) * 0.015625 + 90.0;
    radius = ABS(src->ob[0] * 0.4);
    for (i = 0; i < 2; i++, src++) {
        vtx->v.ob[0] = src->ob[0] + cosdf(angle) * radius + offset.x;
        vtx->v.ob[1] = src->ob[1] + sindf(angle) * radius + offset.y;
        angle += 180.0;
        if (angle >= 360.0) {
            angle -= 360.0;
        }
        vtx++;
    }
}

// The rope starts to turn.
void hotRopeJump_RopeStart(void) {
    hotRopeJump_IsRopeTurning = 1;
}

// The rope stops, and the flames go out.
void hotRopeJump_RopeStop(void) {
    hotRopeJump_IsRopeTurning = 0;
}

// Sets the speed of the rope.
void hotRopeJump_RopeSpeedSet(f32 speed) {
    hotRopeJump_RopeSpeed = speed;
}

// Applies a matrix to a point.
void hotRopeJump_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}
