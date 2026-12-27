// Crazy Cutter, a minigame for four players: each one cuts along the line on a paper with a drill, within 30 seconds.
// The points on the line that were cut give the score. Everybody with 80 or more who came all the way round gets 10 coins, and the picture flies out
// of the paper.
// Mario Party 2 has it as ovl_23_CrazyCutters.
#include "CrazyCutter.h"

f32 crazyCutter_PaperPosX[] = { -690.0f, 140.0f, -690.0f, 140.0f };
f32 crazyCutter_PaperPosZ[] = { -530.0f, -530.0f, 95.0f, 95.0f };
s8 crazyCutter_CutMask[] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 0, 0 }; // the 3 x 3 points that one step cuts
s8 crazyCutter_PixelMask[] = { -1, 0, 0, 0 };
s32 crazyCutter_MotionDirs[] = { 1, 2, 6, 3, 4, 5 }; // by character
s32 crazyCutter_ModelFiles[] = { 159, 159, 159, 159, 159, 159 };
s32 crazyCutter_WaitMotions[6] = { 0 };
s32 crazyCutter_WinMotions1[] = { 15, 15, 15, 15, 15, 15 };
s32 crazyCutter_WinMotions2[] = { 56, 56, 56, 56, 56, 56 };
s32 crazyCutter_LoseMotions1[] = { 16, 16, 16, 16, 16, 16 };
s32 crazyCutter_LoseMotions2[] = { 60, 60, 60, 60, 60, 60 };
s32 crazyCutter_JumpMotions[] = { 5, 5, 5, 5, 5, 5 };
s32 crazyCutter_FallMotions[] = { 98, 98, 98, 98 };
s32 crazyCutter_FallMotions2[] = { 98, 98 }; // the last two entries of FallMotions

s32 crazyCutter_Path1[] = { // way of a computer player, x and y; -3: the start, -2: again from the front, -1: end
    46, 27, 51, 30, 45, 36, 38, 40, 26, 40, 20, 38, 14, 31, 18, 27, 19, 21, 24, 12, 29, 10, 32, 9, 40, 13, -3,
    -3, -2, -2, -1,
};

s32 crazyCutter_Path2[] = {
    47, 21, 47, 24, 43, 28, 38, 28, 40, 39, 39, 41, 35, 41, 35, 39, 31, 37, 28, 39, 28, 41, 25, 41, 23, 40, 25,
    28, 20, 28, 16, 24, 16, 18, 21, 13, 23, 11, 32, 9, 41, 11, -3, -3, -2, -2, -1,
};

s32 crazyCutter_Path3[] = {
    44, 25, 44, 33, 40, 39, 34, 42, 28, 42, 21, 38, 18, 33, 18, 24, 28, 10, 31, 9, 34, 10, -3, -3, -2, -2, -1,
};

s32 crazyCutter_TimeLimit[] = { 7, 6, 10 }; // seconds left from which on coming back to the start ends the cutting, by picture
s16 crazyCutter_ScorePos[] = { 56, 90, 216, 90, 56, 210, 216, 210 };

u16 D_800FCFB8_CrazyCutter[] = {
    0x0000, 0x029E, 0x0000, 0x029E, 0x0000, 0x023A, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x000F,
    0xFFFF, 0xFFFF, 0xF000, 0x00FF, 0xFFFF, 0xFFFF, 0xFF00, 0x0FFF, 0xFFFF, 0xFFFF, 0xFFF0, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x0FFF, 0xFFFF, 0xFFFF, 0xFFF0, 0x00FF, 0xFFFF, 0xFFFF,
    0xFF00, 0x000F, 0xFFFF, 0xFFFF, 0xF000,
};

// Starts the minigame. Button A, B or 4 of player 1 picks the picture.
void crazyCutter_OvlEntry(void) {
    s32 i;

    Hu3DAnimInit(0x14);
    HmfSprInit(0x42);
    omInitObjMan(0x28, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    crazyCutter_IsPlayerInitDone = 0;
    crazyCutter_Shake = 0;
    crazyCutter_CameraSet(7000.0f, 270.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    omMakeGroup(4, 4);
    omAddObj(0xA, 0, 0, -1, crazyCutter_StopCheck);
    crazyCutter_Picture = rand8() % 3;
    if (ContBtn[0] & 0x8000) {
        crazyCutter_Picture = 0;
    }
    if (ContBtn[0] & 0x4000) {
        crazyCutter_Picture = 1;
    }
    if (ContBtn[0] & 4) {
        crazyCutter_Picture = 2;
    }
    crazyCutter_CutSpeed = 2.0f;
    crazyCutter_IsPlaying = 0;
    crazyCutter_OuterFile = -1;
    crazyCutter_PieceFile = -1;
    crazyCutter_InnerFile = -1;
    crazyCutter_Timer = 0x47;
    omAddObj(0xC, 0, 0, -1, crazyCutter_PlayerCreate);
    crazyCutter_PlayerInitTimer = 1;
    Hu3DBGColorSet(0, 0, 0);
    crazyCutter_DigitsLoad();
    for (i = 0; i < 4; i++) {
        s32 k = i * 2;

        crazyCutter_ScoreNo[i] = crazyCutter_ScoreInit(crazyCutter_ScorePos[k], crazyCutter_ScorePos[k + 1]);
        crazyCutter_ScoreHide(crazyCutter_ScoreNo[i]);
    }
    crazyCutter_IsScoreShown = 0;
    crazyCutter_TimeLeft = 0x1E;
    crazyCutter_IsIsland = _CheckFlag(FLAG_ISLAND);
}

// Shows "start".
void crazyCutter_StartShow(omObjData* obj) {
    crazyCutter_Timer--;
    if (crazyCutter_Timer == 0) {
        crazyCutter_Timer = 20;
        GMesCreate(0);
        obj->func_ptr = &crazyCutter_GameStart;
    }
}

// Starts the clock after the text.
void crazyCutter_GameStart(omObjData* obj) {
    if (GMesStatAllGet() == 0 || GMesStatAllGet() & 2) {
        crazyCutter_Timer--;
        if (crazyCutter_Timer == 0) {
            crazyCutter_IsPlaying = 1;
            crazyCutter_TimeStart();
            obj->func_ptr = &crazyCutter_TimeMain;
        }
    }
}

// Sets up the camera.
void crazyCutter_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    Hu3DCamSetPerspective(0, 10.0f, gCameraList->near, gCameraList->far);
}

// Makes the players and the papers, then fades in.
void crazyCutter_PlayerCreate(Object* obj) {
    crazyCutter_PlayerInitTimer--;
    if (crazyCutter_PlayerInitTimer == 0) {
        crazyCutter_IsPlayerInitDone = 1;
        omAddObj(4, 10, 10, 4, &crazyCutter_Player1Init);
        omAddObj(4, 10, 10, 4, &crazyCutter_Player2Init);
        omAddObj(4, 10, 10, 4, &crazyCutter_Player3Init);
        omAddObj(4, 10, 10, 4, &crazyCutter_Player4Init);
        omAddObj(0, 0, 0, -1, &crazyCutter_StartShow);
        omAddObj(2, 1, 1, -1, &crazyCutter_PaperInit);
        SetFadeInTypeAndTime(0, 16);
        omDelObj(obj);
    }
}

// Makes the background and the four papers.
void crazyCutter_PaperInit(omObjData *obj) {
    s32 files[3] = { 9, 10, 11 };
    Vec3f *work;
    void *data;
    s8 sprite;
    u16 model;
    s32 n;
    s32 i;
    s32 j;

    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    sprite = InitSprite(0x1F0019);
    n = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            crazyCutter_BackSprite[n] = InitEspriteSlot(sprite, 0, 1);
            ((void (*)(u16, u16)) espAttrSet)(crazyCutter_BackSprite[n], 0x4008);
            ((s32 *) crazyCutter_BackX)[n] = (j * 32) + 16;
            ((s32 *) crazyCutter_BackY)[n] = (i * 32) + 16;
            ((void (*)(u16, s16, s16)) SetBasicSpritePos)(crazyCutter_BackSprite[n], ((s32 *) crazyCutter_BackX)[n], ((s32 *) crazyCutter_BackY)[n]);
            ((void (*)(u16)) ShowBasicSprite)(crazyCutter_BackSprite[n]);
            SetBasicSpriteSize(crazyCutter_BackSprite[n], 1.0f, 1.0f);
            n++;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            crazyCutter_PaperAnim[(i * 2) + j] = InitSprite(files[crazyCutter_Picture] | 0x1F0000);
            (crazyCutter_PaperSprite)[(i * 2) + j] = InitEspriteSlot(crazyCutter_PaperAnim[(i * 2) + j], 0, 1);
            ((void (*)(u16, u16)) espAttrSet)((crazyCutter_PaperSprite)[(i * 2) + j], 0x4008);
            ((s32 *) crazyCutter_PaperX)[(i * 2) + j] = (j * 160) + 80;
            ((s32 *) crazyCutter_PaperY)[(i * 2) + j] = (i * 120) + 60;
            ((void (*)(u16, s16, s16)) SetBasicSpritePos)((crazyCutter_PaperSprite)[(i * 2) + j], ((s32 *) crazyCutter_PaperX)[(i * 2) + j], ((s32 *) crazyCutter_PaperY)[(i * 2) + j]);
            ((void (*)(u16)) ShowBasicSprite)((crazyCutter_PaperSprite)[(i * 2) + j]);
            SetBasicSpriteSize((crazyCutter_PaperSprite)[(i * 2) + j], 1.0f, 1.0f);
        }
    }
    work = HuMemAllocTag(0xC, 0x7918);
    obj->data = work;
    obj->model[0] = LoadFormFile(0x1F0006, 0x689);
    model = obj->model[0];
    work->x = 0.0f;
    work->y = 0.0f;
    work->z = 0.0f;
    omSetTra(obj, work->x, work->y, work->z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    data = DataRead(0x1F000F);
    HmfAnimCreate(HmfModelData[model].hmf, data, 0, (s8 *) "16mt013_DEF");
    Hu3DModelRemakeStatic(model);
    Hu3DModelDynamicFree(model);
    HuMemDirectFree(data);
    obj->func_ptr = crazyCutter_PaperShake;
}

// Shakes the picture before the papers open.
void crazyCutter_PaperShake(omObjData *obj) {
    Vec3f *pos;
    s32 i;

    pos = obj->data;
    if ((crazyCutter_Shake > 0) && (crazyCutter_Shake < 3)) {
        if (crazyCutter_ShakeTimer & 1) {
            for (i = 0; i < 0x50; i++) {
                SetBasicSpritePos((u16) (crazyCutter_BackSprite)[i], (crazyCutter_BackX + i)->low, (crazyCutter_BackY + i)->low + crazyCutter_Shake);
            }
            for (i = 0; i < 4; i++) {
                SetBasicSpritePos((u16) (crazyCutter_PaperSprite)[i], ((WordHalves *) crazyCutter_PaperX)[i].low, ((WordHalves *) crazyCutter_PaperY)[i].low + crazyCutter_Shake);
            }
            omSetTra(obj, pos->x, pos->y, (crazyCutter_Shake * 5.0f) + pos->z);
        } else {
            for (i = 0; i < 0x50; i++) {
                SetBasicSpritePos((u16) (crazyCutter_BackSprite)[i], (crazyCutter_BackX + i)->low, (crazyCutter_BackY + i)->low);
            }
            for (i = 0; i < 4; i++) {
                SetBasicSpritePos((u16) (crazyCutter_PaperSprite)[i], ((WordHalves *) crazyCutter_PaperX)[i].low, ((WordHalves *) crazyCutter_PaperY)[i].low);
            }
            omSetTra(obj, pos->x, pos->y, pos->z);
        }
    }
    if (crazyCutter_Shake == 3) {
        HuAudFXStop(crazyCutter_ShakeSound);
        omAddObj(0xC, 0, 0, -1, crazyCutter_ResultWait);
        crazyCutter_Timer = 0;
        omDelObj(obj);
    }
}

// Plays the music and the motions of the result, then leaves.
void crazyCutter_ResultWait(omObjData *obj) {
    s32 i;

    if (crazyCutter_IsIsland != 0) {
        obj->func_ptr = crazyCutter_FadeOutStart;
        return;
    }
    crazyCutter_Timer++;
    if (crazyCutter_WinnerNum == 4) {
        if (crazyCutter_Timer == 0xF) {
            PlayMusic(0x37);
        }
        if (crazyCutter_Timer == 0x37) {
            for (i = 0; i < 4; i++) {
                crazyCutter_PlayerFlagSet(i, 2, 1);
            }
        }
        if (crazyCutter_Timer == 0x5A) {
            obj->func_ptr = crazyCutter_FadeOutStart;
        }
    } else if (crazyCutter_WinnerNum == 0) {
        if (crazyCutter_Timer == 1) {
            PlayMusic(0x34);
            for (i = 0; i < 4; i++) {
                crazyCutter_PlayerFlagSet(i, 4, 1);
            }
        }
        if (crazyCutter_Timer == 0x5A) {
            obj->func_ptr = crazyCutter_FadeOutStart;
        }
    } else {
        if (crazyCutter_Timer == 0xF) {
            PlayMusic(0x3C);
        }
        if (crazyCutter_Timer == 0x37) {
            for (i = 0; i < 4; i++) {
                if (crazyCutter_PlayerFlagGet(i, 0x10000) != 0) {
                    crazyCutter_PlayerFlagSet(i, 2, 1);
                } else {
                    crazyCutter_PlayerFlagSet(i, 4, 1);
                }
            }
        }
        if (crazyCutter_Timer == 0x50) {
            obj->func_ptr = crazyCutter_FadeOutStart;
        }
    }
}

// Sets up a player and the way of a computer player. The better the computer player, the smaller its mistakes.
void crazyCutter_PlayerInit(omObjData *obj, s32 playerNo) {
    s32 xs[30];
    s32 ys[30];
    s32 anim[6] = { 84, 84, 84, 84, 84, 84 };
    Vec pos;
    s32 chance[4] = { 10, 7, 4, 1 };
    s32 range[4] = { 4, 3, 2, 1 };
    s16 from[4];
    s16 to[4];
    CutterInitWork *work;
    void *data;
    s32 base;
    s32 x;
    s32 file;
    s32 i;
    s32 n;
    s32 dx;
    s32 dy;
    s32 done;
    f32 a;
    f32 b;
    f32 turn;
    f32 turnBack;
    s16 model;
    u16 modelNo;

    if (crazyCutter_IsPlayerInitDone != 0) {
        crazyCutter_PlayerObjs[playerNo] = obj;
        obj->data = HuMemAllocTag(0x51C, 0x7918);
        for (n = 0; n < 4; n++) {
            obj->work[n] = 0;
        }
        work = obj->data;
        work->posX = 620.0f;
        work->posY = 0.0f;
        work->posZ = 150.0f;
        work->rotX = 290.0f;
        work->rotY = 0.0f;
        work->rotZ = 0.0f;
        work->velX = 0;
        work->angle = 0;
        work->unk_28 = 0;
        work->unk_3F8 = -1;
        work->unk_3FC = -1;
        work->playerNo = playerNo;
        work->offsetZ = 0;
        work->rumbleTimer = 1;
        for (n = 0; n < 60; n++) {
            work->trailX[n] = 0;
            work->trailY[n] = 0;
            work->cutX[n] = 0;
            work->cutY[n] = 0;
        }
        work->cutNum = 0;
        crazyCutter_PlayerFlags[playerNo] = 0;
        crazyCutter_HitNum[playerNo] = 0;
        crazyCutter_MissNum[playerNo] = 0;
        work->motion = 0;
        if (!(GwPlayer[playerNo].flags & 1)) {
            work->level = 1;
        } else {
            switch (GwPlayer[playerNo].cpu_difficulty) {
            case 0:
                work->level = 0;
                break;
            case 1:
                work->level = 1;
                break;
            case 2:
                work->level = 2;
                break;
            case 3:
                work->level = 3;
                break;
            }
        }
        work->prevX = 0;
        work->prevZ = 0;
        work->unk_400 = 0;
        crazyCutter_LineNum[playerNo] = crazyCutter_LinePointCount(playerNo);
        work->startX = work->posX;
        work->startZ = work->posZ;
        do {
            work->startX -= 1.0f;
            pos.x = crazyCutter_PaperPosX[playerNo] + work->startX - 8.0f;
            pos.y = work->posY + 10.0f;
            pos.z = crazyCutter_PaperPosZ[playerNo] + work->posZ - 8.0f;
            crazyCutter_PaperPointGet(&pos, from, playerNo);
            x = from[0];
        } while ((&crazyCutter_LineMask[playerNo][from[1] * crazyCutter_LineWidth])[x] == 0);
        work->startX -= 15.0f;
        if (crazyCutter_Picture == 1) {
            work->startX -= 15.0f;
        }
        file = crazyCutter_ModelFiles[(s8) GwPlayer[playerNo].character];
        base = crazyCutter_MotionDirs[(s8) GwPlayer[playerNo].character] << 16;
        obj->model[0] = LoadFormFile(base | file, 0x699);
        omSetTra(obj, crazyCutter_PaperPosX[playerNo] + work->posX, work->posY, crazyCutter_PaperPosZ[playerNo] + work->posZ + -4.0f);
        omSetRot(obj, work->rotX, work->rotY, work->rotZ);
        Hu3DModelPosSet(obj->model[0], work->posX, work->posY, work->posZ);
        file = anim[playerNo];
        MotionRead(obj, 1, base | file);
        file = crazyCutter_WaitMotions[playerNo];
        MotionRead(obj, 0, base | file);
        if (rand8() & 1) {
            file = crazyCutter_WinMotions1[playerNo];
        } else {
            file = crazyCutter_WinMotions2[playerNo];
        }
        MotionRead(obj, 2, base | file);
        if (rand8() & 1) {
            file = crazyCutter_LoseMotions1[playerNo];
        } else {
            file = crazyCutter_LoseMotions2[playerNo];
        }
        MotionRead(obj, 3, base | file);
        file = crazyCutter_JumpMotions[playerNo];
        MotionRead(obj, 4, base | file);
        file = crazyCutter_FallMotions[playerNo];
        MotionRead(obj, 5, base | file);
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        obj->model[1] = LoadFormFile(0x1F0000, 0x689);
        model = obj->model[1];
        modelNo = model;
        Hu3DModelPosSet(model, crazyCutter_PaperPosX[playerNo] + work->startX, work->posY + 30.0f, crazyCutter_PaperPosZ[playerNo] + work->startZ - 10.0f);
        Hu3DModelRotSet(obj->model[1], work->rotX, work->rotY, work->rotZ);
        Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
        data = DataRead(0x1F0008);
        work->texAnim0 = HmfAnimCreate(HmfModelData[modelNo].hmf, data, 0, (s8 *) "16mt000_DEF");
        Hu3DModelRemakeStatic(model);
        Hu3DModelDynamicFree(model);
        HuMemDirectFree(data);
        HmfAnimFlagSet(work->texAnim0, 1, 1);
        obj->model[2] = LoadFormFile(0x1F0000, 0x68D);
        model = obj->model[2];
        modelNo = model;
        Hu3DModelPosSet(model, crazyCutter_PaperPosX[playerNo] + work->startX, work->posY + 20.0f, crazyCutter_PaperPosZ[playerNo] + work->startZ + 10.0f);
        Hu3DModelRotSet(obj->model[2], work->rotX, work->rotY, work->rotZ);
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
        data = DataRead(0x1F0007);
        work->texAnim1 = HmfAnimCreate(HmfModelData[modelNo].hmf, data, 0, (s8 *) "16mt000_DEF");
        Hu3DModelRemakeStatic(model);
        Hu3DModelDynamicFree(model);
        HuMemDirectFree(data);
        HmfAnimFlagSet(work->texAnim1, 1, 1);
        work->moved = 0;
        work->pathNo = 0;
        n = 0;
        switch (crazyCutter_Picture) {
        case 0:
            crazyCutter_Path = crazyCutter_Path1;
            crazyCutter_MiddlePoint = 6;
            break;
        case 1:
            crazyCutter_Path = crazyCutter_Path2;
            crazyCutter_MiddlePoint = 6;
            break;
        case 2:
            crazyCutter_Path = crazyCutter_Path3;
            crazyCutter_MiddlePoint = 8;
            break;
        }
        dx = 0;
        dy = 0;
        while (*crazyCutter_Path != -1) {
            xs[n] = *crazyCutter_Path++;
            ys[n] = *crazyCutter_Path++;
            if (xs[n] > 0 && (GwPlayer[playerNo].flags & 1)) {
                done = 0;
                do {
                    if ((rand8() & 0x1F) < chance[work->level]) {
                        if (((crazyCutter_Picture == 1) & (n >= 4)) && n < 13) {
                            dx = (rand8() % 3) - 1;
                            dy = (rand8() % 3) - 1;
                        } else {
                            dx = rand8() % (8 - work->level * 2) - range[work->level];
                            dy = rand8() % (8 - work->level * 2) - range[work->level];
                        }
                        xs[n] += dx;
                        ys[n] += dy;
                        if (xs[n] < 10) {
                            xs[n] = 10;
                        }
                        if (xs[n] > 52) {
                            xs[n] = 52;
                        }
                        if (ys[n] < 8) {
                            ys[n] = 8;
                        }
                        if (ys[n] > 44) {
                            ys[n] = 44;
                        }
                    }
                    if (n > 0) {
                        if (xs[n] < xs[n - 1] - 1 || xs[n] > xs[n - 1] + 1 || ys[n] < ys[n - 1] - 1 || ys[n] > ys[n - 1] + 1) {
                            if (n == 1) {
                                a = 5.0f;
                            } else {
                                from[0] = xs[n - 2];
                                from[1] = ys[n - 2];
                                to[0] = xs[n - 1];
                                to[1] = ys[n - 1];
                                a = crazyCutter_PointAngleGet(from, to, 0);
                            }
                            from[0] = xs[n - 1];
                            from[1] = ys[n - 1];
                            to[0] = xs[n] + dx;
                            to[1] = ys[n] + dy;
                            b = crazyCutter_PointAngleGet(from, to, 0);
                            turn = a - b;
                            while (turn < 0.0f) {
                                turn += 360.0f;
                            }
                            while (turn > 360.0f) {
                                turn -= 360.0f;
                            }
                            turnBack = b - a;
                            while (turnBack < 0.0f) {
                                turnBack += 360.0f;
                            }
                            while (turnBack > 360.0f) {
                                turnBack -= 360.0f;
                            }
                            if (turnBack < turn) {
                                turn = turnBack;
                            }
                            if (turn <= 160.0f) {
                                done++;
                            }
                        }
                    } else {
                        done++;
                    }
                } while (done == 0);
            }
            n++;
        }
        crazyCutter_Path -= 2;
        xs[n] = *crazyCutter_Path;
        ys[n] = *crazyCutter_Path;
        if (rand8() & 1) {
            for (i = 0; i < n; i++) {
                work->pathX[i] = xs[i];
                work->pathY[i] = ys[i];
            }
        } else {
            for (i = 0; i < n - 1; i++) {
                work->pathX[i] = xs[n - i - 2];
                work->pathY[i] = ys[n - i - 2];
            }
            work->pathX[n - 1] = xs[n - 1];
            work->pathY[n - 1] = ys[n - 1];
        }
        crazyCutter_PlayerFlagSet(work->playerNo, 0x400, 1);
        work->timer = 1;
        crazyCutter_PieceCreate(obj, playerNo);
        obj->func_ptr = crazyCutter_PlayerJump;
    }
}

// A player jumps to the start of the line.
void crazyCutter_PlayerJump(omObjData *obj) {
    s16 point[2];
    s16 next[2];
    Vec vec;
    CutterWork *work;
    f32 velZ;
    f32 startX;
    s32 timer;
    s32 playerNo;
    s32 landPlayerNo;
    s32 i;

    work = obj->data;
    if (crazyCutter_PlayerFlagGet(work->playerNo, 0x400) != 0) {
        timer = work->timer - 1;
        work->timer = timer;
        if (timer == 0) {
            Hu3DMotionCopy(obj->model[0], obj->motion[4]);
            crazyCutter_PlayerFlagSet(work->playerNo, 0x400, 0);
            crazyCutter_PlayerFlagSet(work->playerNo, 0x200, 1);
            work->velZ = -7.0f;
            work->timer = 0x14;
            work->velX = ((work->startX - work->pos.x) / 30.0f);
            work->rot.z = 90.0f;
            omSetRot(obj, work->rot.x, work->rot.y, 90.0f);
            work->motion = 4;
            crazyCutter_Music = PlayMusic(0x1D);
        }
    }
    if (crazyCutter_PlayerFlagGet(work->playerNo, 0x200) != 0) {
        work->pos.x = work->pos.x + work->velX;
        work->pos.z = work->pos.z + work->velZ;
        work->timer = work->timer - 1;
        playerNo = work->playerNo;
        omSetTra(obj, crazyCutter_PaperPosX[playerNo] + work->pos.x, work->pos.y, crazyCutter_PaperPosZ[playerNo] + work->pos.z + -4.0f);
        velZ = work->velZ + 0.49f;
        work->velZ = velZ;
        if ((velZ >= 0.0f) && (work->motion == 4)) {
            Hu3DMotionCopy(obj->model[0], obj->motion[5]);
            work->motion = 5;
        }
        startX = work->startX;
        if (work->pos.x <= (startX + 40.0f)) {
            work->pos.x = startX;
            work->pos.z = work->startZ;
            work->rot.z = 0.0f;
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            landPlayerNo = work->playerNo;
            omSetTra(obj, crazyCutter_PaperPosX[landPlayerNo] + work->pos.x, work->pos.y, crazyCutter_PaperPosZ[landPlayerNo] + work->pos.z + -4.0f);
            omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
            crazyCutter_PlayerFlagSet(work->playerNo, 0x200, 0);
            HmfAnimFlagSet(work->texAnim[0], 1, 0);
            Hu3DModelAttrChange(obj->model[2], 4, 0);
            HmfAnimFlagSet(work->texAnim[1], 1, 0);
            HmfAnimFlagSet(work->texAnim[1], 2, 0);
            vec.x = (crazyCutter_PaperPosX[work->playerNo] + work->pos.x) - 8.0f;
            vec.y = work->pos.y + 10.0f;
            vec.z = (crazyCutter_PaperPosZ[work->playerNo] + work->pos.z) - 8.0f;
            crazyCutter_PaperPointGet(&vec, point, work->playerNo);
            i = 0;
            while (1) {
                if (work->pathX[i] == -3) {
                    break;
                }
                i++;
            }
            work->pathX[i] = point[0] + 1;
            work->pathY[i] = point[1];
            crazyCutter_StartPoint = i;
            if (GwPlayer[work->playerNo].flags & 1) {
                next[0] = work->pathX[work->pathNo];
                next[1] = work->pathY[work->pathNo];
                work->angle = crazyCutter_PointAngleGet(point, next, 0);
            }
            obj->func_ptr = crazyCutter_PlayerCut;
            if (work->playerNo == 0) {
                crazyCutter_CutSound = PlaySound(0x234);
            }
        }
    }
}

// A player cuts.
void crazyCutter_PlayerCut(omObjData *obj) {
    Vec pos;
    s16 point[2];
    Vec2f screenPos;
    CutterWork *work;
    f32 push;
    f32 angle;
    f32 dx;
    f32 dz;
    s32 erased;
    s32 i;
    s32 x;
    s32 y;
    s16 group;
    s8 port;
    s8 stickX;
    s8 stickY;

    work = obj->data;
    omSetTra(obj, crazyCutter_PaperPosX[work->playerNo] + work->pos.x, work->pos.y, crazyCutter_PaperPosZ[work->playerNo] + work->pos.z + work->offsetZ + -4.0f);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelPosSet(obj->model[1], crazyCutter_PaperPosX[work->playerNo] + work->pos.x, work->pos.y + 30.0f, crazyCutter_PaperPosZ[work->playerNo] + work->pos.z + work->offsetZ - 10.0f);
    Hu3DModelRotSet(obj->model[1], work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelPosSet(obj->model[2], crazyCutter_PaperPosX[work->playerNo] + work->pos.x, work->pos.y + 20.0f, crazyCutter_PaperPosZ[work->playerNo] + work->pos.z + work->offsetZ - 12.0f);
    Hu3DModelRotSet(obj->model[2], work->rot.x, work->rot.y, work->rot.z);
    pos.x = crazyCutter_PaperPosX[work->playerNo] + work->pos.x - 8.0f;
    pos.y = work->pos.y + 10.0f;
    pos.z = crazyCutter_PaperPosZ[work->playerNo] + work->pos.z - 8.0f;
    Convert3DTo2D(0, &pos, &screenPos);
    point[0] = screenPos.x;
    point[1] = screenPos.y;
    if (work->playerNo & 1) {
        point[0] -= 160;
    }
    if (work->playerNo / 2 != 0) {
        point[1] -= 120;
    }
    group = crazyCutter_SpriteGroupGet(crazyCutter_PaperSprite[work->playerNo]);
    erased = crazyCutter_MaskErase(group, 0, point[0], point[1], 3, 3, crazyCutter_CutMask);
    if (work->moved != 0 && (erased == 0 || crazyCutter_PointCheck(group, 0, point[0], point[1]) == 0) && crazyCutter_PointVisitedCheck(work, (CutterPoint *) point) == 0) {
        if (GwPlayer[work->playerNo].flags & 1) {
            if (crazyCutter_TimeLeft < crazyCutter_TimeLimit[crazyCutter_Picture]) {
                crazyCutter_PlayerFlagSet(work->playerNo, 1, 1);
            }
            for (i = 0; i < 30; i++) {
                if (point[0] >= work->cutX[i] - 10 && point[0] <= work->cutX[i] + 10 && point[1] >= work->cutY[i] - 10 && point[1] <= work->cutY[i] + 10) {
                    crazyCutter_PlayerFlagSet(work->playerNo, 1, 1);
                    crazyCutter_PlayerFlagSet(work->playerNo, 0x800, 1);
                }
            }
        } else {
            if (crazyCutter_TimeLeft < crazyCutter_TimeLimit[crazyCutter_Picture]) {
                crazyCutter_PlayerFlagSet(work->playerNo, 1, 1);
            }
            for (i = 0; i < 30; i++) {
                if (point[0] >= work->cutX[i] - 5 && point[0] <= work->cutX[i] + 5 && point[1] >= work->cutY[i] - 5 && point[1] <= work->cutY[i] + 5) {
                    crazyCutter_PlayerFlagSet(work->playerNo, 1, 1);
                    crazyCutter_PlayerFlagSet(work->playerNo, 0x800, 1);
                }
            }
        }
    }
    x = point[0] * 0.4f;
    y = point[1] * 0.4f;
    crazyCutter_PlayerFlagSet(work->playerNo, 0x40, 0);
    if (crazyCutter_PlayerFlagGet(work->playerNo, 0x8000) != 0) {
        if (crazyCutter_LineCheck(work) != 0) {
            crazyCutter_HitNum[work->playerNo]++;
            crazyCutter_PlayerFlagSet(work->playerNo, 0x40, 1);
        } else {
            crazyCutter_MissNum[work->playerNo]++;
        }
    }
    if (x >= work->pathX[crazyCutter_MiddlePoint] - 3 && x <= work->pathX[crazyCutter_MiddlePoint] + 3 && y >= work->pathY[crazyCutter_MiddlePoint] - 3 && y <= work->pathY[crazyCutter_MiddlePoint] + 3) {
        crazyCutter_PlayerFlagSet(work->playerNo, 0x1000, 1);
    }
    if (x >= work->pathX[crazyCutter_StartPoint] - 3 && x <= work->pathX[crazyCutter_StartPoint] + 3 && y >= work->pathY[crazyCutter_StartPoint] - 3 && y <= work->pathY[crazyCutter_StartPoint] + 3) {
        crazyCutter_PlayerFlagSet(work->playerNo, 0x2000, 1);
    }
    crazyCutter_PointAdd(work, point);
    if (crazyCutter_PlayerFlagGet(work->playerNo, 1) != 0 || crazyCutter_TimeLeft == 0) {
        Hu3DModelKill(obj->model[1]);
        Hu3DModelAttrChange(obj->model[2], 4, 4);
        Hu3DMotionCopy(obj->model[0], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        obj->func_ptr = crazyCutter_PlayerWait;
    }
    work->prevX = work->pos.x;
    work->prevZ = work->pos.z;
    port = GwPlayer[work->playerNo].port;
    stickX = 0;
    stickY = 0;
    if (!(GwPlayer[work->playerNo].flags & 1)) {
        if (crazyCutter_IsPlaying != 0) {
            stickX = ContStkX[port];
            stickY = ContStkY[port];
        }
        push = stickX;
        dx = stickY;
        angle = atan2df(dx, push) + 90.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        push = fabsf(push * sindf(angle));
        push += fabsf(dx * cosdf(angle));
    } else if (crazyCutter_IsPlaying != 0) {
        angle = crazyCutter_ComDirGet(work);
        push = 40.0f;
    } else {
        push = angle = 0.0f;
    }
    if (push < 40.0f) {
        angle = work->angle;
    } else {
        crazyCutter_PlayerFlagSet(work->playerNo, 0x8000, 1);
        work->moved = 1;
        work->angle = angle;
    }
    if (--work->rumbleTimer == 0) {
        omVibrate(work->playerNo, 2, 3, 10);
        work->rumbleTimer = 10;
    }
    dx = dz = 0.0f;
    if (work->moved != 0) {
        dx = sindf(angle) * crazyCutter_CutSpeed;
        dz = cosdf(angle) * crazyCutter_CutSpeed;
    }
    work->pos.x = dx + work->pos.x;
    work->pos.z = dz + work->pos.z;
    pos.x = crazyCutter_PaperPosX[work->playerNo] + work->pos.x;
    pos.y = work->pos.y;
    pos.z = crazyCutter_PaperPosZ[work->playerNo] + work->pos.z;
    Convert3DTo2D(0, &pos, &screenPos);
    if (work->pos.x > 550.0f || work->pos.x < 0.0f) {
        work->pos.x = work->pos.x - dx;
    }
    if (work->pos.z > 490.0f || work->pos.z < 25.0f) {
        work->pos.z = work->pos.z - dz;
    }
}

extern s32 crazyCutter_IsVisited;

// Returns whether a player was at a point a short time ago.
s32 crazyCutter_PointVisitedCheck(WorkStep *work, CutterPoint *point) {
    s32 i;
    s32 n;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    s32 pad[11];

    crazyCutter_IsVisited = 0;
    // The do { } while (0) does nothing, but the registers differ without it.
    do {
        n = 10;
    } while (0);
    for (i = 0; i < n; i++) {
        if ((point->x == ((s32 *) (&work[i]))[0xE]) && (point->y == ((s32 *) (&work[i]))[0x4A])) {
            crazyCutter_IsVisited = 1;
        }
    }
    return crazyCutter_IsVisited;
}

// Notes the place of a player.
void crazyCutter_PointAdd(CutterWork *work, s16 *point) {
    s32 found;
    s32 i;

    if (work->trailX[0] != point[0] || work->trailY[0] != point[1]) {
        for (i = 1; i < TRAIL_NUM; i++) {
            work->trailX[TRAIL_NUM - i] = work->trailX[TRAIL_NUM - 1 - i];
            work->trailY[TRAIL_NUM - i] = work->trailY[TRAIL_NUM - 1 - i];
        }
        work->trailX[0] = point[0];
        work->trailY[0] = point[1];
    }
    found = 0;
    if (work->cutNum < 30) {
        for (i = 0; i < 30; i++) {
            if (work->cutX[i] == point[0] && work->cutY[i] == point[1]) {
                found++;
                break;
            }
        }
        if (found == 0) {
            work->cutX[work->cutNum] = point[0];
            work->cutY[work->cutNum] = point[1];
            work->cutNum++;
        }
    }
}

// A player after the cutting: waits, is glad or sad.
void crazyCutter_PlayerWait(omObjData *obj) {
    s32 innerFiles[3] = { 22, 23, 24 };
    s32 outerFiles[3] = { 19, 20, 21 };
    CutterWork *work;
    f32 motionTime;
    s32 timer;
    s32 i;
    s32 flyNum;

    work = obj->data;
    if (crazyCutter_IsIsland == 0) {
        if (crazyCutter_PlayerFlagGet(work->playerNo, 2) != 0) {
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            crazyCutter_PlayerFlagSet(work->playerNo, 0x10, 1);
            crazyCutter_PlayerFlagSet(work->playerNo, 2, 0);
        }
        if (crazyCutter_IsIsland == 0) {
            if (crazyCutter_PlayerFlagGet(work->playerNo, 4) != 0) {
                flyNum = 0;
                for (i = 0; i < 4; i++) {
                    flyNum += crazyCutter_PlayerFlagGet(i, 0x80);
                }
                if (flyNum == 0) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                    crazyCutter_PlayerFlagSet(work->playerNo, 0x10, 1);
                    crazyCutter_PlayerFlagSet(work->playerNo, 4, 0);
                    if (crazyCutter_IsScoreShown == 0) {
                        crazyCutter_ScoreCreate();
                        crazyCutter_IsScoreShown++;
                    }
                }
            }
        }
    }
    if (crazyCutter_PlayerFlagGet(work->playerNo, 8) != 0) {
        crazyCutter_RingCreate(obj, (&innerFiles[crazyCutter_Picture])[4], *(&innerFiles[crazyCutter_Picture]), work->playerNo);
        crazyCutter_PlayerFlagSet(work->playerNo, 8, 0);
    }
    if ((crazyCutter_PlayerFlagGet(work->playerNo, 0x100) != 0) && (crazyCutter_Shake < 2)) {
        crazyCutter_Shake = 2;
        crazyCutter_ShakeTimer = 0x1E;
    }
    if ((u32) (crazyCutter_Shake - 1) < 2) {
        timer = work->rumbleTimer - 1;
        work->rumbleTimer = timer;
        if (timer == 0) {
            omVibrate(work->playerNo, 0xA, 0, 0xA);
            work->rumbleTimer = 5;
        }
        if (crazyCutter_ShakeTimer & 1) {
            omSetTra(obj, crazyCutter_PaperPosX[work->playerNo] + work->pos.x, work->pos.y, crazyCutter_PaperPosZ[work->playerNo] + work->pos.z + work->offsetZ + -4.0f + crazyCutter_Shake * 5.0f);
        } else {
            omSetTra(obj, crazyCutter_PaperPosX[work->playerNo] + work->pos.x, work->pos.y, crazyCutter_PaperPosZ[work->playerNo] + work->pos.z + work->offsetZ + -4.0f);
        }
    }
    if ((crazyCutter_Shake == 3) && (crazyCutter_PlayerFlagGet(work->playerNo, 0x100) != 0)) {
        crazyCutter_PlayerFlagSet(work->playerNo, 0x100, 0);
        crazyCutter_PieceStartSet((PieceStartWork *) work);
    }
    motionTime = Hu3DMotionTimeGet(obj->model[0]);
    if ((Hu3DModelMotionMaxTimeGet(obj->model[0]) <= motionTime) && (crazyCutter_PlayerFlagGet(work->playerNo, 0x10) != 0)) {
        crazyCutter_PlayerFlagSet(work->playerNo, 0x10, 0);
        crazyCutter_PlayerFlagSet(work->playerNo, 0x20, 1);
        omDelObj(obj);
    }
}

// Sets up player 1.
void crazyCutter_Player1Init(omObjData *obj) {
    crazyCutter_PlayerInit(obj, 0);
}

// Sets up player 2.
void crazyCutter_Player2Init(omObjData *obj) {
    crazyCutter_PlayerInit(obj, 1);
}

// Sets up player 3.
void crazyCutter_Player3Init(omObjData *obj) {
    crazyCutter_PlayerInit(obj, 2);
}

// Sets up player 4.
void crazyCutter_Player4Init(omObjData *obj) {
    crazyCutter_PlayerInit(obj, 3);
}

// The direction that a computer player cuts in.
f32 crazyCutter_ComDirGet(CutterWork *work) {
    Vec pos;
    s16 point[2];
    s16 next[2];

    pos.x = crazyCutter_PaperPosX[work->playerNo] + work->pos.x - 8.0f;
    pos.y = work->pos.y + 10.0f;
    pos.z = crazyCutter_PaperPosZ[work->playerNo] + work->pos.z - 8.0f;
    crazyCutter_PaperPointGet(&pos, point, work->playerNo);
    if (point[0] == work->pathX[work->pathNo] && point[1] == work->pathY[work->pathNo]) {
        work->pathNo++;
        if (work->pathX[work->pathNo] == PATH_LOOP) {
            work->pathNo = 0;
        }
    }
    next[0] = work->pathX[work->pathNo];
    next[1] = work->pathY[work->pathNo];
    crazyCutter_ComDir = crazyCutter_PointAngleGet(point, next, 0);
    return crazyCutter_ComDir;
}

// Leaves when the game is stopped.
void crazyCutter_StopCheck(s32 obj) {
    if (omSysExitReq != 0) {
        HuAudFXStop(crazyCutter_CutSound);
        HuAudSeqFadeOut(40);
        omOvlReturnEx(1);
    }
}

// Finds the point of the paper under a place.
void crazyCutter_PaperPointGet(Vec3f* pos, s16 point[], s32 playerNo) {
    Vec2f screenPos;

    Convert3DTo2D(0, pos, &screenPos);
    point[0] = screenPos.x;
    point[1] = screenPos.y;

    if (playerNo & 1) {
        point[0] -= 160;
    }

    if (playerNo / 2) {
        point[1] -= 120;
    }

    point[0] *= 0.4f;
    point[1] *= 0.4f;
}

// Starts the clock: 30 seconds.
void crazyCutter_TimeStart(void) {
    crazyCutter_TimeLeft = 30;
    crazyCutter_SecondTimer = 30;
    GMesCreate(8, 30, 160, 32);
}

// Counts the time down, and ends the game when all are done.
void crazyCutter_TimeMain(omObjData* obj) {
    s32 i;
    s32 doneNum;

    crazyCutter_SecondTimer--;
    if (crazyCutter_SecondTimer == 0) {
        crazyCutter_SecondTimer = 30;
        crazyCutter_TimeLeft--;
    }

    GMesTimerValueSet(crazyCutter_TimeLeft);
    doneNum = 0;
    for (i = 0; i < 4; i++) {
        doneNum += crazyCutter_PlayerFlagGet(i, 1);
    }

    if ((crazyCutter_TimeLeft == 0) | (doneNum == 4)) {
        GMesTimerEnd();
        HuAudSeqFadeOut(40);
        HuAudFXStop(crazyCutter_CutSound);
        obj->func_ptr = &crazyCutter_ScoreCount;
    }
}

// Notes from where the picture of a player flies away.
void crazyCutter_PieceStartSet(PieceStartWork* work) {
    crazyCutter_PieceState[work->playerNo] = 1;
    crazyCutter_PieceStartX[work->playerNo] = crazyCutter_PaperPosX[work->playerNo] + work->x;
    crazyCutter_PieceStartY[work->playerNo] = work->y;
    crazyCutter_PieceStartZ[work->playerNo] = crazyCutter_PaperPosZ[work->playerNo] + work->z + -4.0f;
    crazyCutter_PieceSound = PlaySound(0x237);
}

// Makes the picture that is cut out.
void crazyCutter_PieceCreate(omObjData *parent, s32 playerNo) {
    f32 posX[4] = { -400.0f, 400.0f, -400.0f, 400.0f };
    f32 posZ[4] = { -250.0f, -250.0f, 350.0f, 350.0f };
    f32 scaleX[3] = { 2.2f, 4.0f, 4.5f };
    f32 scaleY[3] = { 2.2f, 4.0f, 4.5f };
    f32 scaleZ[3] = { 2.2f, 4.0f, 4.5f };
    f32 offsetZ[3] = { -30.0f, 50.0f, 0.0f };
    s32 files[3] = { 0x1E0007, 0x1F0005, 0x1F0004 };
    CutterPiece *piece;
    omObjData *obj;
    s32 i;

    obj = omAddObj(12, 5, 2, -1, crazyCutter_PieceMain);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->data = HuMemAllocTag(sizeof(CutterPiece), OM_OBJ_TAG);
    for (i = 0; i < 4; i++) {
        obj->work[i] = 0;
    }
    piece = obj->data;
    piece->pos.x = posX[playerNo];
    piece->pos.y = 0.0f;
    piece->pos.z = posZ[playerNo] + offsetZ[crazyCutter_Picture];
    piece->rot.x = 270.0f;
    piece->rot.y = 0.0f;
    piece->rot.z = 0.0f;
    piece->scale.x = scaleX[crazyCutter_Picture];
    piece->scale.y = scaleY[crazyCutter_Picture];
    piece->scale.z = scaleZ[crazyCutter_Picture];
    piece->playerNo = playerNo;
    piece->unk28 = 60;
    piece->velY = 200.0f;
    piece->mode = PIECE_RISE;
    piece->timer = 0;
    piece->alpha = 0;
    crazyCutter_PieceState[playerNo] = 0;
    if (crazyCutter_PieceFile != files[crazyCutter_Picture]) {
        obj->model[0] = LoadFormFile(files[crazyCutter_Picture], 0x68D);
        crazyCutter_PieceModel = obj->model[0];
        crazyCutter_Effects[piece->playerNo].modelId = LoadFormFile(0x250001, 0x68D);
        crazyCutter_EffectModel = crazyCutter_Effects[piece->playerNo].modelId;
        crazyCutter_PieceFile = files[crazyCutter_Picture];
    } else {
        obj->model[0] = Hu3DModelLink(crazyCutter_PieceModel);
        crazyCutter_Effects[piece->playerNo].modelId = Hu3DModelLink(crazyCutter_EffectModel);
    }
    Hu3DModelColorChangeInit(obj->model[0]);
    omSetTra(obj, piece->pos.x, piece->pos.y + 300.0f, piece->pos.z);
    omSetRot(obj, piece->rot.x, piece->rot.y, piece->rot.z);
    omSetSca(obj, piece->scale.x, piece->scale.y, piece->scale.z);
    HmfModelObjAttrSet(crazyCutter_Effects[piece->playerNo].modelId, 0x22000, 0x20000);
    Hu3DModelRemakeStatic(crazyCutter_Effects[piece->playerNo].modelId);
    Hu3DModelVtxBufferCopy(crazyCutter_Effects[piece->playerNo].modelId);
    Hu3DModelPosSet(crazyCutter_Effects[piece->playerNo].modelId, piece->pos.x, piece->pos.y, piece->pos.z);
    crazyCutter_Effects[piece->playerNo].speed = 0.1f;
    crazyCutter_Effects[piece->playerNo].scale = 0.0f;
}

// The picture that is cut out flies up and falls.
void crazyCutter_PieceMain(omObjData *obj) {
    Vec from;
    Vec to;
    s16 fromPoint[2];
    s16 toPoint[2];
    s32 files[3] = { 16, 17, 18 };
    CutterPiece *piece = obj->data;

    if (crazyCutter_PieceState[piece->playerNo] != 0) {
        if (omPauseChk() + omAllPauseF != 0) {
            Hu3DModelExplodeSet(crazyCutter_Effects[piece->playerNo].modelId, crazyCutter_Effects[piece->playerNo].speed,
                crazyCutter_Effects[piece->playerNo].scale, 1);
            return;
        }
        Hu3DModelTPLvlSet(obj->model[0], piece->alpha);
        piece->alpha += 4;
        if (piece->alpha > 255) {
            piece->alpha = 255;
        }
        switch (piece->mode) {
        case PIECE_RISE:
            if (crazyCutter_PieceState[piece->playerNo] == piece->playerNo * 2 + 2) {
                crazyCutter_PictureCut(files[crazyCutter_Picture], piece->playerNo);
            }
            crazyCutter_PieceState[piece->playerNo]++;
            omSetTra(obj, piece->pos.x, piece->pos.y, piece->pos.z);
            omSetRot(obj, piece->rot.x, piece->rot.y, piece->rot.z);
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(crazyCutter_Effects[piece->playerNo].modelId, 4, 0);
            piece->pos.y += piece->velY;
            piece->velY += -4.9f;
            if (piece->velY <= 0.0f) {
                piece->mode = PIECE_FALL;
                fromPoint[0] = crazyCutter_PieceStartX[piece->playerNo];
                fromPoint[1] = crazyCutter_PieceStartZ[piece->playerNo];
                toPoint[0] = piece->pos.x;
                toPoint[1] = piece->pos.z;
                piece->dist = crazyCutter_PointAngleGet(fromPoint, toPoint, GET_DISTANCE);
                from.x = crazyCutter_PieceStartX[piece->playerNo];
                from.y = crazyCutter_PieceStartY[piece->playerNo];
                from.z = crazyCutter_PieceStartZ[piece->playerNo];
                to.x = piece->pos.x;
                to.y = piece->pos.y;
                to.z = piece->pos.z;
                piece->angle = crazyCutter_PosAngleGet(&from, &to, GET_ANGLE);
                from.y = to.y;
                piece->dist = crazyCutter_PosAngleGet(&from, &to, GET_DISTANCE);
                Hu3DModelKill(crazyCutter_Effects[piece->playerNo].modelId);
            }
            Hu3DModelExplodeSet(crazyCutter_Effects[piece->playerNo].modelId, crazyCutter_Effects[piece->playerNo].speed,
                crazyCutter_Effects[piece->playerNo].scale, 1);
            if (crazyCutter_Effects[piece->playerNo].speed < 1.0f) {
                crazyCutter_Effects[piece->playerNo].speed += 0.02f;
            }
            crazyCutter_Effects[piece->playerNo].scale += 1.0f;
            break;
        case PIECE_FALL:
            omSetTra(obj, piece->pos.x, piece->pos.y, piece->pos.z);
            piece->pos.y += piece->velY;
            piece->velY += -4.9f;
            if (piece->pos.y < 0.0f) {
                Hu3DModelKill(obj->model[0]);
                piece->mode = PIECE_GONE;
                crazyCutter_PlayerFlagSet(piece->playerNo, CUTTER_FLY, 0);
                omDelObj(obj);
            }
            break;
        }
        if (piece->velY <= 0.0f) {
            piece->mode = PIECE_FALL;
            fromPoint[0] = crazyCutter_PieceStartX[piece->playerNo];
            fromPoint[1] = crazyCutter_PieceStartZ[piece->playerNo];
            toPoint[0] = piece->pos.x;
            toPoint[1] = piece->pos.z;
            piece->dist = crazyCutter_PointAngleGet(fromPoint, toPoint, GET_DISTANCE);
            from.x = crazyCutter_PieceStartX[piece->playerNo];
            from.y = crazyCutter_PieceStartY[piece->playerNo];
            from.z = crazyCutter_PieceStartZ[piece->playerNo];
            to.x = piece->pos.x;
            to.y = piece->pos.y;
            to.z = piece->pos.z;
            piece->angle = crazyCutter_PosAngleGet(&from, &to, GET_ANGLE);
            from.y = to.y;
            piece->dist = crazyCutter_PosAngleGet(&from, &to, GET_DISTANCE);
        }
    }
}

// Counts the points on the line of a paper.
s32 crazyCutter_LinePointCount(s32 slot) {
    s32 files[3] = { 12, 13, 14 };
    s8 anim = InitSprite(files[crazyCutter_Picture] | 0x1F0000);
    s8 group = SprCreate(1, 0);
    s32 x;
    s32 y;

    HuSprAlphaSet(group, 0, 255);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
    SprScaleSet(group, 0, 1.0f, 1.0f);
    HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
    SprAnimSet(group, 0, anim, 0);
    crazyCutter_LineMask[slot] = crazyCutter_MaskCreate(group, 0, &crazyCutter_LineWidth, &crazyCutter_LineHeight);
    crazyCutter_LinePointNum = 0;
    for (y = 0; y < crazyCutter_LineHeight; y++) {
        for (x = 0; x < crazyCutter_LineWidth; x++) {
            if (*(crazyCutter_LineMask[slot] + y * crazyCutter_LineWidth + x) != 0) {
                crazyCutter_LinePointNum++;
            }
        }
    }
    SprKill(group);
    return crazyCutter_LinePointNum;
}

// Works out the scores: the part of the way that was on the line, 79 at most if the player did not come all the way round.
void crazyCutter_ScoreCount(omObjData *obj) {
    f32 score;
    s32 total;
    s32 i;

    SetBasicSpritePos(crazyCutter_TimeTensSprite, 0x92, 0x78);
    SetBasicSpritePos(crazyCutter_TimeOnesSprite, 0x9E, 0x78);
    espAnimFrameSet(crazyCutter_TimeTensSprite, crazyCutter_TimeLeft / 10, 0);
    espAnimFrameSet(crazyCutter_TimeOnesSprite, crazyCutter_TimeLeft % 10, 0);
    GMesCreate(2);
    crazyCutter_IsPlaying = 0;
    for (i = 0; i < 4; i++) {
        total = crazyCutter_HitNum[i] + crazyCutter_MissNum[i];
        if (total < 0x1F4) {
            total = 0x1F4;
        }
        score = ((crazyCutter_HitNum[i] * 100.0f) / total) + 0.5f;
        if (crazyCutter_PlayerFlagGet(i, 0x1000) != 0) {
            if (crazyCutter_PlayerFlagGet(i, 0x2000) == 0) {
                score = 0.0f;
            }
        }
        if (((crazyCutter_PlayerFlagGet(i, 0x1000) == 0) || (crazyCutter_PlayerFlagGet(i, 0x2000) == 0)) && (score >= 80.0f)) {
            score = 79.0f;
        }
        if (crazyCutter_PlayerFlagGet(i, 1) == 0) {
            score = 0.0f;
        }
        if (crazyCutter_PlayerFlagGet(i, 0x800) == 0) {
            score = 0.0f;
        }
        if (GwPlayer[i].flags & 1) {
            score -= 5.0f;
        }
        if (score > 100.0f) {
            score = 100.0f;
        }
        if (score < 0.0f) {
            score = 0.0f;
        }
        crazyCutter_Scores[i] = score;
    }
    obj->func_ptr = crazyCutter_ScoreStart;
}

// Shows the scores after the text "finish".
void crazyCutter_ScoreStart(omObjData* obj) {
    if (GMesStatAllGet() == 0 || GMesStatAllGet() & 2) {
        if (crazyCutter_IsScoreShown == 0) {
            crazyCutter_ScoreCreate();
            crazyCutter_IsScoreShown++;
        }
        obj->func_ptr = &crazyCutter_ShakeTimeMain;
    }
}

// Shows MISS for the players who lost, and counts the time that the papers shake.
void crazyCutter_ShakeTimeMain(omObjData *obj) {
    s32 i;
    s32 j;

    j = 0;
    for (i = 0; i < 4; i++) {
        j += crazyCutter_PlayerFlagGet(i, 0x20);
    }
    if ((j == 4) && (crazyCutter_WinnerNum != 0)) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (crazyCutter_PlayerFlagGet((i * 2) + j, 0x4000) != 0) {
                    GMesCreate(6, "\x82\x6C\x82\x68\x82\x72\x82\x72\x81\x49", (j * 0xA0) + 0x50, (i * 0x78) + 0x3C, 1.0, 1.0, 0); // "ＭＩＳＳ！"
                }
            }
        }
        omDelObj(obj);
    }
    if ((u32) (crazyCutter_Shake - 1) < 2) {
        crazyCutter_ShakeTimer--;
        if ((crazyCutter_ShakeTimer == 0) && (crazyCutter_Shake == 2)) {
            crazyCutter_Shake = 3;
        }
    }
}

// Fades out.
void crazyCutter_FadeOutStart(omObjData *obj) {
    if (GMesWait() == 0) {
        InitFadeOut(0, 20);
        obj->func_ptr = crazyCutter_GameExit;
    }
}

// Gives the coins to the winners and leaves.
void crazyCutter_GameExit(Object* obj) {
    s32 i;

    if (WipeStatGet() == 0) {
        for (i = 0; i < 4; i++) {
            if (crazyCutter_PlayerFlagGet(i, 0x4000) == 0) {
                GwPlayer[i].coins_mg += 10;
            }
        }
        HuAudSeqFadeOut(0x28);
        omOvlReturnEx(1);
        omDelObj(obj);
    }
}

// Returns whether a flag of a player is set.
s32 crazyCutter_PlayerFlagGet(s32 playerNo, s32 flag) {
    return (flag & crazyCutter_PlayerFlags[playerNo]) != 0;
}

// Sets or clears a flag of a player.
void crazyCutter_PlayerFlagSet(s32 playerNo, s32 flag, s32 on) {
    if (on != 0) {
        crazyCutter_PlayerFlags[playerNo] |= flag;
    } else {
        crazyCutter_PlayerFlags[playerNo] = ~flag & crazyCutter_PlayerFlags[playerNo];
    }
}
// Arc tangent, in radians.
f32 crazyCutter_Atan(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (region > 0) {
        return 1.5707963267948966 - x / (t + 1.0f);
    }
    if (region < 0) {
        return -1.5707963267948966 - x / (t + 1.0f);
    }
    return x / (t + 1.0f);
}

// The direction or the distance from one point to another.
f32 crazyCutter_PointAngleGet(s16 *from, s16 *to, s32 mode) {
    Vec d;
    Vec vec;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    vec.x = from[0];
    vec.y = 0.0f;
    vec.z = from[1];
    b.x = to[0];
    b.y = 0.0f;
    b.z = to[1];
    d.x = b.x - vec.x;
    d.y = vec.y;
    d.z = b.z - vec.z;
    len = sqrtf(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        yaw = crazyCutter_Atan(d.x / d.z) * 57.29577951308232;
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        pitch = crazyCutter_Atan(d.y / len) * 57.29577951308232;
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = sqrtf(d.y * d.y + len * len);
    if (mode == GET_ANGLE) {
        crazyCutter_PointAngleResult = yaw;
    } else {
        crazyCutter_PointAngleResult = len;
    }
    return crazyCutter_PointAngleResult;
}

// The same for two places.
f32 crazyCutter_PosAngleGet(Vec *from, Vec *to, s32 mode) {
    Vec d;
    Vec vec;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    vec.x = from->x;
    vec.y = from->y;
    vec.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - vec.x;
    d.y = b.y - vec.y;
    d.z = b.z - vec.z;
    len = sqrtf(d.x * d.x + d.z * d.z);
    if (IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        yaw = crazyCutter_Atan(d.x / d.z) * 57.29577951308232;
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        pitch = crazyCutter_Atan(d.y / len) * 57.29577951308232;
        yaw = WRAP360(yaw);
        pitch = WRAP360(pitch + 90.0f);
    }
    if (IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = sqrtf(d.y * d.y + len * len);
    if (mode == GET_ANGLE) {
        crazyCutter_PosAngleResult = yaw;
    } else {
        crazyCutter_PosAngleResult = len;
    }
    return crazyCutter_PosAngleResult;
}

// Cuts the picture out of a paper.
void crazyCutter_PictureCut(s32 file, s32 playerNo) {
    s32 screenX;
    s32 screenY;
    s32 x;
    s32 y;

    crazyCutter_OuterShapeLoad(file);
    screenY = 0;
    if (((u32) (file - 0xC) >= 2) & (file != 0xE)) {
        crazyCutter_MaskErase(crazyCutter_SpriteGroupGet(crazyCutter_PaperSprite[playerNo]), 0, 0, 0, crazyCutter_OuterWidth, crazyCutter_OuterHeight, crazyCutter_OuterMask);
        return;
    }
    do {
        for (screenX = 0; screenX < 0xA0; screenX++) {
            x = screenX * 0.4f;
            y = screenY * 0.4f;
            if ((crazyCutter_OuterMask + y * crazyCutter_OuterWidth)[x] != 0) {
                crazyCutter_MaskErase(crazyCutter_SpriteGroupGet(crazyCutter_PaperSprite[playerNo]), 0, screenX, screenY, 1, 1, crazyCutter_PixelMask);
            }
        }
        screenY++;
        screenX = 0;
    } while (screenY < 0x78);
}

// Loads the shape that is cut out.
void crazyCutter_OuterShapeLoad(s32 file) {
    s8 anim;
    s8 sprite;

    if (file != crazyCutter_OuterFile) {
        crazyCutter_OuterFile = file;
        anim = InitSprite(file | 0x1F0000);
        sprite = SprCreate(1, 0);
        HuSprAlphaSet(sprite, 0, 0xFF);
        SprAttrReset(sprite, 0, 0xFFFF);
        SprAttrSet(sprite, 0, 0x9000);
        SprScaleSet(sprite, 0, 1.0f, 1.0f);
        HuSprAnmModeSet(sprite, 0, 1);
        SprAnimSet(sprite, 0, anim, 0);
        crazyCutter_OuterMask = crazyCutter_MaskCreate(sprite, 0, &crazyCutter_OuterWidth, &crazyCutter_OuterHeight);
        SprKill(sprite);
    }
}

// Loads the shape of the inner part.
void crazyCutter_InnerShapeLoad(s32 file) {
    s8 anim;
    s8 sprite;

    if (file != crazyCutter_InnerFile) {
        crazyCutter_InnerFile = file;
        anim = InitSprite(file | 0x1F0000);
        sprite = SprCreate(1, 0);
        HuSprAlphaSet(sprite, 0, 0xFF);
        SprAttrReset(sprite, 0, 0xFFFF);
        SprAttrSet(sprite, 0, 0x9000);
        SprScaleSet(sprite, 0, 1.0f, 1.0f);
        HuSprAnmModeSet(sprite, 0, 1);
        SprAnimSet(sprite, 0, anim, 0);
        crazyCutter_InnerMask = crazyCutter_MaskCreate(sprite, 0, &crazyCutter_InnerWidth, &crazyCutter_InnerHeight);
        SprKill(sprite);
    }
}

// Cuts the picture out with two rings: one grows, the other shrinks.
void crazyCutter_RingCreate(omObjData *parent, s32 outerFile, s32 innerFile, s32 playerNo) {
    CutterRing *ring;
    CutterRing *innerRing;

    crazyCutter_OuterShapeLoad(outerFile);
    ring = omAddObj(13, 0, 0, -1, crazyCutter_RingMain)->data = HuMemAllocTag(sizeof(CutterRing), OM_OBJ_TAG);
    ring->radius = 0.0f;
    ring->step = 1.0f;
    ring->goal = 80.0f;
    ring->mask = crazyCutter_OuterMask;
    ring->width = crazyCutter_OuterWidth;
    ring->playerNo = playerNo;
    crazyCutter_InnerShapeLoad(innerFile);
    innerRing = omAddObj(13, 0, 0, -1, crazyCutter_RingMain)->data = HuMemAllocTag(sizeof(CutterRing), OM_OBJ_TAG);
    innerRing->radius = 80.0f;
    innerRing->step = -1.0f;
    innerRing->goal = 0.0f;
    innerRing->mask = crazyCutter_InnerMask;
    innerRing->width = crazyCutter_InnerWidth;
    innerRing->playerNo = playerNo;
    innerRing->timer = 0;
    crazyCutter_RingSound = -1;
}

// One step of a ring.
void crazyCutter_RingMain(omObjData *obj) {
    CutterRing *ring = obj->data;
    f32 angle;
    f32 posX;
    f32 posY;
    s32 x;
    s32 y;

    for (angle = 0.0f; angle <= 360.0f; angle += 1.0f) {
        posX = sindf(angle) * ring->radius;
        posY = cosdf(angle) * ring->radius;
        x = posX + 80.0f;
        y = posY + 68.0f;
        if (x >= 0 && x < 160 && y >= 0 && y < 120) {
            if (*(ring->mask + y * ring->width + x) != 0) {
                if (crazyCutter_MaskErase(crazyCutter_SpriteGroupGet(crazyCutter_PaperSprite[ring->playerNo]), 0, x, y, 1, 1, &crazyCutter_PixelMask) != 0
                    && crazyCutter_RingSound == -1) {
                    crazyCutter_RingSound = PlaySound(0x236);
                }
            }
        }
    }
    ring->radius += ring->step;
    if (ring->radius == ring->goal) {
        crazyCutter_PlayerFlagSet(ring->playerNo, 0x100, 1);
        omDelObj(obj);
    }
    ring->timer++;
}

// Returns whether a player is on the line.
s32 crazyCutter_LineCheck(CutterWork *work) {
    Vec vec;
    s16 point[2];
    f32 x;
    f32 z;
    f32 dist;
    s32 px;
    s32 py;

    if (crazyCutter_PlayerFlagGet(work->playerNo, 0x8000) == 0) {
        return 0;
    }
    crazyCutter_IsOnLine = 0;
    for (dist = 0.0f; dist <= crazyCutter_CutSpeed; dist += 0.5f) {
        x = dist * sindf(work->angle);
        z = dist * cosdf(work->angle);
        x += work->prevX;
        z += work->prevZ;
        vec.x = x + crazyCutter_PaperPosX[work->playerNo] - 8.0f;
        vec.y = work->pos.y + 10.0f;
        vec.z = z + crazyCutter_PaperPosZ[work->playerNo] - 8.0f;
        crazyCutter_PaperPointGet(&vec, point, work->playerNo);
        px = point[0];
        py = point[1];
        if (*(crazyCutter_LineMask[work->playerNo] + (py * crazyCutter_LineWidth) + px) != 0) {
            crazyCutter_IsOnLine = 1;
            break;
        }
    }
    return crazyCutter_IsOnLine;
}

// The sprite group of a sprite.
s16 crazyCutter_SpriteGroupGet(s32 spriteId) {
    LocalEspData *sprite = &espData[spriteId];

    crazyCutter_SpriteGroup = sprite->sprGrp;
    return crazyCutter_SpriteGroup;
}

// Starts to show the scores.
void crazyCutter_ScoreCreate(void) {
    omObjData* obj;
    s32* timer;

    obj = omAddObj(0xC, 0, 0, -1, &crazyCutter_ScoreMain);
    timer = HuMemAllocTag(sizeof(s32), 0x7918);
    obj->data = timer;
    *timer = 90;
    crazyCutter_CountSound = PlaySound(0x1C0);
}

// Shows the scores, first with random numbers, and picks the best players.
void crazyCutter_ScoreMain(omObjData *obj) {
    s32 *timer = obj->data;
    f32 rate;
    s16 score;
    s32 i;

    if (--*timer > 60) {
        score = rand8() * 101 >> 8;
        for (i = 0; i < PLAYER_NUM; i++) {
            crazyCutter_ScoreSet(crazyCutter_ScoreNo[i], score);
        }
    } else {
        if (*timer == 60) {
            HuAudFXStop(crazyCutter_CountSound);
            PlaySound(0x1C1);
        }
        if (*timer < 10) {
            for (i = 0; i < PLAYER_NUM; i++) {
                crazyCutter_ScoreShrink(crazyCutter_ScoreNo[i], *timer);
            }
        } else if (*timer > 0) {
            for (i = 0; i < PLAYER_NUM; i++) {
                crazyCutter_ScoreSet(crazyCutter_ScoreNo[i], crazyCutter_Scores[i]);
            }
        }
    }
    if (*timer == 0) {
        crazyCutter_WinnerNum = 0;
        for (i = 0; i < PLAYER_NUM; i++) {
            rate = crazyCutter_Scores[i];
            if (crazyCutter_PlayerFlagGet(i, 1) != 0 && crazyCutter_PlayerFlagGet(i, 0x800) != 0 && crazyCutter_PlayerFlagGet(i, 0x1000) != 0 && crazyCutter_PlayerFlagGet(i, 0x2000) != 0 && rate >= 80.0f) {
                crazyCutter_PlayerFlagSet(i, 8, 1);
                crazyCutter_PlayerFlagSet(i, 0x80, 1);
                crazyCutter_PlayerFlagSet(i, 0x10000, 1);
                crazyCutter_WinnerNum++;
            } else {
                crazyCutter_PlayerFlagSet(i, 0x4000, 1);
            }
        }
        if (crazyCutter_WinnerNum == 0) {
            omAddObj(12, 0, 0, -1, crazyCutter_ResultWait);
        } else if (crazyCutter_Shake <= SHAKE_NONE) {
            crazyCutter_Shake = SHAKE_WEAK;
            crazyCutter_ShakeTimer = 30;
            crazyCutter_ShakeSound = PlaySound(0x235);
            for (i = 0; i < PLAYER_NUM; i++) {
                ((CutterWork *)crazyCutter_PlayerObjs[i]->data)->rumbleTimer = 1;
            }
        }
        omDelObj(obj);
    }
}

// Returns whether nearly all points around a place are still there.
s32 crazyCutter_PointCheck(s16 group, s16 member, s32 x, s32 y) {
    return crazyCutter_MaskCount(group, 0, x + 3, y, 3, 3, crazyCutter_CutMask) + crazyCutter_MaskCount(group, 0, x - 3, y, 3, 3, crazyCutter_CutMask)
        + crazyCutter_MaskCount(group, 0, x, y + 3, 3, 3, crazyCutter_CutMask) + crazyCutter_MaskCount(group, 0, x, y - 3, 3, 3, crazyCutter_CutMask) >= 18;
}

// Loads the digits.
void crazyCutter_DigitsLoad(void) {
    void *data;

    data = DataRead(0x7E);
    crazyCutter_DigitAnim = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x20000C);
    crazyCutter_PointAnim = SprAnimRead(data);
    DataClose(data);
    crazyCutter_ScoreNum = 0;
}

// Makes the display of a score.
s16 crazyCutter_ScoreInit(s16 x, s16 y) {
    s16 group;
    s16 i;
    s16 spriteX;

    crazyCutter_ScoreSprite[crazyCutter_ScoreNum] = SprCreate(4, 5);
    group = crazyCutter_ScoreSprite[crazyCutter_ScoreNum];
    SprAnimSet(group, 0, crazyCutter_DigitAnim, 0);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, x - 16, y);
    spriteX = 24;
    for (i = 1; i < 3; i++) {
        SprAnimSet(group, i, crazyCutter_DigitAnim, 0);
        SprPosSet(group, i, spriteX, 0.0f);
        SprAttrReset(group, i, 0xFFFF);
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
        spriteX += 24;
    }
    SprAnimSet(group, i, crazyCutter_PointAnim, 0);
    SprPosSet(group, i, spriteX - 4, 6.0f);
    SprAttrReset(group, i, 0xFFFF);
    SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 1, 0);
    HuSprParentSet(group, 2, 0);
    HuSprParentSet(group, 3, 0);
    SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
    SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
    crazyCutter_ScoreNum++;
    return group;
}

// Hides a score.
void crazyCutter_ScoreHide(s16 group) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprAttrSet(group, i, 0x8000);
    }
}

// Sets the number of a score.
void crazyCutter_ScoreSet(s16 group, s16 value) {
    s16 shown = 0;
    s16 digit;

    if (value >= 100) {
        SprAttrReset(group, 0, HUSPR_ATTR_DISPOFF);
        HuSprAnmSet(group, 0, 1, 0);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
        value -= 100;
        shown = 1;
    } else {
        SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    }
    if (shown != 0 || (value / 10) != 0) {
        SprAttrReset(group, 1, HUSPR_ATTR_DISPOFF);
        digit = value / 10;
        HuSprAnmSet(group, 1, digit, 0);
        HuSprAnmModeSet(group, 1, HUSPR_ANM_FRAMES);
        value -= digit * 10;
    } else {
        SprAttrSet(group, 1, HUSPR_ATTR_DISPOFF);
    }
    SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(group, 2, value, 0);
    HuSprAnmModeSet(group, 2, HUSPR_ANM_FRAMES);
    SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
}

// Makes a score smaller; time runs from 10 to 0.
void crazyCutter_ScoreShrink(s16 group, s16 time) {
    s16 i = 0;

    for (i = 0; i < 4; i++) {
        SprScaleSet(group, i, time / 10.0f, time / 10.0f);
    }
}
