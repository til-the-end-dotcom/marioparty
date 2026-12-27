// Platform Peril, a minigame for four players: the steps of the game.
// A race over platforms that shake and fall after somebody has stood on them. The first player at the goal gets 10 coins.
// Mario Party 2 has it as ovl_28_PlatformPeril, with other code.
#include "common.h"
#include "PlatformPeril.h"

s32 platformPeril_StateTimer = 0;
s32 platformPeril_ResultTimer = 0;
s32 platformPeril_MusicTime = 0xFFFF; // ResultTimer when the music started

// Starts the minigame.
void platformPeril_OvlEntry(void) {
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "ＳＴＡＲＴ"
    GMesPreload("\x82\x63\x82\x71\x82\x60\x82\x76", 1); // "ＤＲＡＷ"
    GMesPreload("\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67", 1); // "ＦＩＮＩＳＨ"
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    omAddObj(4, 0, 0, -1, &platformPeril_ExitMain);
    omAddObj(1, 0, 0, 1, &platformPeril_GameInit);
    MgAccelDiv = 10.0f;
    SetFadeInTypeAndTime(0, 0x10);
}

// Leaves the minigame when the system asks for it.
void platformPeril_ExitMain(void) {
    if (omSysExitReq == 1) {
        HuAudSeqFadeOut(0x28);
        omOvlReturnEx(1);
    }
}

// Makes the camera, the players, the course and the coins.
void platformPeril_GameInit(omObjData* obj) {
    platformPeril_State = 0;
    platformPeril_StateTimer = 0;
    platformPeril_WorkInit();
    MgPlayStatUpdate();
    platformPeril_CameraInit();
    platformPeril_PlayerCreate();
    platformPeril_CourseCreate();
    platformPeril_CoinCreate();
    platformPeril_IntroCameraInit();
    obj->func_ptr = &platformPeril_GameMain;
}

// The steps of the game, from the start to the result.
void platformPeril_GameMain(omObjData *obj) {
    omObjData **players;
    s32 winner;

    MgPlayStatUpdate();
    switch (platformPeril_State) {
    case 0:
        platformPeril_State = 1;
        break;
    case 1:
        if (platformPeril_IntroCheck() == 1) {
            MgPlayStatGameSet();
            MgPlayStatUpdate();
            platformPeril_State = 2;
            platformPeril_RunTimer = 0;
            platformPeril_StateTimer = 0;
        }
        break;
    case 2:
        if (platformPeril_StateTimer >= 0x2E) {
            platformPeril_DoNothing3();
            platformPeril_State = 3;
        }
        break;
    case 3:
        platformPeril_State = 4;
        break;
    case 4:
        platformPeril_EffectMain();
        if (platformPeril_RaceEndCheck() == 1) {
            GMesCreate(2);
            platformPeril_State = 5;
            platformPeril_StateTimer = 0;
            HuAudSeqFadeOut(0x28);
        }
        break;
    case 5:
        platformPeril_EffectMain();
        if (platformPeril_StateTimer == 3) {
            platformPeril_DoNothing1();
        } else if (platformPeril_PlayerObjs[platformPeril_Winner]->trans.z < platformPeril_GoalZ) {
            platformPeril_State = 6;
            platformPeril_StateTimer = 0;
        }
        break;
    case 6:
        platformPeril_EffectMain();
        if (platformPeril_StateTimer == 1) {
            players = omGetGroupMemberList(2);
            winner = platformPeril_Winner;
            platformPeril_GoalCameraInit(players[winner]);
            GwPlayer[platformPeril_Winner].coins_mg += 0xA;
            platformPeril_IsGoalCameraDone = 0;
        } else if (platformPeril_StateTimer >= 2) {
            if (platformPeril_IsGoalCameraDone == 0) {
                platformPeril_IsGoalCameraDone = platformPeril_GoalCameraMain();
            } else if (platformPeril_StateTimer >= 2) {
                if (_CheckFlag(FLAG_ISLAND) != 0) {
                    platformPeril_State = 9;
                } else {
                    platformPeril_State = 7;
                    platformPeril_ResultTimer = 0;
                    platformPeril_MusicTime = 0xFFFF;
                }
            }
        }
        break;
    case 7:
        if (platformPeril_MusicTime == 0xFFFF) {
            PlayMusic(0x32);
            players = omGetGroupMemberList(2);
            winner = platformPeril_Winner;
            Hu3DMotionCopy(players[winner]->model[0], players[winner]->motion[0xD]);
            Hu3DMotionCopy(players[(winner + 1) % 4]->model[0], players[(winner + 1) % 4]->motion[0xE]);
            Hu3DMotionCopy(players[(winner + 2) % 4]->model[0], players[(winner + 2) % 4]->motion[0xE]);
            Hu3DMotionCopy(players[(winner + 3) % 4]->model[0], players[(winner + 3) % 4]->motion[0xE]);
            platformPeril_MusicTime = platformPeril_ResultTimer;
        } else if (platformPeril_ResultTimer == (platformPeril_MusicTime + 0x2A)) {
            GMesCreate(4, GwPlayer[platformPeril_Winner].character);
            PlaySound(GwPlayer[platformPeril_Winner].character + 0x451);
        } else if (platformPeril_ResultTimer == (platformPeril_MusicTime + 0xA8)) {
            InitFadeOut(0, 0x14);
        } else if (WipeStatGet() == 0) {
            if (platformPeril_MusicTime + 0xA8 < platformPeril_ResultTimer) {
                omOvlReturnEx(1);
            }
        }
        platformPeril_ResultTimer++;
        break;
    case 8:
        if (platformPeril_ResultTimer == 0) {
            HuAudSeqFadeOut(0x19);
        } else if (platformPeril_ResultTimer == 0x1E) {
            GMesCreate(0x11);
        } else if ((GMesStatAllGet() == 2) && (platformPeril_MusicTime == 0xFFFF) && (platformPeril_ResultTimer >= 0x1F)) {
            PlayMusic(0x34);
            platformPeril_MusicTime = platformPeril_ResultTimer;
        } else if (platformPeril_ResultTimer == (platformPeril_MusicTime + 0xB4)) {
            InitFadeOut(0, 0x14);
        }
        if (WipeStatGet() == 0) {
            if (platformPeril_MusicTime + 0xB4 < platformPeril_ResultTimer) {
                omOvlReturnEx(1);
            }
        }
        platformPeril_ResultTimer++;
        break;
    case 9:
        platformPeril_EffectMain();
        if (GMesWait() == 0) {
            HuAudFXAllFadeOut(0x28);
            InitFadeOut(0, 0x14);
            platformPeril_State = 0xA;
        }
        break;
    case 10:
        platformPeril_EffectMain();
        if (WipeStatGet() == 0) {
            omOvlReturnEx(1);
        }
        break;
    }
    platformPeril_StateTimer++;
}

// Moves the camera at the start. Returns 1 when it has arrived.
s32 platformPeril_IntroCheck(void) {
    if (platformPeril_IntroCameraMain()) {
        return 1;
    } else {
        return 0;
    }
}

// Returns 1 when a player has reached the goal. When all have fallen it starts the draw.
s32 platformPeril_RaceEndCheck(void) {
    s32 isAllOut;
    s32 i;

    isAllOut = 1;
    for (i = 0; i < 4; i++) {
        if (platformPeril_PlayerObjs[i]->work[2] == 0) {
            isAllOut = 0;
            break;
        }
        if (platformPeril_PlayerObjs[i]->work[2] == 4) {
            isAllOut = 0;
        }
    }
    platformPeril_PlayersLeft &= 0xF;
    if (platformPeril_Winner != -1) {
        return 1;
    }
    if (isAllOut == 1) {
        platformPeril_State = 8;
        return 0;
    }
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        for (i = 0; i < 4; i++) {
            if (!(GwPlayer[i].flags & 1) && (platformPeril_PlayerObjs[i]->work[2] == 0xFF)) {
                platformPeril_State = 9;
                HuAudSeqFadeOut(0x28);
                GMesCreate(2);
                return 0;
            }
        }
    }
    return 0;
}
