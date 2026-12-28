// Chance Time: the messages, the way out, and the check if the player hits a wheel.
#include "ChanceTime.h"

void sMBWinInputExec(s16, s8);

// Unused in the game: sets zoom, rotation and center of the camera.
void chanceTime_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
}

// Leaves the overlay when that was asked for.
void chanceTime_ExitMain(omObjData *obj) {
    s16 fadeType;

    if (omSysExitReq == 1) {
        if (chanceTime_IsExitFade == 0) {
            fadeType = 3;
            if (chanceTime_IsKoopaTime == 0) {
                fadeType = 5;
            }
            InitFadeOut(fadeType, 0x10);
            chanceTime_IsExitFade = 1;
            return;
        }
        if (WipeStatGet() == 0) {
            MBStatusClose();
            MBBackKill();
            MBBackClose();
            GMesSprClose();
            HuWinAllKill();
            HuAudSeqFadeOut(0x28);
            omOvlReturnEx(1);
        }
    }
}

// Does the player touch the wheel?
s16 chanceTime_WheelHitCheck(omObjData *obj, f32 size, omObjData *player) {
    MgPlayerData *data = player->data;
    Vec diff;
    f32 half;

    diff.x = player->trans.x - obj->trans.x;
    diff.y = player->trans.y + data->height + 10.0f - obj->trans.y;
    diff.z = player->trans.z - obj->trans.z;
    half = size / 2.0f;
    if (-half < diff.x && diff.x < half && -half < diff.z && diff.z < half && -half < diff.y && diff.y < half) {
        return 1;
    }
    return 0;
}

const char chanceTime_NameDonkey[] = "DK";

const char chanceTime_NameWario[] = "Wario";

const char chanceTime_NameYoshi[] = "Yoshi";

const char chanceTime_NamePeach[] = "Peach";

const char chanceTime_NameLuigi[] = "Luigi";

const char chanceTime_NameMario[] = "Mario";

const char chanceTime_UnitNone[] = "none";

const char chanceTime_UnitCoins[] = "Coins";

const char chanceTime_UnitStars[] = "Stars";

// Works out what each player gets and tells it.
void chanceTime_ResultMessProc(void) {
    s32 mess;
    s32 unit;
    s16 who;
    s16 win;
    s16 n;
    s16 stars;
    u8 charNo;
    u8 otherChar;

    mess = 0;
    unit = 0;
    who = 0;
    chanceTime_IsMessDone = 0;
    win = CreateTextWindow(0x64, 0x8C, 0x11, 4);
    ShowTextWindow(win);
    n = 0;
    switch (chanceTime_TradeNo) {
    case 0:
        who = 0;
        if (GwPlayer[chanceTime_LeftPlayer].stars != 0) {
            chanceTime_StarChanges.left--;
            chanceTime_StarChanges.right++;
        }
        mess = 0xEC;
        unit = 0;
        break;
    case 1:
        who = 1;
        if (GwPlayer[chanceTime_RightPlayer].stars != 0) {
            chanceTime_StarChanges.left++;
            chanceTime_StarChanges.right--;
        }
        mess = 0xEC;
        unit = 0;
        break;
    case 2:
        if (GwPlayer[chanceTime_LeftPlayer].coins != 0) {
            if (GwPlayer[chanceTime_LeftPlayer].coins < 10) {
                n = GwPlayer[chanceTime_LeftPlayer].coins;
            } else {
                n = 10;
            }
        }
        chanceTime_CoinChanges.left -= n;
        chanceTime_CoinChanges.right += n;
        who = 0;
        mess = 0xEB;
        unit = 1;
        break;
    case 3:
        if (GwPlayer[chanceTime_RightPlayer].coins != 0) {
            if (GwPlayer[chanceTime_RightPlayer].coins < 10) {
                n = GwPlayer[chanceTime_RightPlayer].coins;
            } else {
                n = 10;
            }
        }
        chanceTime_CoinChanges.left += n;
        chanceTime_CoinChanges.right -= n;
        who = 1;
        mess = 0xEB;
        unit = 1;
        break;
    case 4:
        n = GwPlayer[chanceTime_LeftPlayer].coins;
        chanceTime_CoinChanges.left = GwPlayer[chanceTime_RightPlayer].coins - n;
        chanceTime_CoinChanges.right = n - GwPlayer[chanceTime_RightPlayer].coins;
        who = 0;
        mess = 0xEF;
        unit = 1;
        break;
    case 5:
        if (GwPlayer[chanceTime_LeftPlayer].coins != 0) {
            if (GwPlayer[chanceTime_LeftPlayer].coins < 20) {
                n = GwPlayer[chanceTime_LeftPlayer].coins;
            } else {
                n = 20;
            }
        }
        chanceTime_CoinChanges.left -= n;
        chanceTime_CoinChanges.right += n;
        who = 0;
        mess = 0xEB;
        unit = 1;
        break;
    case 6:
        if (GwPlayer[chanceTime_RightPlayer].coins != 0) {
            if (GwPlayer[chanceTime_RightPlayer].coins < 20) {
                n = GwPlayer[chanceTime_RightPlayer].coins;
            } else {
                n = 20;
            }
        }
        chanceTime_CoinChanges.left += n;
        chanceTime_CoinChanges.right -= n;
        who = 1;
        mess = 0xEB;
        unit = 1;
        break;
    case 7:
        if (GwPlayer[chanceTime_LeftPlayer].coins != 0) {
            if (GwPlayer[chanceTime_LeftPlayer].coins < 30) {
                n = GwPlayer[chanceTime_LeftPlayer].coins;
            } else {
                n = 30;
            }
        }
        chanceTime_CoinChanges.left -= n;
        chanceTime_CoinChanges.right += n;
        who = 0;
        mess = 0xEB;
        unit = 1;
        break;
    case 8:
        if (GwPlayer[chanceTime_RightPlayer].coins != 0) {
            if (GwPlayer[chanceTime_RightPlayer].coins < 30) {
                n = GwPlayer[chanceTime_RightPlayer].coins;
            } else {
                n = 30;
            }
        }
        chanceTime_CoinChanges.left += n;
        chanceTime_CoinChanges.right -= n;
        who = 1;
        mess = 0xEB;
        unit = 1;
        break;
    case 9:
        if (MBItemWarpBlockSwapCheck(chanceTime_LeftPlayer, chanceTime_RightPlayer) != 0) {
            sMBItemWarpBlockSwapSet(chanceTime_LeftPlayer, chanceTime_RightPlayer);
            mess = 0xF1;
            who = 0;
        } else {
            mess = 0xF2;
            who = 0;
        }
        unit = 2;
        break;
    case 10:
        stars = GwPlayer[chanceTime_LeftPlayer].stars;
        chanceTime_StarChanges.left = GwPlayer[chanceTime_RightPlayer].stars - stars;
        chanceTime_StarChanges.right = stars - GwPlayer[chanceTime_RightPlayer].stars;
        who = 0;
        mess = 0xF3;
        unit = 0;
        break;
    }
    if (who == 0) {
        charNo = GwPlayer[chanceTime_LeftPlayer].character;
        otherChar = GwPlayer[chanceTime_RightPlayer].character;
    } else {
        otherChar = GwPlayer[chanceTime_LeftPlayer].character;
        charNo = GwPlayer[chanceTime_RightPlayer].character;
    }
    HuWinInsertMesSet(win, chanceTime_CharacterNames[charNo], 0);
    HuWinInsertMesSet(win, chanceTime_CharacterNames[otherChar], 1);
    HuWinInsertMesSet(win, (void *) (&chanceTime_UnitNames)[unit], 2);
    LoadStringIntoWindow(win, (void *) mess, -1, -1);
    HuWinMesSpeedSet(win, 0);
    WaitForTextConfirmation(win);
    chanceTime_IsMessDone = 1;
    HideTextWindow(win);
    while (1) {
        HuPrcVSleep();
    }
}

// Shows the message before the start.
void chanceTime_IntroMessProc(void) {
    s16 win;

    chanceTime_IsMessDone = 0;
    win = CreateTextWindow(100, 140, 17, 4);
    ShowTextWindow(win);
    LoadStringIntoWindow(win, (void*)0xEA, -1, -1);
    HuWinMesSpeedSet(win, 0);
    sMBWinInputExec(win, chanceTime_PlayerOrder[0]);
    chanceTime_IsMessDone = 1;
    HideTextWindow(win);
    while (1) {
        HuPrcVSleep();
    }

}

// Shows the message before the start of Bowser's Chance Time.
void chanceTime_KoopaIntroMessProc(void) {
    s16 win;

    chanceTime_IsMessDone = 0;
    win = CreateTextWindow(0x1E, 0x3C, 0x12, 4);
    ShowTextWindow(win);
    LoadStringIntoWindow(win, (void*)0xD0, -1, -1);
    HuWinMesSpeedSet(win, 0);
    sMBWinInputExec(win, chanceTime_PlayerOrder[0]);
    chanceTime_IsMessDone = 1;
    HideTextWindow(win);
    while (1) {
        HuPrcVSleep();
    }

}

// Bowser takes the coins of the player.
void chanceTime_PayMessProc(void) {
    s16 win;
    s16 coins;
    s32 price;

    price = 0;
    chanceTime_IsMessDone = 0;
    win = CreateTextWindow(0x1E, 0x3C, 0x12, 4);
    ShowTextWindow(win);
    coins = 0;
    switch (chanceTime_TradeNo) {
    case 2:
        if (GwPlayer[chanceTime_LeftPlayer].coins != 0) {
            if (GwPlayer[chanceTime_LeftPlayer].coins < 10) {
                coins = GwPlayer[chanceTime_LeftPlayer].coins;
            } else {
                coins = 10;
            }
        }
        price = 10;
        chanceTime_CoinChanges.left -= coins;
        break;
    case 5:
        if (GwPlayer[chanceTime_LeftPlayer].coins != 0) {
            if (GwPlayer[chanceTime_LeftPlayer].coins < 20) {
                coins = GwPlayer[chanceTime_LeftPlayer].coins;
            } else {
                coins = 20;
            }
        }
        price = 20;
        chanceTime_CoinChanges.left -= coins;
        break;
    case 7:
        if (GwPlayer[chanceTime_LeftPlayer].coins != 0) {
            if (GwPlayer[chanceTime_LeftPlayer].coins < 30) {
                coins = GwPlayer[chanceTime_LeftPlayer].coins;
            } else {
                coins = 30;
            }
        }
        price = 30;
        chanceTime_CoinChanges.left -= coins;
        break;
    }
    HuWinInsertMesSet(win, chanceTime_CharacterNames[GwPlayer[chanceTime_LeftPlayer].character], 0);
    sprintf(chanceTime_PayCoins, (s8 *) "%d", coins);
    HuWinInsertMesSet(win, chanceTime_PayCoins, 1);
    HuWinMesSpeedSet(win, 0);
    if (coins >= price) {
        LoadStringIntoWindow(win, (void *) 0xD1, -1, -1);
    } else {
        LoadStringIntoWindow(win, (void *) 0xD2, -1, -1);
    }
    WaitForTextConfirmation(win);
    MBCoinTakeCreate(chanceTime_LeftPlayer, -coins);
    if (coins != 0) {
        if (chanceTime_LeftPlayer == chanceTime_PlayerOrder[0]) {
            MgPlayerMotionSet(MgPlayerObjs[0], 0x24);
        }
    }
    HuWinMesClear(win);
    LoadStringIntoWindow(win, (void *) 0xD3, -1, -1);
    WaitForTextConfirmation(win);
    chanceTime_IsMessDone = 1;
    HideTextWindow(win);
    while (1) {
        HuPrcVSleep();
    }
}
