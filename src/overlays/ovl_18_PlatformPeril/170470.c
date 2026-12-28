// Platform Peril: the background, the computer players, the dust, and the camera at the start and at the goal.
#include "PlatformPeril.h"

f32 platformPeril_ComAngles[] = { 180.0f, 180.0f, 180.0f, 180.0f };
s32 platformPeril_ComButtons[4] = { 0 };
s32 platformPeril_PlayerBits[] = { 1, 2, 4, 8 };
s32 platformPeril_IsGoalStickSet = 0; // only set

CameraKey platformPeril_IntroCameraKeys[] = {
    { 1500.0f, 100.0f, 121.0f, 200.0f, 320.7f, 405.0f, 0.0f, 21.75f, 0 },
    { 875.0f, -100.0f, 146.0f, 200.0f, 326.7f, 327.0f, 0.0f, 17.25f, 0 },
    { 250.0f, -300.0f, 171.0f, 200.0f, 332.7f, 250.0f, 0.0f, 18.0f, 2 },
    { 200.0f, -300.0f, 171.0f, 200.0f, 332.7f, 225.0f, 0.0f, 23.25f, 0 },
    { 200.0f, 100.0f, 171.0f, 230.0f, 332.7f, 180.0f, 0.0f, 19.5f, 0 },
    { 300.0f, 360.0f, 171.0f, 265.0f, 322.7f, 100.0f, 0.0f, 18.0f, 0 },
    { 800.0f, 250.0f, 181.0f, 385.0f, 312.7f, 45.0f, 0.0f, 15.0f, 1 },
    { 2300.0f, 0.0f, 101.0f, 400.0f, 312.7f, 45.0f, 0.0f, 1.5f, 0 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

CameraKey *platformPeril_UnusedCameraKey = platformPeril_IntroCameraKeys; // only set
s32 platformPeril_UnusedCameraKeyNo = 0; // only set
f32 platformPeril_IntroCameraRate = 0.0f;
CameraKey *platformPeril_IntroCameraKey = platformPeril_IntroCameraKeys;
s32 platformPeril_IntroCameraKeyNo = 0;
s32 platformPeril_IsStartMesShown = 0;
s32 platformPeril_IsMusicStarted = 0;

GoalCameraKey platformPeril_GoalCameraKeys[] = {
    { 2300.0f, 0.0f, 101.0f, 400.0f, 312.7f, 45.0f, 0.0f, 30.0f, 0x2000000 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

f32 platformPeril_GoalCameraRate = 0.0f;
GoalCameraKey *platformPeril_GoalCameraKey = platformPeril_GoalCameraKeys;
s32 platformPeril_GoalCameraKeyNo = 0;

// Adds the object of the background.
void platformPeril_BackgroundCreate(void) {
    omAddObj(3, 0, 0, -1, &platformPeril_BackgroundInit);
}

// Shows the picture behind the course.
void platformPeril_BackgroundInit(omObjData* obj) {
    s32 sprite;

    obj->func_ptr = NULL;
    sprite = InitSprite(0x2A0009);
    sprite = InitEspriteSlot(sprite, 0, 0);
    espAttrSet(sprite, 0x4000);
    SetBasicSpritePos(sprite, 0xA0, 0x78);
    ShowBasicSprite(sprite);
}

// Computer: a small angle that depends on the place of the player, so that not all run the same way.
s32 platformPeril_ComTurnGet(omObjData *obj) {
    s32 random;
    s32 angle;

    random = (s32) (2.0 * (obj->trans.x * 200.0)) % 100;
    angle = 1;
    if (random < 0xC) {
        return angle;
    } else {
        if (random >= 0x59) {
            return -1;
        }
        angle = 4;
        if (random < 0x19) {
            /* Duplicate return node #8. Try simplifying control flow for better match */
            return angle;
        } else {
            if (random >= 0x4C) {
                return -4;
            }
            if (random < 0x20) {
                angle = 7;
            } else {
                angle = -(random >= 0x45) & ~6;
            }
            /* Duplicate return node #8. Try simplifying control flow for better match */
            return angle;
        }
    }
}

// Computer: -1 on one half of the course, 1 on the other.
s32 platformPeril_ComMiddleDirGet(s32 column) {
    return -(column < 6) | 1;
}

// Angle to the goal. It is always 0, although it computes the column.
f32 platformPeril_GoalAngleGet(f32 x) {
    u16 column;
    u16 last;

    column = (s32) ((x + 600.0f) / 100.0f);
    last = 11;
    if (column > last) {
        column = last;
    }
    return 0.0f;
}

// Unused in the game: angle to the goal from a table.
f32 platformPeril_GoalAngleTblGet(f32 x) {
    f32 tbl[12] = { 0.0f, 0.0f, 0.0f, 0.0f, 90.0f, 90.0f, -90.0f, -90.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    s32 column;

    column = (x + 600.0f) / 100.0f;
    if (column < 0) {
        column = 0;
    } else if (column >= 0xC) {
        column = 0xB;
    }
    return tbl[column];
}

// Returns 1 if two angles are not more than 20 degrees apart.
s32 platformPeril_IsAngleNear(f32 angle1, f32 angle2) {
    s32 isNear;

    isNear = 0;
    if ((angle1 + 20.0 >= angle2) && (angle1 - 20.0 <= angle2)) {
        isNear = 1;
    }
    return isNear;
}

// Computer: returns 1 if the direction has not changed much in the last frames.
s32 platformPeril_ComIsSteady(s32 no) {
    s32 i;
    f32 *log;
    s32 isSteady = 1;

    for (i = 1; i < 3; i++) {
        log = &platformPeril_ComAngleLog[no].unk_00;
        if (platformPeril_IsAngleNear(platformPeril_ComAngleLog[no].unk_00, log[i]) == 0) {
            isSteady = 0;
            break;
        }
    }
    return isSteady;
}

// Computer: direction at the edge of a platform, and whether to jump.
f32 platformPeril_ComJumpAngleGet(omObjData *obj, s32 *isJump) {
    s32 x;
    s32 y;
    s32 z;
    s32 free;
    s32 dir;
    s32 turn;
    f64 ang;
    f64 ofs;

    free = 0;
    dir = 1;
    *isJump = 1;
    platformPeril_TilePosGet(obj->trans.x, obj->trans.y, obj->trans.z, &x, (s32) &y, (s32) &z);
    if (x == 0) {
        free += 4;
    } else if (platformPeril_CourseMap[z + 3][x - 1] == 2) {
        free += 4;
    }
    if (platformPeril_CourseMap[z + 3][x] == 2) {
        free += 2;
    }
    if (x == 11) {
        free++;
    } else if (platformPeril_CourseMap[z + 3][x + 1] == 2) {
        free++;
    }
    if (!(free & 2)) {
        turn = platformPeril_ComTurnGet(obj);
        if (turn == 0) {
            return 180.0f;
        }
        return (f32) turn + 180.0;
    }
    if (free == 2) {
        dir = platformPeril_ComMiddleDirGet(x);
    } else if (free == 6) {
        dir = -1;
    } else if (free == 3) {
        dir = 1;
    } else {
        dir = platformPeril_ComMiddleDirGet(x);
    }
    turn = platformPeril_ComTurnGet(obj);
    if (turn == 0) {
        if (platformPeril_CourseMap[z][x - dir] != 2) {
            return dir * 45.0f + 180.0 + turn;
        }
    } else if (((turn < 0) & (dir < 0)) || ((turn > 0) & (dir > 0))) {
        return (f32) turn + 180.0 + (f32) dir * 25.0;
    } else if ((turn < 0 && !(free & 1)) || (turn > 0 && !(free & 4))) {
        ang = (f32) turn + 180.0;
        ofs = (f32) dir * 25.0;
        ofs = -ofs;
        return ang + ofs;
    } else if (platformPeril_CourseMap[z][x - dir] != 2) {
        return dir * 45.0f + 180.0 + turn;
    }
    return (f32) dir * 25.0 + 180.0;
}

// Computer: direction on a platform.
f32 platformPeril_ComRunAngleGet(s32 obj) {
    return (180.0 - platformPeril_ComTurnGet(obj));
}

// Sorts the players by how far they are.
void platformPeril_RankUpdate(void) {
    s32 no[4] = { 0, 1, 2, 3 };
    s32 val[4];
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        val[i] = platformPeril_PlayerRows[i];
    }
    for (i = 0; i < 3; i++) {
        for (j = 2; j >= i; j--) {
            if (val[j] < val[j + 1]) {
                platformPeril_Swap((void *) &val[j], &val[j + 1]);
                platformPeril_Swap((void *) &no[j], &no[j + 1]);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        platformPeril_RankOrder[i] = no[i];
    }
}

// Computer: place in the race, counted up for each person and each player who is out.
s32 platformPeril_ComRankGet(s32 no) {
    s32 humanNum;
    s32 rank;
    s32 playersLeft;

    humanNum = 0;
    playersLeft = *(s32 *) &platformPeril_IsGoalReached[5];
    for (rank = 0; rank < 4; rank++) {
        humanNum += platformPeril_IsCom[rank] == 0;
    }
    for (rank = 0; rank < 4; rank++) {
        if (no == platformPeril_RankOrder[rank]) {
            break;
        }
    }
    for (no = 0; no < 4; no++) {
        rank += (playersLeft & platformPeril_PlayerBits[no]) == 0;
    }
    rank += humanNum;
    if (rank >= 4) {
        rank = 3;
    } else if (rank <= 0) {
        rank = 0;
    }
    return rank;
}

// Swaps two numbers.
void platformPeril_Swap(SwapItem *a, s32 *b) {
    s32 temp;

    temp = a->value;
    a->value = *b;
    *b = temp;
}

// What the map shows at the place of a player.
s32 platformPeril_TileGet(omObjData *obj) {
    s32 column;
    s32 layer;
    s32 row;

    platformPeril_TilePosGet(obj->trans.x, obj->trans.y, obj->trans.z, &column, (s32) &layer, (s32) &row);
    return platformPeril_CourseMap[row][column];
}

// Computer: chooses the stick and the jump. The players behind run faster.
void platformPeril_ComMain(omObjData *obj) {
    s32 jump = 0;
    s32 x = 0;
    s32 z = 0;
    s32 y = 0;
    s32 rates[4] = { 90, 93, 95, 100 };
    s32 pad;
    s32 no;
    s32 tile;
    s32 rate;
    typedef struct { f32 h[4]; } H;
    s32 i;

    pad = ((PlayerWork *) obj->data)->padNo;
    no = obj->work[0];
    if (obj->work[2] == 0) {
        platformPeril_TilePosGet(obj->trans.x, obj->trans.y, obj->trans.z, &x, (s32) &y, (s32) &z);
        platformPeril_PlayerRows[no] = z;
        tile = platformPeril_TileGet(obj);
        if (obj->trans.y == 50.0f) {
            platformPeril_ComJumpWait[no] = 0;
        }
        if (platformPeril_ComJumpWait[no] <= 0) {
            if (tile == 1) {
                jump = 0;
                platformPeril_ComButtons[no] = 0;
                platformPeril_ComAngles[no] = platformPeril_ComRunAngleGet((s32) obj);
            } else if (tile == 3) {
                platformPeril_ComButtons[no] = 0;
                jump = 0;
                obj->work[3] = 1;
                platformPeril_ComAngles[no] = platformPeril_ComJumpAngleGet(obj, &jump);
            } else if (tile != 0) {
                if (tile == 2) {
                    if ((x != 0 && platformPeril_CourseMap[z][0] == 3) || (x != 11 && platformPeril_CourseMap[z][11] == 3)) {
                        jump = 0;
                        platformPeril_ComButtons[no] = 0;
                        obj->work[3] = 1;
                        platformPeril_ComAngles[no] = platformPeril_ComJumpAngleGet(obj, &jump);
                    } else {
                        jump = 0;
                        platformPeril_ComButtons[no] = 0;
                        platformPeril_ComAngles[no] = platformPeril_ComRunAngleGet((s32) obj);
                    }
                } else {
                    platformPeril_ComButtons[no] = 0;
                    platformPeril_ComAngles[no] = 0.0f;
                }
            }
            for (i = 2; i >= 0; i--) {
                ((H *) platformPeril_ComAngleLog)[no].h[i + 1] = ((H *) platformPeril_ComAngleLog)[no].h[i];
            }
            platformPeril_ComAngleLog[no].unk_00 = platformPeril_ComAngles[no];
            if (platformPeril_ComIsSteady(no) == 0) {
                platformPeril_ComButtons[no] = 0;
                jump = 0;
            }
            if (jump == 1) {
                platformPeril_ComJumpWait[no] = 10;
                platformPeril_ComButtons[no] = 0x8000;
            } else {
                platformPeril_ComButtons[no] = 0;
            }
        }
        rate = rates[platformPeril_ComRankGet(no)];
        switch (platformPeril_ComLevels[no]) {
            case 0:
                rate = rate * 95 / 100;
                break;
            case 1:
                break;
            case 2:
                rate = rate * 105 / 100;
                break;
            case 3:
                rate = rate * 110 / 100;
                break;
        }
        if ((x == 0 && platformPeril_ComAngles[no] - 180.0 > 0.0) || (x == 11 && platformPeril_ComAngles[no] - 180.0 < 0.0)) {
            if (platformPeril_ComButtons[no] == 0x8000) {
                platformPeril_ComAngles[no] = 180.0f;
                platformPeril_ComButtons[no] = 0;
            }
        }
        if (platformPeril_ComAngles[no] != 0.0f) {
            ContStkX[pad] = sindf(platformPeril_ComAngles[no]) * 60.0f * rate / 100.0f;
            ContStkY[pad] = -(cosdf(platformPeril_ComAngles[no]) * 60.0f * rate / 100.0f);
        } else {
            ContStkX[pad] = 0;
            ContStkY[pad] = 0;
        }
        ContBtn[pad] = platformPeril_ComButtons[no];
        ContBtnTrg[pad] = platformPeril_ComButtons[no];
        platformPeril_ComJumpWait[no]--;
    }
}

// Column and row of the map for a place.
void platformPeril_TilePosGet(f32 x, f32 y, f32 z, s32 *column, s32 layer, s32 row) {
    s32 no;

    *column = (x + 600.0f) / 100.0f;
    *(s32 *) layer = y / 200.0f;
    *(s32 *) row = ((-z - 200.0f) / 100.0f) + 2.0f;
    no = *column;
    if (no < 0) {
        *column = 0;
        return;
    }
    if (no >= 0xC) {
        *column = 0xB;
    }
}

// Sets the stick for the step of the game and moves the player.
void platformPeril_PlayerControl(omObjData *obj) {
    PlayerWork *work;
    f32 angle;
    s32 pad;
    s32 isCom;
    s32 no;

    no = obj->work[0];
    isCom = obj->work[1];
    work = obj->data;
    pad = work->padNo;
    if (((platformPeril_State == 4) | (platformPeril_State == 9)) || (platformPeril_State == 10)) {
        platformPeril_IsCom[no] = isCom;
        if (isCom != 0) {
            platformPeril_ComMain(obj);
        }
        if (platformPeril_IsGoalReached[no] == 1) {
            if (platformPeril_Winner == -1) {
                platformPeril_Winner = no;
                platformPeril_GoalTimer = 0;
            }
            if (platformPeril_IsGoalReached[no] == 1) {
                ContStkX[pad] = 0;
                ContStkY[pad] = 0;
                ContBtn[pad] = 0;
                ContBtnTrg[pad] = 0;
                obj->work[2] = 1;
                if (platformPeril_PlayersLeft & platformPeril_PlayerBits[no]) {
                    platformPeril_PlayersLeft = ~platformPeril_PlayerBits[no] & platformPeril_PlayersLeft;
                }
            }
        }
        MgPlayerMain(obj);
        if (work->hitObjNo != -1) {
            platformPeril_DustAdd(obj->trans.x, obj->trans.y, obj->trans.z);
        }
    } else if (platformPeril_State == 2) {
        platformPeril_PlayerStart(obj);
        MgPlayerMain(obj);
    } else if (platformPeril_State == 5) {
        ContBtn[pad] = 0;
        ContBtnTrg[pad] = 0;
        if (no == platformPeril_Winner) {
            angle = platformPeril_GoalAngleGet(obj->trans.x) + 180.0;
            if (angle == 180.0) {
                platformPeril_IsGoalStickSet = 1;
            }
            ContStkX[pad] = sindf(angle) * 45.0f;
            ContStkY[pad] = -(cosdf(angle) * 45.0f);
        }
        MgPlayerMain(obj);
    } else if (platformPeril_State >= 6) {
        ContStkX[pad] = 0;
        ContStkY[pad] = 0;
        ContBtn[pad] = 0;
        ContBtnTrg[pad] = 0;
        if (no == platformPeril_Winner) {
            work->angle = 135.0f;
        }
        MgPlayerMain(obj);
    }
}

// Unused in the game: clears the stick and the buttons of a player.
void platformPeril_PadClear(omObjData *obj) {
    s8 pad;

    pad = ((PadWork *) obj->data)->padNo;
    ContStkX[pad] = 0;
    ContStkY[pad] = 0;
    ContBtnTrg[pad] = 0;
    ContBtn[pad] = 0;
    obj->rot.y = 180.0f;
}

// The players run and jump by themselves at the start.
void platformPeril_PlayerStart(omObjData *obj) {
    s32 pad;

    pad = ((PlayerWork *) obj->data)->padNo;
    platformPeril_RunTimer++;
    if (platformPeril_RunTimer >= 0xA1) {
        ContStkX[pad] = 0;
        ContStkY[pad] = 0;
        ContBtn[pad] = 0;
        ContBtnTrg[pad] = 0;
    } else if (platformPeril_RunTimer >= 0x79) {
        ContStkX[pad] = sindf(180.0f) * 60.0f;
        ContStkY[pad] = -(cosdf(180.0f) * 60.0f);
        ContBtn[pad] = 0x8000;
        ContBtnTrg[pad] = 0x8000;
    } else {
        ContStkX[pad] = sindf(180.0f) * 60.0f;
        ContStkY[pad] = -(cosdf(180.0f) * 60.0f);
        ContBtn[pad] = 0;
        ContBtnTrg[pad] = 0;
    }
}

// Runs the ranking and the dust.
void platformPeril_EffectMain(void) {
    if (platformPeril_State == 5) {
        platformPeril_GoalTimer++;
    }
    if (platformPeril_State == 4) {
        platformPeril_RankUpdate();
    }
    platformPeril_DustMain();
}

// Clears the state and loads the dust.
void platformPeril_WorkInit(void) {
    Dust *dust;
    s32 i;

    dust = platformPeril_Dusts;
    platformPeril_UnusedFile = DataRead(0x390016);
    platformPeril_UnusedAnim = SprAnimRead(platformPeril_UnusedFile);
    DataClose(platformPeril_UnusedFile);
    platformPeril_UnusedSprite = SprCreate(1, 0);
    SprAnimSet(platformPeril_UnusedSprite, 0, platformPeril_UnusedAnim, 0);
    SprPosSet(platformPeril_UnusedSprite, 0, 0xA0, 0x78);
    SprScaleSet(platformPeril_UnusedSprite, 0, 1.0f, 1.0f);
    HuSprAlphaSet(platformPeril_UnusedSprite, 0, 0x100);
    SprAttrSet(platformPeril_UnusedSprite, 0, 0x9000);
    HuSprAnmModeSet(platformPeril_UnusedSprite, 0, 0);
    platformPeril_BackgroundCreate();
    for (i = 0; i < 4; i++) {
        platformPeril_UnusedNumbers[i] = i;
        platformPeril_PlayerRows[i] = 0;
        platformPeril_ComJumpWait[i] = 0;
        platformPeril_ComAngleLog[i].unk_00 = 1.0f;
        platformPeril_ComAngleLog[i].unk_04 = 2.0f;
        platformPeril_ComAngleLog[i].unk_08 = 3.0f;
        platformPeril_ComAngleLog[i].unk_0C = 4.0f;
    }
    *(s32 *) &platformPeril_IsGoalReached[5] = platformPeril_PlayerBits[0] | platformPeril_PlayerBits[1] | platformPeril_PlayerBits[2] | platformPeril_PlayerBits[3];
    platformPeril_Winner = -1;
    for (i = 0; i < 0x10; i++) {
        dust->sprite = platformPeril_DustSpriteCreate(0x12000F, 0x289, 8);
        if (dust->sprite >= 0) {
            dust->model = HmfSprData[dust->sprite].model;
            Hu3DModelAttrChange(dust->model, 4, 4);
            HmfSprFrameSet(dust->sprite, 0);
            dust++;
        }
    }
}

// Loads a sprite for the dust.
s32 platformPeril_DustSpriteCreate(s32 file, s32 attr1, s32 attr2) {
    s16 sprite;

    sprite = ReadImgPackand(file, attr1, attr2);
    HmfModelObjAttrSet(HmfSprData[sprite].model, 0x70000000, 0x70000000);
    return sprite;
}

// Makes eight clouds of dust around a place.
void platformPeril_DustAdd(f32 x, f32 y, f32 z) {
    Dust *dust;
    s16 angle;
    u16 i;
    u16 num;

    dust = platformPeril_Dusts;
    angle = ((rand8() << 8) | rand8()) % 181;
    if (platformPeril_Winner == -1) {
        num = 8;
        for (i = 0; i < num; i++) {
            Hu3DModelAttrChange(dust->model, 4, 0);
            dust->angle = angle + (0x168 / num) * i;
            if (dust->angle >= 0x169) {
                dust->angle -= 0x168;
            } else if (dust->angle < 0) {
                dust->angle += 0x168;
            }
            dust->speed = 0x1C;
            dust->timer = 0xA;
            dust->isActive = 1;
            dust->x = x;
            dust->y = y;
            dust->z = z;
            Hu3DModelPosSet((dust++)->model, x, y, z);
        }
    }
}

// Moves the dust.
void platformPeril_DustMain(void) {
    Dust *dust;
    f32 rate;
    u16 i;

    dust = platformPeril_Dusts;
    if (platformPeril_Winner == -1) {
        for (i = 0; i < 0x10; i++, dust++) {
            if (dust->isActive == 1) {
                rate = dust->timer / 10.0f;
                dust->x += cosdf(dust->angle) * dust->speed;
                dust->y += (f32) (sindf(rate * 90.0f) * 1.5 * 20.0);
                dust->z += sindf(dust->angle) * dust->speed;
                Hu3DModelPosSet(dust->model, dust->x, dust->y, dust->z);
                Hu3DModelScaleSet(dust->model, 2.0f, 2.0f, 2.0f);
                if (rate > 0.5) {
                    HmfSprAlphaSet(dust->sprite, 0xFF);
                } else {
                    HmfSprAlphaSet(dust->sprite, 128.0f - (rate * 128.0f));
                }
                if (dust->timer-- <= 0) {
                    Hu3DModelAttrChange(dust->model, 4, 4);
                    dust->unk_14 = 0;
                    dust->unk_12 = 0;
                    dust->isActive = 0;
                    dust->timer = 0;
                    dust->speed = 0;
                    dust->angle = 0;
                }
            }
        }
    } else {
        for (i = 0; i < 0x10; i++, dust++) {
            Hu3DModelAttrChange(dust->model, 4, 4);
            dust->unk_14 = 0;
            dust->unk_12 = 0;
            dust->isActive = 0;
            dust->timer = 0;
            dust->speed = 0;
            dust->angle = 0;
        }
    }
}

// Has no code in it.
void platformPeril_DoNothing1(void) {
}

// Unused in the game: has no code in it.
void platformPeril_DoNothing2(void) {
}

// Adds up the heights of the keys and does nothing with the sum.
void platformPeril_IntroCameraInit(void) {
    s32 i;
    f32 sum;

    sum = 0.0f;
    platformPeril_UnusedCameraKey = platformPeril_IntroCameraKeys;
    platformPeril_UnusedCameraKeyNo = 0;
    i = 0;
    while (platformPeril_IntroCameraKeys[i].y > 0.0f) {
        sum += platformPeril_IntroCameraKeys[i].y;
        i++;
    }
}

// Moves the camera at the start; some keys start the message or the music.
s32 platformPeril_IntroCameraMain(void) {
    CameraPlace camera;
    CameraKey *key;
    s16 isDone;

    platformPeril_CameraKeyBlend(platformPeril_IntroCameraRate, platformPeril_IntroCameraKey, &camera);
    CZoom = camera.zoom;
    CRot.x = camera.rotX;
    CRot.y = camera.rotY;
    CRot.z = camera.rotZ;
    Center.x = camera.x;
    Center.y = camera.y;
    Center.z = camera.z;
    platformPeril_IntroCameraRate += 1.0f / platformPeril_IntroCameraKey->time;
    switch (platformPeril_IntroCameraKey->event) {
    case 1:
        if (platformPeril_IsStartMesShown == 0) {
            GMesCreate(0);
            platformPeril_IsStartMesShown++;
        }
        break;
    case 2:
        if (platformPeril_IsMusicStarted == 0) {
            PlayMusic(0x23);
            platformPeril_IsMusicStarted++;
        }
        break;
    }
    isDone = 0;
    if (platformPeril_IntroCameraRate >= 1.0f) {
        platformPeril_IntroCameraRate = 0.0f;
        key = platformPeril_IntroCameraKey;
        platformPeril_IntroCameraKey = key + 1;
        platformPeril_IntroCameraKeyNo++;
        if (!(key[2].zoom <= 0.0f)) {
            return 0;
        }
        platformPeril_IntroCameraKey = platformPeril_IntroCameraKeys;
        platformPeril_IntroCameraKeyNo = 0;
        isDone = 1;
        /* Duplicate return node #12. Try simplifying control flow for better match */
        return isDone;
    } else {
        return isDone;
    }
}

// Sets the way of the camera from here to the winner.
void platformPeril_GoalCameraInit(PlayerPos *player) {
    platformPeril_GoalCameraKeys[0].x = Center.x;
    platformPeril_GoalCameraKeys[0].y = Center.y;
    platformPeril_GoalCameraKeys[0].z = Center.z;
    platformPeril_GoalCameraKeys[0].rotX = CRot.x;
    platformPeril_GoalCameraKeys[0].rotY = CRot.y;
    platformPeril_GoalCameraKeys[0].rotZ = CRot.z;
    platformPeril_GoalCameraKeys[0].zoom = CZoom;
    platformPeril_GoalCameraKeys[1].zoom = 500.0f;
    platformPeril_GoalCameraKeys[1].x = player->x;
    platformPeril_GoalCameraKeys[1].y = player->y + 60.0f;
    platformPeril_GoalCameraKeys[1].z = player->z;
    platformPeril_GoalCameraKeys[1].rotX = 360.0f;
    platformPeril_GoalCameraKeys[1].rotY = 135.0f;
    platformPeril_GoalCameraKeys[1].rotZ = 0.0f;
    platformPeril_GoalCameraKeys[1].time = 3.0f;
}

// Moves the camera to the winner. Returns 1 when it has arrived.
s32 platformPeril_GoalCameraMain(void) {
    GoalCameraKey *key;
    f32 rest;

    key = platformPeril_GoalCameraKey;
    rest = 1.0f - platformPeril_GoalCameraRate;
    CZoom = (rest * key->zoom) + (key[1].zoom * platformPeril_GoalCameraRate);
    CRot.x = (rest * key->rotX) + (key[1].rotX * platformPeril_GoalCameraRate);
    CRot.y = (rest * key->rotY) + (key[1].rotY * platformPeril_GoalCameraRate);
    CRot.z = (rest * key->rotZ) + (key[1].rotZ * platformPeril_GoalCameraRate);
    Center.x = (rest * key->x) + (key[1].x * platformPeril_GoalCameraRate);
    Center.y = (rest * key->y) + (key[1].y * platformPeril_GoalCameraRate);
    Center.z = (rest * key->z) + (key[1].z * platformPeril_GoalCameraRate);
    platformPeril_GoalCameraRate = (1.0f / key->time) + platformPeril_GoalCameraRate;
    if (platformPeril_GoalCameraRate >= 1.0f) {
        platformPeril_GoalCameraRate = 0.0f;
        platformPeril_GoalCameraKey = key + 1;
        platformPeril_GoalCameraKeyNo++;
        if (key[2].zoom <= 0.0f) {
            platformPeril_GoalCameraKey = platformPeril_GoalCameraKeys;
            platformPeril_GoalCameraKeyNo = 0;
            return 1;
        }
    }
    return 0;
}

// Has no code in it.
void platformPeril_DoNothing3(void) {
}
