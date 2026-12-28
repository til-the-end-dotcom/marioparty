// Hot Bob-omb: the rules, the computer players and the end of the game.
#include "common.h"
#include "HotBobOmb.h"

// Loads the sprites.
void hotBobOmb_SpriteCreate(void) {
    hotBobOmb_EndStep = 0;
    hotBobOmb_SprGroup = InitSprite(0x76);
    hotBobOmb_HiddenSprite = InitEspriteSlot(hotBobOmb_SprGroup, 2, 1);
    espTPLvlSet(hotBobOmb_HiddenSprite, 0);
    espDispOff(hotBobOmb_HiddenSprite);
    hotBobOmb_StartSprite = InitEspriteSlot(hotBobOmb_SprGroup, 1, 1);
    espDispOff(hotBobOmb_StartSprite);
}

// The end of the game: the message, the coins and the fade out.
void hotBobOmb_GameEnd(void) {
    s32 i;
    s32 prize;
    s32 coins;

    switch (hotBobOmb_EndStep) {
    case 0:
        HuAudSeqFadeOut(0x1C);
        hotBobOmb_EndTimer = 30;
        hotBobOmb_EndStep++;
        break;
    case 1:
        if (--hotBobOmb_EndTimer < 0) {
            GMesCreate(2);
            if (_CheckFlag(FLAG_ISLAND) != 0) {
                HuAudSeqFadeOut(0x28);
            }
            hotBobOmb_EndTimer = 18;
            hotBobOmb_EndStep++;
        }
        break;
    case 2:
        if (GMesStatAllGet() == 2) {
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                PlayMusic(0x34);
                Hu3DMotionCopy(hotBobOmb_PlayerObjs[hotBobOmb_Loser]->model[0], hotBobOmb_PlayerObjs[hotBobOmb_Loser]->motion[7]);
                Hu3DMotionCopy(hotBobOmb_PlayerObjs[(hotBobOmb_Loser + 1) % 4]->model[0], hotBobOmb_PlayerObjs[(hotBobOmb_Loser + 1) % 4]->motion[5]);
                Hu3DMotionCopy(hotBobOmb_PlayerObjs[(hotBobOmb_Loser + 2) % 4]->model[0], hotBobOmb_PlayerObjs[(hotBobOmb_Loser + 2) % 4]->motion[5]);
                Hu3DMotionCopy(hotBobOmb_PlayerObjs[(hotBobOmb_Loser + 3) % 4]->model[0], hotBobOmb_PlayerObjs[(hotBobOmb_Loser + 3) % 4]->motion[5]);
                hotBobOmb_EndStep++;
            } else {
                hotBobOmb_EndStep = 5;
            }
        }
        break;
    case 3:
        if (--hotBobOmb_EndTimer < 0) {
            hotBobOmb_EndStep += 2;
        }
        break;
    case 4:
        hotBobOmb_EndStep++;
        break;
    case 5:
        if (_CheckFlag(FLAG_ISLAND) == 0) {
            GMesCreate(5, GwPlayer[hotBobOmb_Loser].character);
            PlaySound(GwPlayer[hotBobOmb_Loser].character + 0x44A);
        }
        prize = 5;
        coins = GwPlayer[hotBobOmb_Loser].coins;
        if (coins < 15) {
            GwPlayer[hotBobOmb_Loser].coins_mg = -coins;
        } else {
            GwPlayer[hotBobOmb_Loser].coins_mg = -15;
        }
        for (i = 0; i < 4; i++) {
            if (i != hotBobOmb_Loser) {
                GwPlayer[i].coins_mg += prize;
            }
        }
        hotBobOmb_EndTimer = 112;
        if (_CheckFlag(FLAG_ISLAND) == 0) {
            hotBobOmb_EndStep++;
        } else {
            hotBobOmb_EndStep = 8;
        }
        break;
    case 6:
        if (--hotBobOmb_EndTimer < 0) {
            InitFadeOut(0, 0x14);
            if (_CheckFlag(FLAG_ISLAND) != 0) {
                HuAudFXAllFadeOut(0x28);
            }
            hotBobOmb_EndStep++;
        }
        break;
    case 7:
        if (WipeStatGet() == 0) {
            omOvlReturnEx(1);
        }
        break;
    case 8:
        if (GMesWait() == 0) {
            InitFadeOut(0, 0x14);
            hotBobOmb_EndStep = 7;
        }
        break;
    }
}

// Sets up the variables. The fuse burns for 390 to 600 frames.
void hotBobOmb_WorkInit(omObjData *obj) {
    hotBobOmb_SpriteCreate();
    hotBobOmb_ThrowDir = 2;
    D_800FA98C_HotBobOmb = 0x8000;
    D_800FA9A0_HotBobOmb = 0x4000;
    hotBobOmb_Thrower = 0;
    hotBobOmb_Receiver = 0;
    *hotBobOmb_HasBomb = 1;
    hotBobOmb_HasBomb[1] = 0;
    hotBobOmb_HasBomb[2] = 0;
    hotBobOmb_HasBomb[3] = 0;
    *hotBobOmb_Ports = GwPlayer[0].port;
    hotBobOmb_Ports[1] = GwPlayer[1].port;
    hotBobOmb_Ports[2] = GwPlayer[2].port;
    hotBobOmb_Ports[3] = GwPlayer[3].port;
    hotBobOmb_FuseTimer = hotBobOmb_FuseTime = (hotBobOmb_RandGet() % 211) + 0x186;
    hotBobOmb_FuseSoundStep = hotBobOmb_FuseTimer / 15;
    hotBobOmb_FlyTimer = 0;
    *hotBobOmb_CatchTimers = 0;
    hotBobOmb_CatchTimers[1] = 0;
    hotBobOmb_CatchTimers[2] = 0;
    hotBobOmb_CatchTimers[3] = 0;
    hotBobOmb_IsThrowOk = 1;
    hotBobOmb_HoldTimer = 0x5A;
    D_800FA9B8_HotBobOmb = 0;
    hotBobOmb_Level = 0;
    D_800FA8D0_HotBobOmb = 0;
}

// Returns 1 when the player may throw the bomb.
s32 hotBobOmb_ThrowCheck(s32 playerNo) {
    s32 timer;

    timer = hotBobOmb_CatchTimers[playerNo];
    if (timer <= 0 && hotBobOmb_FlyTimer <= 0) {
        return 1;
    }
    if (D_800FA8D0_HotBobOmb == 0 && hotBobOmb_ThrowTbl[hotBobOmb_Level][timer] != 0) {
        return 1;
    }
    return 0;
}

// Counts down the fuse and the flight of the bomb.
void hotBobOmb_FuseMain(void) {
    s32 *timer;
    s32 time;
    s32 i;

    hotBobOmb_FuseTimer--;
    if ((hotBobOmb_FuseTimer <= 0) && (hotBobOmb_Thrower == hotBobOmb_Receiver)) {
        hotBobOmb_GameStep = 4;
        hotBobOmb_Loser = hotBobOmb_Thrower;
    }
    // Levels 3, 2 and 1 are never used, because the first test is true for them too
    if (hotBobOmb_FuseTimer < 0x96) {
        hotBobOmb_Level = 4;
        i = 0;
    } else if (hotBobOmb_FuseTimer < 0x78) {
        hotBobOmb_Level = 3;
        i = 0;
    } else if (hotBobOmb_FuseTimer < 0x5A) {
        hotBobOmb_Level = 2;
        i = 0;
    } else if (hotBobOmb_FuseTimer < 0x2D) {
        hotBobOmb_Level = 1;
        i = 0;
    } else {
        hotBobOmb_Level = 0;
        i = 0;
    }
    do {
        timer = &hotBobOmb_CatchTimers[i];
        time = *timer;
        if (time > 0) {
            *timer = time - 1;
        }
        i++;
    } while (i < 4);
    if (hotBobOmb_FlyTimer > 0) {
        hotBobOmb_FlyTimer--;
        if (hotBobOmb_FlyTimer == 0) {
            hotBobOmb_CatchTimers[hotBobOmb_Receiver] = 0x19;
            D_800FA8D0_HotBobOmb = 0;
            hotBobOmb_Thrower = hotBobOmb_Receiver;
        }
    }
    if (hotBobOmb_CatchTimers[hotBobOmb_Thrower] <= 0) {
        D_800FA8D0_HotBobOmb = 0;
    }
}

// Presses A for a computer player. The better the player, the longer the wait.
void hotBobOmb_ComMain(s32 playerNo) {
    s32 wait;

    wait = 2;
    switch (GwPlayer[playerNo].cpu_difficulty) {
    case 1:
        break;
    case 0:
        wait = 1;
        break;
    case 3:
        wait = 4;
        break;
    case 2:
        wait = 3;
        break;
    }
    if ((((rand8()) % (wait * 2)) == 0) || (hotBobOmb_ComTimers[playerNo] == (wait * 2))) {
        *(&ContBtn[playerNo]) = *(&ContBtn[playerNo]) | 0x8000;
        *(&ContBtnTrg[playerNo]) |= 0x8000;
        hotBobOmb_ComTimers[playerNo] = 0;
    }
    ContStkX[playerNo] = (((rand8()) % 3) - 1) * 0x32;
    ContStkY[playerNo] = (((rand8()) % 3) - 1) * 0x32;
    *(&hotBobOmb_ComTimers[playerNo]) += 1;
}

// Returns the direction of the stick, 0 to 8 (4: not moved).
s32 hotBobOmb_StickDirGet(s8 stickX, s8 stickY) {
    s32 x = stickX;
    s32 y = stickY;
    s32 absX = abs(x);
    s32 absY = abs(y);

    if (absY < absX) {
        if (absX / 2 < absY) {
            if (y > 0) {
                y = 1;
            } else {
                y = -1;
            }
        } else {
            y = 0;
        }
        if (x > 10) {
            x = 1;
        } else {
            x = x < -10 ? -1 : 0;
        }
    } else {
        if (absY / 2 < absX) {
            if (x > 0) {
                x = 1;
            } else {
                x = -1;
            }
        } else {
            x = 0;
        }
        if (y > 10) {
            y = 1;
        } else {
            y = y < -10 ? -1 : 0;
        }
    }
    return (y + 1) * 3 + (x + 1);
}

// Reads the pad of the player with the bomb and starts a throw.
void hotBobOmb_PlayerPad(s32 playerNo) {
    s32 buttons[4] = { 16384, 32768, 32768, 16384 };
    s32 buttons2[4] = { 32768, 16384, 16384, 32768 };
    s32 targets[4][9] = { 3, 3, 2, 3, 2, 1, 3, 1, 1, 3, 3, 2, 0, 3, 2, 0, 0, 2, 3, 3, 3, 3, 0, 1, 0, 1, 1, 2, 2, 2, 0, 1, 2, 0, 0, 1 };
    s32 dirs[4][4] = { -1, 0, 2, 1, 1, -1, 0, 2, 2, 1, -1, 0, 0, 2, 1, -1 };
    s32 port;
    s32 receiver;

    hotBobOmb_IsThrowOk = hotBobOmb_ThrowCheck(playerNo);
    if (hotBobOmb_GameStep != 3) {
        return;
    }
    if (hotBobOmb_Thrower != playerNo) {
        return;
    }
    if (hotBobOmb_IsThrowOk == 1) {
        if (GwPlayer[playerNo].flags & 1) {
            hotBobOmb_ComMain(hotBobOmb_Ports[playerNo]);
        }
        if (ContBtnTrg[*(&hotBobOmb_Ports[playerNo])] & 0x8000) {
            hotBobOmb_HasBomb[playerNo] = 0;
            hotBobOmb_HoldTimer = 0x5A;
            port = *(&hotBobOmb_Ports[playerNo]);
            receiver = targets[playerNo][hotBobOmb_StickDirGet(ContStkX[port], ContStkY[port])];
            hotBobOmb_HasBomb[receiver] = 1;
            hotBobOmb_Receiver = receiver;
            hotBobOmb_FlyTimer = 0x12 - hotBobOmb_Level;
            hotBobOmb_ThrowDir = dirs[playerNo][receiver];
            D_800FA9A0_HotBobOmb = buttons[playerNo];
            D_800FA98C_HotBobOmb = buttons2[playerNo];
            hotBobOmb_CatchTimers[playerNo] = 0;
            return;
        }
        hotBobOmb_HoldTimer--;
    }
}
