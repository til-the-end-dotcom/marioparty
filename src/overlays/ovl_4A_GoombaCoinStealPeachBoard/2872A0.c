// Board scene on Peach's Birthday Cake: a Goomba sells a "strawberry" seed for 30 coins. A Piranha Plant grows from it,
// which steals a star from whoever lands on the space later (overlay 0x4C).
#include "common.h"
#include "2872A0.h"

void sMBWinInputExec(s32 winId, s32 playerNo);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);

extern s32 goombaCoinStealPeachBoard_MotionsMario[];
extern s32 goombaCoinStealPeachBoard_MotionsLuigi[];
extern s32 goombaCoinStealPeachBoard_MotionsPeach[];
extern s32 goombaCoinStealPeachBoard_MotionsYoshi[];
extern s32 goombaCoinStealPeachBoard_MotionsWario[];
extern s32 goombaCoinStealPeachBoard_MotionsDK[];

Object *goombaCoinStealPeachBoard_PlantModel = NULL;
Object*goombaCoinStealPeachBoard_OwnerMarkModel = NULL; // shows whose plant it is, one model for each character
Object*goombaCoinStealPeachBoard_SeedModels[3] = { 0 };
omObjData *goombaCoinStealPeachBoard_SeedObjs[3] = { 0 };
s32 goombaCoinStealPeachBoard_IsMapRequested = 0; // the player wants to see the map first
Vec3f goombaCoinStealPeachBoard_GoombaPos = { 415.0f, 0.0f, 935.0f };
Vec3f goombaCoinStealPeachBoard_PlantPos = { -80.0f, -235.0f, 1310.0f };
Vec3f goombaCoinStealPeachBoard_PlayerPos = { 115.0f, 0.0f, 1520.0f };
Vec3f goombaCoinStealPeachBoard_OwnerMarkPos = { -145.0f, 0.0f, 1440.0f };
s32 goombaCoinStealPeachBoard_PlantMotions[] = { 2, 78, 73 }; // motion files: how many, then their numbers
s32 goombaCoinStealPeachBoard_MotionsMario[] = { 2, 0x10095, 0x10000 }; // motion files: how many, then their numbers
s32 goombaCoinStealPeachBoard_MotionsLuigi[] = { 2, 0x20095, 0x20000 };
s32 goombaCoinStealPeachBoard_MotionsPeach[] = { 2, 0x60095, 0x60000 };
s32 goombaCoinStealPeachBoard_MotionsYoshi[] = { 2, 0x30095, 0x30000 };
s32 goombaCoinStealPeachBoard_MotionsWario[] = { 2, 0x40095, 0x40000 };
s32 goombaCoinStealPeachBoard_MotionsDK[] = { 2, 0x50095, 0x50000 };

s32*goombaCoinStealPeachBoard_PlayerMotions[] = { // the motion files of each character
    goombaCoinStealPeachBoard_MotionsMario, goombaCoinStealPeachBoard_MotionsLuigi,
    goombaCoinStealPeachBoard_MotionsPeach, goombaCoinStealPeachBoard_MotionsYoshi,
    goombaCoinStealPeachBoard_MotionsWario, goombaCoinStealPeachBoard_MotionsDK,
};

// chance in percent that a computer player buys the seed: 3 ranks, 3 groups of spaces, below and from 60 coins
u8 goombaCoinStealPeachBoard_ComChanceTbl[] = { 70, 85, 95, 50, 60, 70, 80, 90, 100, 80, 90, 100, 70, 80, 90, 85, 95, 100, 0, 0 };

u8 goombaCoinStealPeachBoard_ComChanceTblEasy[] = { // the same for difficulty 0
    60, 70, 70, 95, 80, 80, 60, 70, 80, 60, 70, 70, 70, 80, 80, 60, 70, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

// Overlay entry: sets up the scene.
void goombaCoinStealPeachBoard_OvlEntry(void) {
    goombaCoinStealPeachBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    goombaCoinStealPeachBoard_BackInit();
    goombaCoinStealPeachBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&goombaCoinStealPeachBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &goombaCoinStealPeachBoard_ExitCheck);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

// Decides for a computer player. 1: buy the seed, 2: do not. Late in the game it depends on the coins of the others, before that on chance.
s32 goombaCoinStealPeachBoard_ComChoiceGet(void) {
    u8 *table;
    s32 rank;
    s32 row;
    s32 i;
    s32 most;
    s32 least;

    if (GwPlayer[goombaCoinStealPeachBoard_PlayerNo].cpu_difficulty_copy == 0) {
        table = goombaCoinStealPeachBoard_ComChanceTblEasy;
    } else {
        table = goombaCoinStealPeachBoard_ComChanceTbl;
    }
    if (GwSystem.maxTurns - GwSystem.currentTurn >= 2) {
        rank = MBPlayerRankGet(goombaCoinStealPeachBoard_PlayerNo);
        // The chance depends on the rank, on the space (boardWork[14]) and on having 60 coins
        switch (rank) {
            case 0:
                row = 0;
                break;
            case 1:
            case 2:
                row = 1;
                break;
            default:
                row = 2;
                break;
        }
        if (GwCommon.boardWork[14] < 5) {
            row += 0;
        } else if (GwCommon.boardWork[14] < 9) {
            row += 3;
        } else {
            row += 6;
        }
        if (GwPlayer[goombaCoinStealPeachBoard_PlayerNo].coins >= 60) {
            row += 9;
        }
        if (MBRand(100.0f) < table[row]) {
            return 1;
        }
        return 2;
    }
    if (GwSystem.maxTurns - GwSystem.currentTurn == 1) {
        most = -1;
        least = 1000;
        for (i = 0; i < 4; i++) {
            if (i != goombaCoinStealPeachBoard_PlayerNo) {
                if (most < GwPlayer[i].coins) {
                    most = GwPlayer[i].coins;
                }
                if (least > GwPlayer[i].coins) {
                    least = GwPlayer[i].coins;
                }
            }
        }
        if (GwPlayer[goombaCoinStealPeachBoard_PlayerNo].coins - 40 >= most || most >= GwPlayer[goombaCoinStealPeachBoard_PlayerNo].coins + 50) {
            return 1;
        }
        return 2;
    }
    return 2;
}

// Lets the player choose in the window and returns the number of the choice. For a computer player the key presses are made here.
s32 goombaCoinStealPeachBoard_ChoiceGet(s32 winId) {
    s16 input[4];
    s32 presses = 0;
    u8 mask[4] = { 1, 2, 4, 8 };
    s32 i;
    s32 count;

    for (i = 0; i < 4; i++) {
        if (i == goombaCoinStealPeachBoard_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                presses = goombaCoinStealPeachBoard_ComChoiceGet();
                input[GwPlayer[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(winId, (s16) mask[GwPlayer[i].port]);
                input[GwPlayer[i].port] = -1;
            }
        } else {
            input[GwPlayer[i].port] = 0;
        }
    }
    if (presses != 0) {
        HuWinAttrChange(winId, 2, 2);
        count = 0;
        while (presses != 0) {
            presses--;
            if (presses == 0) {
                input[GwPlayer[goombaCoinStealPeachBoard_PlayerNo].port] = A_BUTTON;
            }
            if (count == 0) {
                HuWinComKeyWait(input[0], input[1], input[2], input[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(input[0], input[1], input[2], input[3], 0x10);
            }
            count++;
        }
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    return HuWinChoiceWait(winId, 0, 1);
}

// Moves a thrown seed and removes it when it has landed.
void goombaCoinStealPeachBoard_SeedMain(omObjData *obj) {
    Object *seed;
    Object *seed2;

    if (MBModelJumpCheck(goombaCoinStealPeachBoard_SeedModels[obj->work[0]]) == 0) {
        MBModelKill(goombaCoinStealPeachBoard_SeedModels[obj->work[0]]);
        goombaCoinStealPeachBoard_SeedModels[obj->work[0]] = NULL;
        goombaCoinStealPeachBoard_SeedObjs[obj->work[0]] = NULL;
        omDelObj(obj);
        return;
    }
    seed = goombaCoinStealPeachBoard_SeedModels[obj->work[0]];
    seed->coords.x -= 5.0f;
    seed2 = goombaCoinStealPeachBoard_SeedModels[obj->work[0]];
    seed2->coords.z += 5.0f;
}

// Drops the owner's mark next to the plant. After it has landed the model plays on to its tenth frame.
void goombaCoinStealPeachBoard_OwnerMarkMain(omObjData *obj) {
    f32 height;
    omObjData *model;

    if (obj->work[0] != 0) {
        obj->work[0]--;
    } else if (obj->trans.y == 0.0f) {
        model = goombaCoinStealPeachBoard_OwnerMarkModel->omObj1;
        model->rot.z += 1.0f;
        if (goombaCoinStealPeachBoard_OwnerMarkModel->omObj1->rot.z >= 10.0f) {
            omDelObj(obj);
        }
    } else {
        height = obj->trans.y - 50.0f;
        obj->trans.y = height;
        goombaCoinStealPeachBoard_OwnerMarkModel->coords.y = height;
        if (obj->trans.y <= 0.0f) {
            goombaCoinStealPeachBoard_OwnerMarkModel->coords.y = 0.0f;
            obj->work[0] = 0xF;
        }
    }
}

// The scene itself: the Goomba comes in, sells the seed, throws it, and the plant grows.
void goombaCoinStealPeachBoard_Main(void) {
    Vec3f pos;
    omObjData *obj;
    s32 window;
    f32 x;
    s32 choice = 0;
    s32 i;

    if (omovlevtno != 0) {
        HuPrcSleep(8);
    } else {
        MBMusicFadeDown();
        HuPrcSleep(26);
    }
    if (omovlevtno == 0) {
        PlaySound(0x96);
        pos.x = goombaCoinStealPeachBoard_GoombaModel->coords.x - 100.0f;
        pos.y = goombaCoinStealPeachBoard_GoombaModel->coords.y;
        pos.z = goombaCoinStealPeachBoard_GoombaModel->coords.z;
        MBVecDirGet(&goombaCoinStealPeachBoard_GoombaModel->coords, &pos, &goombaCoinStealPeachBoard_GoombaModel->rot);
        for (x = goombaCoinStealPeachBoard_GoombaPos.x; x >= -55.0f; x -= 50.0f) {
            goombaCoinStealPeachBoard_GoombaModel->coords.x = x;
            MBVecDirGet(&goombaCoinStealPeachBoard_PlayerModel->coords, &goombaCoinStealPeachBoard_GoombaModel->coords, &goombaCoinStealPeachBoard_PlayerModel->rot);
            HuPrcVSleep();
        }
        goombaCoinStealPeachBoard_GoombaModel->coords.x = -55.0f;
        HuPrcVSleep();
        MBTweenTurnCreate(0, &goombaCoinStealPeachBoard_PlayerModel->coords, 10, goombaCoinStealPeachBoard_GoombaModel);
        HuPrcSleep(10);
    }
    if (GwPlayer[goombaCoinStealPeachBoard_PlayerNo].coins < 30) {
        window = CreateTextWindow(80, 60, 17, 5);
        LoadStringIntoWindow(window, (void *) 0x195, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x435);
        sMBWinInputExec(window, goombaCoinStealPeachBoard_PlayerNo);
        HideTextWindow(window);
    } else {
        window = CreateTextWindow(115, 60, 15, 6);
        LoadStringIntoWindow(window, (void *) 0x1A3, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x435);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        choice = goombaCoinStealPeachBoard_ChoiceGet(window);
        HideTextWindow(window);
        if (choice == 2) {
            goombaCoinStealPeachBoard_IsMapRequested = 1;
        } else if (choice == 1) {
            window = CreateTextWindow(115, 60, 6, 2);
            LoadStringIntoWindow(window, (void *) 0x197, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x435);
            sMBWinInputExec(window, goombaCoinStealPeachBoard_PlayerNo);
            HideTextWindow(window);
        } else {
            MBCoinTakeCreate(goombaCoinStealPeachBoard_PlayerNo, -30);
            // boardWork[14] is the number of the space. Its entry holds the player who owns the plant there
            GwCommon.boardWork[GwCommon.boardWork[14]] = goombaCoinStealPeachBoard_PlayerNo;
            MBTweenTurnCreate(0, &goombaCoinStealPeachBoard_PlantPos, 10, goombaCoinStealPeachBoard_GoombaModel);
            HuPrcSleep(10);
            for (i = 0; i < 1; i++) {
                PlaySound(0xA6);
                MBModelVelYZSet(goombaCoinStealPeachBoard_GoombaModel, 40.0f, -5.0f);
                HuPrcSleep(10);
                PlaySound(0xA7);
                goombaCoinStealPeachBoard_SeedModels[i] = MBModelCreate(0x58, NULL);
                goombaCoinStealPeachBoard_SeedModels[i]->coords.x = goombaCoinStealPeachBoard_GoombaModel->coords.x;
                goombaCoinStealPeachBoard_SeedModels[i]->coords.y = goombaCoinStealPeachBoard_GoombaModel->coords.y - 30.0f;
                goombaCoinStealPeachBoard_SeedModels[i]->coords.z = goombaCoinStealPeachBoard_GoombaModel->coords.z;
                goombaCoinStealPeachBoard_SeedModels[i]->height = goombaCoinStealPeachBoard_GoombaModel->height + 30.0f;
                goombaCoinStealPeachBoard_SeedObjs[i] = omAddObj(0x1000, 0, 0, -1, goombaCoinStealPeachBoard_SeedMain);
                goombaCoinStealPeachBoard_SeedObjs[i]->work[0] = i;
                MBModelVelYZSet(goombaCoinStealPeachBoard_SeedModels[i], 20.0f, -5.0f);
                MBModelJumpWait(goombaCoinStealPeachBoard_GoombaModel);
                HuPrcSleep(10);
            }
            HuPrcSleep(10);
            for (i = 0; i < 2; i++) {
                PlaySound(0xA6);
                MBModelVelYZSet(goombaCoinStealPeachBoard_GoombaModel, 20.0f, -5.0f);
                MBModelJumpWait(goombaCoinStealPeachBoard_GoombaModel);
            }
            HuPrcSleep(10);
            pos.x = 295.0f;
            pos.y = 0.0f;
            pos.z = 785.0f;
            MBTweenMoveCreate(0, &pos, 10, goombaCoinStealPeachBoard_GoombaModel);
            MBTweenTurnCreate(0, &pos, 10, goombaCoinStealPeachBoard_GoombaModel);
            HuPrcSleep(10);
            MBTweenTurnCreate(0, &goombaCoinStealPeachBoard_PlantPos, 10, goombaCoinStealPeachBoard_GoombaModel);
            HuPrcSleep(10);
            PlaySound(0xA8);
            goombaCoinStealPeachBoard_PlantModel = MBModelCreate(12, goombaCoinStealPeachBoard_PlantMotions);
            goombaCoinStealPeachBoard_PlantModel->coords.x = goombaCoinStealPeachBoard_PlantPos.x - 235.0f;
            goombaCoinStealPeachBoard_PlantModel->coords.y = goombaCoinStealPeachBoard_PlantPos.y;
            goombaCoinStealPeachBoard_PlantModel->coords.z = goombaCoinStealPeachBoard_PlantPos.z;
            goombaCoinStealPeachBoard_PlantModel->rot.x = 1.0f;
            goombaCoinStealPeachBoard_PlantModel->rot.y = 0.0f;
            goombaCoinStealPeachBoard_PlantModel->rot.z = 0.0f;
            MBMotionSet(goombaCoinStealPeachBoard_PlantModel, 0, 0);
            MBMotionEndShiftSet(goombaCoinStealPeachBoard_PlantModel, 1, 2);
            goombaCoinStealPeachBoard_OwnerMarkModel = MBModelCreate(GwPlayer[goombaCoinStealPeachBoard_PlayerNo].character + 29, NULL);
            goombaCoinStealPeachBoard_OwnerMarkModel->coords.x = goombaCoinStealPeachBoard_OwnerMarkPos.x;
            goombaCoinStealPeachBoard_OwnerMarkModel->coords.y = goombaCoinStealPeachBoard_OwnerMarkPos.y + 1000.0f;
            goombaCoinStealPeachBoard_OwnerMarkModel->coords.z = goombaCoinStealPeachBoard_OwnerMarkPos.z;
            goombaCoinStealPeachBoard_SprSlotNo = MBSprSlotCreate(0xA013C, 0x47FE, 100, 128);
            for (x = goombaCoinStealPeachBoard_PlantModel->coords.y; x < 0.0f; x += 20.0) {
                goombaCoinStealPeachBoard_PlantModel->coords.x += 20.0;
                goombaCoinStealPeachBoard_PlantModel->coords.y = x;
                HuPrcVSleep();
            }
            goombaCoinStealPeachBoard_PlantModel->coords.y = 0.0f;
            HuPrcVSleep();
            PlaySound(0xA6);
            MBModelVelYZSet(goombaCoinStealPeachBoard_GoombaModel, 40.0f, -5.0f);
            MBModelJumpWait(goombaCoinStealPeachBoard_GoombaModel);
            for (i = 0; i < 25; i++) {
                if (i == 14) {
                    PlaySound(0x9D);
                } else if (i == 24) {
                    PlaySound(0x9D);
                }
                HuPrcVSleep();
            }
            MBTweenTurnCreate(0, &goombaCoinStealPeachBoard_PlayerModel->coords, 5, goombaCoinStealPeachBoard_GoombaModel);
            HuPrcSleep(5);
            obj = omAddObj(0x1000, 0, 0, -1, goombaCoinStealPeachBoard_OwnerMarkMain);
            obj->trans.y = goombaCoinStealPeachBoard_OwnerMarkModel->coords.y;
            obj->work[0] = 0;
            window = CreateTextWindow(155, 60, 9, 2);
            LoadStringIntoWindow(window, (void *) 0x198, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x435);
            MBMotionShiftSetQuick(goombaCoinStealPeachBoard_PlayerModel, 0, 0);
            sMBWinInputExec(window, goombaCoinStealPeachBoard_PlayerNo);
            HideTextWindow(window);
            MBModelMotionWait(goombaCoinStealPeachBoard_PlayerModel);
            window = CreateTextWindow(130, 60, 12, 3);
            LoadStringIntoWindow(window, (void *) 0x199, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            PlaySound(0x435);
            MBMotionShiftSetQuick(goombaCoinStealPeachBoard_PlayerModel, 1, 2);
            sMBWinInputExec(window, goombaCoinStealPeachBoard_PlayerNo);
            HideTextWindow(window);
        }
    }
    if (choice != 2) {
        PlaySound(0x97);
        pos.x = goombaCoinStealPeachBoard_GoombaPos.x;
        pos.y = goombaCoinStealPeachBoard_GoombaModel->coords.y;
        pos.z = goombaCoinStealPeachBoard_GoombaModel->coords.z;
        MBTweenTurnCreate(0, &pos, 10, goombaCoinStealPeachBoard_GoombaModel);
        for (x = goombaCoinStealPeachBoard_GoombaModel->coords.x; x <= 2.0f * goombaCoinStealPeachBoard_GoombaPos.x; x += 50.0f) {
            goombaCoinStealPeachBoard_GoombaModel->coords.x = x;
            HuPrcVSleep();
        }
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}
//large

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void goombaCoinStealPeachBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        goombaCoinStealPeachBoard_BackKill();
        goombaCoinStealPeachBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        if (goombaCoinStealPeachBoard_IsMapRequested == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x4A, 1);
    }
}

// Starts the fade out when the scene has ended.
void goombaCoinStealPeachBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (goombaCoinStealPeachBoard_IsMapRequested != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        obj->func_ptr = &goombaCoinStealPeachBoard_ExitWait;
    }
}

// Creates the sprite in the middle of the screen (picture file 0xA0101).
void goombaCoinStealPeachBoard_SprInit(void) {
    void* data;

    goombaCoinStealPeachBoard_SprGroup = SprCreate(1, 5);
    data = DataRead(0xA0101);
    goombaCoinStealPeachBoard_SprAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(goombaCoinStealPeachBoard_SprGroupNo[0], 0, goombaCoinStealPeachBoard_SprAnimNo, 0);
    SprPrioSet(goombaCoinStealPeachBoard_SprGroupNo[0], 0, 0x47F4);
    SprAttrSet(goombaCoinStealPeachBoard_SprGroupNo[0], 0, 0x1000);
    SprPosSet(goombaCoinStealPeachBoard_SprGroupNo[0], 0, 0xA0, 0x78);
}

// Removes the sprite.
void goombaCoinStealPeachBoard_SprClose(void) {
    SprKill(goombaCoinStealPeachBoard_SprGroupNo[0]);
    SprAnimKill(goombaCoinStealPeachBoard_SprAnimNo);
}

// Creates the models of the scene.
void goombaCoinStealPeachBoard_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    goombaCoinStealPeachBoard_GoombaModel = MBModelCreate(0xB, NULL);

    if (omovlevtno == 0) {
        goombaCoinStealPeachBoard_GoombaModel->coords.x = goombaCoinStealPeachBoard_GoombaPos.x;
        goombaCoinStealPeachBoard_GoombaModel->coords.y = goombaCoinStealPeachBoard_GoombaPos.y;
        goombaCoinStealPeachBoard_GoombaModel->coords.z = goombaCoinStealPeachBoard_GoombaPos.z;
    } else {
        goombaCoinStealPeachBoard_GoombaModel->coords.x = -55.0f;
        goombaCoinStealPeachBoard_GoombaModel->coords.y = goombaCoinStealPeachBoard_GoombaPos.y;
        goombaCoinStealPeachBoard_GoombaModel->coords.z = goombaCoinStealPeachBoard_GoombaPos.z;
    }

    goombaCoinStealPeachBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(goombaCoinStealPeachBoard_PlayerNo), goombaCoinStealPeachBoard_PlayerMotions[GwPlayer[goombaCoinStealPeachBoard_PlayerNo].character]);
    goombaCoinStealPeachBoard_PlayerModel->coords.x = goombaCoinStealPeachBoard_PlayerPos.x;
    goombaCoinStealPeachBoard_PlayerModel->coords.y = goombaCoinStealPeachBoard_PlayerPos.y;
    goombaCoinStealPeachBoard_PlayerModel->coords.z = goombaCoinStealPeachBoard_PlayerPos.z;
    MBVecDirGet(&goombaCoinStealPeachBoard_PlayerModel->coords, &goombaCoinStealPeachBoard_GoombaModel->coords, &goombaCoinStealPeachBoard_PlayerModel->rot);

    if (omovlevtno != 0) {
        MBTweenTurnCreate(0, &goombaCoinStealPeachBoard_PlayerModel->coords, 1, goombaCoinStealPeachBoard_GoombaModel);
    }
}

// Removes the models of the scene.
void goombaCoinStealPeachBoard_ModelKill(void) {
    s32 i;
    
    MBModelKill(goombaCoinStealPeachBoard_GoombaModel);
    
    if (goombaCoinStealPeachBoard_PlantModel != NULL) {
        MBModelKill(goombaCoinStealPeachBoard_PlantModel);
    }
    
    if (goombaCoinStealPeachBoard_OwnerMarkModel != NULL) {
        MBModelKill(goombaCoinStealPeachBoard_OwnerMarkModel);
    }
    
    for (i = 0; i < 3; i++) {
        if (goombaCoinStealPeachBoard_SeedModels[i] != NULL) {
            MBModelKill(goombaCoinStealPeachBoard_SeedModels[i]);
        }
        
        if (goombaCoinStealPeachBoard_SeedObjs[i] != 0) {
            omDelObj(goombaCoinStealPeachBoard_SeedObjs[i]);
        }
    }

    MBModelKill(goombaCoinStealPeachBoard_PlayerModel);
    MBMotionEndShiftClose();
    MBSprSlotKillAll();
}

// Sets up the camera and loads the background picture.
void goombaCoinStealPeachBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(9);
    goombaCoinStealPeachBoard_SprInit();
}

// Removes the background picture.
void goombaCoinStealPeachBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
    goombaCoinStealPeachBoard_SprClose();
}
