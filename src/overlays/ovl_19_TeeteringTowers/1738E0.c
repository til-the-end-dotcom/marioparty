// Teetering Towers, a minigame for one player: jump from tower to tower to the goal while each tower begins to shake and falls.
// Reaching the goal gives 10 coins, falling costs 5.
#include "common.h"
#include "TeeteringTowers.h"

void teeteringTowers_PlatformHide(omObjData *obj);
void teeteringTowers_GoalMain(omObjData *obj);
void teeteringTowers_TowerMain(omObjData *obj);
void teeteringTowers_BackMain(s32 obj);

s32 teeteringTowers_StepTime = 0;
s32 teeteringTowers_GameStep = 0; // 0 and 1: start, 2: game, 3: goal, 4: fell, 5 to 7: end
s32 teeteringTowers_PlayerNo = 0;
s32 teeteringTowers_EndTime = 0xFFFF; // 0xFFFF: not yet set
s32 teeteringTowers_Result = 0; // 1: goal, 2: fell
s32 teeteringTowers_IsBackMoving = 0;
s32 teeteringTowers_PlatformNo = 0; // the platform that is created
s32 D_800FA94C_TeeteringTowers[2] = { 0 };
s32 teeteringTowers_ItemPlaceNo = 0;

PlatformData teeteringTowers_Platforms[] = {
    { 4, 0, teeteringTowers_BackMain, 0.0f, 250.0f, -6350.5f, { 0 } },
    { 2, 0, teeteringTowers_PlatformHide, 0.0f, 50.0f, 400.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, 0.0f, 50.0f, -977.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, -1150.0f, -150.0f, -1954.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, 0.0f, -150.0f, -1954.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, 1150.0f, -150.0f, -1954.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, -2300.0f, -350.0f, -2931.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, -1150.0f, -350.0f, -2931.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, 0.0f, -350.0f, -2931.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, 1150.0f, -350.0f, -2931.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, 2300.0f, -350.0f, -2931.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, -1725.0f, -550.0f, -3908.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, -575.0f, -550.0f, -3908.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, 575.0f, -550.0f, -3908.0f, { 0 } },
    { 1, 0, teeteringTowers_TowerMain, 1725.0f, -550.0f, -3908.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, -1150.0f, -750.0f, -4885.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, 0.0f, -750.0f, -4885.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, 1150.0f, -750.0f, -4885.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, -1725.0f, -950.0f, -5862.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, -575.0f, -950.0f, -5862.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, 575.0f, -950.0f, -5862.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, 1725.0f, -950.0f, -5862.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, -1150.0f, -1150.0f, -6839.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, 0.0f, -1150.0f, -6839.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, 1150.0f, -1150.0f, -6839.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, -575.0f, -1350.0f, -7816.0f, { 0 } },
    { 1, 1, teeteringTowers_TowerMain, 575.0f, -1350.0f, -7816.0f, { 0 } },
    { 3, 0, teeteringTowers_GoalMain, 0.0f, -1550.0f, -9193.0f, { 0 } },
    { 0, 0, NULL, 0.0f, 0.0f, 0.0f, { 0 } },
};

s32 teeteringTowers_ItemNum = 0;
s32 teeteringTowers_ItemTypes[] = { 1, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
s32 teeteringTowers_FallLight = 255; // brightness while the player falls
s32 teeteringTowers_PlayTime = 0;
s32 teeteringTowers_Coins = 0; // not used
s32 teeteringTowers_ComAngle = 180; // direction of the stick, -1: not moved
s32 teeteringTowers_ComBtn = 0;
s32 teeteringTowers_ComSide = -1; // 0: right, 1: left, -1: not yet chosen
s32 teeteringTowers_ItemNo = 0;

// Starts the minigame and adds its objects.
void teeteringTowers_OvlEntry(void) {
    teeteringTowers_StepTime = 0;
    teeteringTowers_GameStep = 0;
    teeteringTowers_PlayerNo = 0;
    teeteringTowers_WorkInit();
    teeteringTowers_CameraWorkInit();
    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "ＳＴＡＲＴ"
    GMesPreload("\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67", 1); // "ＦＩＮＩＳＨ"
    GMesPreload("\x82\x6C\x82\x68\x82\x72\x82\x72\x81\x49", 1); // "ＭＩＳＳ！"
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omAddObj(4, 0, 0, -1, teeteringTowers_ExitCheck);
    omAddObj(1, 0, 0, 1, teeteringTowers_GameMain);
    teeteringTowers_GameStep = 0;
    teeteringTowers_StepTime = 0;
    Hu3DBGColorSet(0, 0, 0xA);
    teeteringTowers_CameraInit();
    teeteringTowers_PlayerCreate();
    teeteringTowers_StageCreate();
    teeteringTowers_StartPathInit();
}

// Leaves the overlay when the game asks for it.
void teeteringTowers_ExitCheck(void) {
    if (omSysExitReq == 1) {
        HuAudSeqFadeOut(0x28);
        omOvlReturnEx(1);
    }
}

// Runs the parts of the game: start, game, goal or fall, end.
void teeteringTowers_GameMain(void) {
    s32 step;
    s32 prize;
    s32 coins;

    MgPlayStatUpdate();
    switch (teeteringTowers_GameStep) {
    case 0:
        teeteringTowers_GameStep = 1;
        SetFadeInTypeAndTime(0, 0x10);
        break;
    case 1:
        if (teeteringTowers_StartMain() != 0) {
            teeteringTowers_GameStep = 2;
        }
        break;
    case 2:
        MgPlayStatGameSet();
        switch (teeteringTowers_ResultGet()) {
        case 1:
            teeteringTowers_StepTime = 0;
            step = 3;
            teeteringTowers_GameStep = step;
            break;
        case 2:
            CharFXPlayPlayer(0x45F, teeteringTowers_PlayerNo);
            step = 4;
            teeteringTowers_GameStep = step;
            break;
        }
        teeteringTowers_CameraMain();
        break;
    case 3:
        teeteringTowers_WinCameraMain();
        if (teeteringTowers_StepTime == 1) {
            HuAudSeqFadeOut(0x28);
            MgPlayerMotionSet(teeteringTowers_PlayerObj, 0x11);
            ((s32 *) teeteringTowers_PlayerObj[0].data)[0x10] = 0;
            ((s32 *) teeteringTowers_PlayerObj[0].data)[0xF] = 0;
            GwPlayer[teeteringTowers_PlayerNo].coins_mg += 0xA;
        } else if (teeteringTowers_StepTime == 0x1E) {
            GMesCreate(2);
            if (_CheckFlag(FLAG_ISLAND) != 0) {
                teeteringTowers_GameStep = 6;
                teeteringTowers_StepTime = 0;
            }
        } else if ((GMesStatAllGet() == 2) && (teeteringTowers_EndTime == 0xFFFF) && (teeteringTowers_StepTime >= 0x1F)) {
            PlayMusic(0x33);
            MgPlayerMotionSet(teeteringTowers_PlayerObj, 0xD);
            teeteringTowers_EndTime = teeteringTowers_StepTime;
        } else if (teeteringTowers_StepTime == (teeteringTowers_EndTime + 0x24)) {
            PlaySound(GwPlayer[teeteringTowers_PlayerNo].character + 0x451);
        } else if ((teeteringTowers_EndTime + 0x39) < teeteringTowers_StepTime) {
            teeteringTowers_StepTime = 0x1E;
            teeteringTowers_GameStep = 5;
        }
        break;
    case 4:
        if (teeteringTowers_EndTime == 0xFFFF) {
            if (teeteringTowers_FallCameraMain() != 0) {
                Hu3DModelAttrChange(teeteringTowers_PlayerObj[0].model[0], 4, 4);
                if (_CheckFlag(FLAG_ISLAND) != 0) {
                    GMesCreate(2);
                    teeteringTowers_GameStep = 6;
                    teeteringTowers_StepTime = 0;
                    break;
                }
                GMesCreate(0xE);
                teeteringTowers_EndTime = 0xFFFE;
            }
        }
        if ((teeteringTowers_EndTime == 0xFFFE) && (GMesStatAllGet() == 2)) {
            PlayMusic(0x34);
            teeteringTowers_GameStep = 5;
            teeteringTowers_StepTime = 0;
            GwPlayer[teeteringTowers_PlayerNo].coins_mg -= 5;
            prize = GwPlayer[teeteringTowers_PlayerNo].coins_mg;
            coins = GwPlayer[teeteringTowers_PlayerNo].coins;
            if (prize + coins < 0) {
                GwPlayer[teeteringTowers_PlayerNo].coins_mg = -coins;
            }
        }
        break;
    case 5:
        if (((u32) (teeteringTowers_StepTime - 0x3D) < 0x1D) && (ContBtnTrg[((s8 *) teeteringTowers_PlayerObj[0].data)[0x56]] & A_BUTTON)) {
            HuAudSeqFadeOut(0x28);
            teeteringTowers_StepTime = 0x5A;
        }
        if (teeteringTowers_StepTime == 0x5A) {
            InitFadeOut(0, 0x14);
        } else if (WipeStatGet() == 0) {
            if (teeteringTowers_StepTime >= 0x5B) {
                omOvlReturnEx(1);
            }
        }
        break;
    case 6:
        if (GMesWait() == 0) {
            HuAudFXAllFadeOut(0x28);
            InitFadeOut(0, 0x14);
            teeteringTowers_GameStep = 7;
        }
        break;
    case 7:
        if (WipeStatGet() == 0) {
            omOvlReturnEx(1);
        }
        break;
    }
    teeteringTowers_StepTime++;
}

// Clears the variables of the stage.
void teeteringTowers_WorkInit(void) {
    teeteringTowers_ItemPlaceNo = 0;
    teeteringTowers_Result = 0;
    teeteringTowers_IsBackMoving = 0;
    teeteringTowers_PlatformNo = 0;
}

// Exchanges two numbers.
void teeteringTowers_Swap(s32* a, s32* b) {
    s32 temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

// Takes a platform away. It is used for one that is not in the game.
void teeteringTowers_PlatformHide(omObjData *obj) {
    Hu3DModelAttrChange(*obj->model, 0x4, 0x4);
    obj->trans.y = -10000.0f;
}
