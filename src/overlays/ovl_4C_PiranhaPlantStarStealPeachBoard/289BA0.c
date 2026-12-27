#include "engine/process.h"
#include "289BA0.h"

Object* D_800F74F0_PiranhaPlantStarStealPeachBoard = 0;
Object* D_800F74F4_PiranhaPlantStarStealPeachBoard = 0;
Object* D_800F74F8_PiranhaPlantStarStealPeachBoard = 0;
Object* D_800F74FC_PiranhaPlantStarStealPeachBoard = 0;
s32 D_800F7500_PiranhaPlantStarStealPeachBoard = -1;
s32 D_800F7504_PiranhaPlantStarStealPeachBoard = -1;
s32 D_800F7508_PiranhaPlantStarStealPeachBoard = -1;
s32 D_800F750C_PiranhaPlantStarStealPeachBoard = -1;
void* D_800F7510_PiranhaPlantStarStealPeachBoard = 0;

//bss
extern u8 D_800F75E0_PiranhaPlantStarStealPeachBoard;
extern Object* D_800F75E4_PiranhaPlantStarStealPeachBoard;

Vec3f D_800F7514_PiranhaPlantStarStealPeachBoard = { -80.0f, 0.0f, 1310.0f };
Vec3f D_800F7520_PiranhaPlantStarStealPeachBoard = { -280.0f, -400.0f, 1310.0f };
Vec3f D_800F752C_PiranhaPlantStarStealPeachBoard = { 115.0f, 0.0f, 1520.0f };
Vec3f D_800F7538_PiranhaPlantStarStealPeachBoard = { -145.0f, 0.0f, 1440.0f };
Vec3f D_800F7544_PiranhaPlantStarStealPeachBoard = { 450.0f, 0.0f, 785.0f };
Vec3f D_800F7550_PiranhaPlantStarStealPeachBoard = { -80.0f, 0.0f, 785.0f };

static s16 D_800F755C_PiranhaPlantStarStealPeachBoard[] = {
    0x0000, 0x0002, 0x0001, 0x000A, 0x0001, 0x000F
};

static s16 D_800F7568_PiranhaPlantStarStealPeachBoard[] = {
    0x0000, 0x0002, 0x0002, 0x000A, 0x0002, 0x000F
};

static s16 D_800F7574_PiranhaPlantStarStealPeachBoard[] = {
    0x0000, 0x0002, 0x0006, 0x000A, 0x0006, 0x000F
};

static s16 D_800F7580_PiranhaPlantStarStealPeachBoard[] = {
    0x0000, 0x0002, 0x0003, 0x000A, 0x0003, 0x000F
};

static s16 D_800F758C_PiranhaPlantStarStealPeachBoard[] = {
    0x0000, 0x0002, 0x0004, 0x000A, 0x0004, 0x000F
};

static s16 D_800F7598_PiranhaPlantStarStealPeachBoard[] = {
    0x0000, 0x0002, 0x0005, 0x000A, 0x0005, 0x000F
};

static s16* D_800F75A4_PiranhaPlantStarStealPeachBoard[] = {
    D_800F755C_PiranhaPlantStarStealPeachBoard, D_800F7568_PiranhaPlantStarStealPeachBoard, D_800F7574_PiranhaPlantStarStealPeachBoard, D_800F7580_PiranhaPlantStarStealPeachBoard, D_800F758C_PiranhaPlantStarStealPeachBoard, D_800F7598_PiranhaPlantStarStealPeachBoard
};

static s32 D_800F75BC_PiranhaPlantStarStealPeachBoard[] = { 00000003, 0x0000004A, 0x00000049, 0x0000004E, 0x00000000 };

void func_800F65E0_PiranhaPlantStarStealPeachBoard(void) {
    D_800F75E0_PiranhaPlantStarStealPeachBoard = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    func_800F741C_PiranhaPlantStarStealPeachBoard();
    func_800F718C_PiranhaPlantStarStealPeachBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(func_800F66B4_PiranhaPlantStarStealPeachBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F7020_PiranhaPlantStarStealPeachBoard);
    SetFadeInTypeAndTime(1, 0x10);
}

void func_800F66B4_PiranhaPlantStarStealPeachBoard(void) {
    Vec3f sp10;
    f32 var_f22;
    f32 var_f24;
    s32 windowID;
    Object* temp_s0_2;
    s32 i;
    u8 new_var;
    f32 *new_var3;

    MBMusicFadeDown();
    HuPrcSleep(0x1A);
    
    if (GwPlayer[D_800F75E0_PiranhaPlantStarStealPeachBoard].stars == 0) {
        MBTweenTurnCreate(0, &D_800F7550_PiranhaPlantStarStealPeachBoard, 5, D_800F74F0_PiranhaPlantStarStealPeachBoard);
        HuPrcSleep(0x14);
        PlaySound(0x96);
        sp10.x = D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.x - 100.0f;
        sp10.y = D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.y;
        sp10.z = D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.z;
        MBVecDirGet(&D_800F74F8_PiranhaPlantStarStealPeachBoard->coords, &sp10, &D_800F74F8_PiranhaPlantStarStealPeachBoard->rot);
        var_f22 = D_800F7544_PiranhaPlantStarStealPeachBoard.x;

        for (; var_f22 >= 295.0f; var_f22 -= 50.0f) {
            D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.x = var_f22;
            HuPrcVSleep();
        }

        MBTweenTurnCreate(0, &D_800F7544_PiranhaPlantStarStealPeachBoard, 0xA, D_800F75E4_PiranhaPlantStarStealPeachBoard);
        D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.x = 295.0f;
        HuPrcVSleep();
        MBTweenTurnCreate(0, &D_800F75E4_PiranhaPlantStarStealPeachBoard->coords, 0xA, D_800F74F8_PiranhaPlantStarStealPeachBoard);
        HuPrcSleep(0xA);
        windowID = CreateTextWindow(0x6E, 0x28, 0xF, 4);
        LoadStringIntoWindow(windowID, (void*)0x1A2, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x435);
        sMBWinInputExec(windowID, D_800F75E0_PiranhaPlantStarStealPeachBoard);
        HideTextWindow(windowID);
        PlaySound(0x97);
        var_f22 = D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.x;

        for (; var_f22 <= D_800F7544_PiranhaPlantStarStealPeachBoard.x; var_f22 += 50.0f) {
            D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.x = var_f22;
            HuPrcVSleep();
        }   
        
    } else {
        MBMotionShiftSetQuick(D_800F74F0_PiranhaPlantStarStealPeachBoard, 0, 0);
        MBMotionEndShiftSet(D_800F74F0_PiranhaPlantStarStealPeachBoard, 1, 2);
        for (i = 0; i < 45; i++) {
            if (i == 0xF) {
                PlaySound(0x9D);
            } else if (i == 0x1E) {
                PlaySound(0x9D);
            }
            HuPrcVSleep();
        }

        MBMotionSet(D_800F75E4_PiranhaPlantStarStealPeachBoard, 0, 0);
        D_800F750C_PiranhaPlantStarStealPeachBoard = LoadFormFile(0x1E, 0x6B9);
        Hu3DModelPosSet(D_800F750C_PiranhaPlantStarStealPeachBoard, D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.x, D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.y, D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.z);
        Hu3DModelScaleSet(D_800F750C_PiranhaPlantStarStealPeachBoard, 0.5f, 0.5f, 0.5f);
        MBStatusFaceReset(D_800F75E0_PiranhaPlantStarStealPeachBoard, 2);
        GwPlayer[D_800F75E0_PiranhaPlantStarStealPeachBoard].stars -= 1;
        CharFXPlayPlayer(0x44A, new_var = D_800F75E0_PiranhaPlantStarStealPeachBoard); //CharFXPlayPlayer(0x44A, D_800F75E0_PiranhaPlantStarStealPeachBoard);
        MBPlayerVibrateSet(D_800F75E0_PiranhaPlantStarStealPeachBoard, 6);
        PlaySound(0x6D);
        PlaySound(0x44);
        D_800F74FC_PiranhaPlantStarStealPeachBoard = MBModelCreate(0x40, NULL);
        D_800F74FC_PiranhaPlantStarStealPeachBoard->coords.x = D_800F752C_PiranhaPlantStarStealPeachBoard.x;
        D_800F74FC_PiranhaPlantStarStealPeachBoard->coords.y = D_800F752C_PiranhaPlantStarStealPeachBoard.y + 200.0f;
        D_800F74FC_PiranhaPlantStarStealPeachBoard->coords.z = D_800F752C_PiranhaPlantStarStealPeachBoard.z;
        D_800F74FC_PiranhaPlantStarStealPeachBoard->xScale = 0.5f;
        D_800F74FC_PiranhaPlantStarStealPeachBoard->yScale = 0.5f;
        D_800F74FC_PiranhaPlantStarStealPeachBoard->zScale = 0.5f;
        D_800F7510_PiranhaPlantStarStealPeachBoard = MBTrailCreate(D_800F74FC_PiranhaPlantStarStealPeachBoard, 0);
        var_f22 = 0.0f;
        var_f24 = 7.0f;
        for(i = 0; i < 0x15F; i += 5) {
            
            temp_s0_2 = D_800F74FC_PiranhaPlantStarStealPeachBoard;
                //temp_s0_2->coords.x = D_800F752C_PiranhaPlantStarStealPeachBoard.x + (sinf((i * 5) * (M_PI/180)) * var_f24) ;
            new_var3 = &D_800F752C_PiranhaPlantStarStealPeachBoard.x;
            temp_s0_2->coords.x = (*new_var3) + (sinf((i * 5) * (M_PI/180)) * var_f24);
            
            temp_s0_2 = D_800F74FC_PiranhaPlantStarStealPeachBoard;
            temp_s0_2->coords.y = D_800F752C_PiranhaPlantStarStealPeachBoard.y + 200.0f + (i / 2);
            
            temp_s0_2->coords.z = D_800F752C_PiranhaPlantStarStealPeachBoard.z + (cosf((i * 5) * (M_PI/180)) * var_f24);
            temp_s0_2 = D_800F74FC_PiranhaPlantStarStealPeachBoard;
            
            temp_s0_2->rot.x = sinf(var_f22 * (M_PI/180));
            temp_s0_2 = D_800F74FC_PiranhaPlantStarStealPeachBoard;
            
            temp_s0_2->rot.z = cosf(var_f22 * (M_PI/180));
            
            if (i == 0x78) {
                MBTweenMoveCreate(0, &D_800F7520_PiranhaPlantStarStealPeachBoard, 0x32, D_800F74F0_PiranhaPlantStarStealPeachBoard);
            }
            if (i == 0x4B) {
                PlaySound(0x9E);
                D_800F7508_PiranhaPlantStarStealPeachBoard = LoadFormFile(0x1D, 0x6B9);
                Hu3DModelPosSet(D_800F7508_PiranhaPlantStarStealPeachBoard, D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.x, D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.y, D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.z);
            }
            HuPrcVSleep();
            var_f22 += 10.0f;
            var_f24 += 0.0f;
        }
        
        InitFadeOut(0, 0x10);
        HuPrcSleep(0x1A);
        MBModelKill(D_800F75E4_PiranhaPlantStarStealPeachBoard);
        MBModelKill(D_800F74F0_PiranhaPlantStarStealPeachBoard);
        MBModelKill(D_800F74F4_PiranhaPlantStarStealPeachBoard);
        D_800F74F0_PiranhaPlantStarStealPeachBoard = NULL;
        D_800F74F4_PiranhaPlantStarStealPeachBoard = NULL;
        func_800F7120_PiranhaPlantStarStealPeachBoard();
        D_800F75E4_PiranhaPlantStarStealPeachBoard = MBModelCreate(MBPlayerModelNoGet(GwCommon.boardWork[GwCommon.boardWork[14]]), D_800F75A4_PiranhaPlantStarStealPeachBoard[GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character]);
        D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.x = 0.0f;
        D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.y = D_800F752C_PiranhaPlantStarStealPeachBoard.y;
        D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.z = D_800F752C_PiranhaPlantStarStealPeachBoard.z;
        HuCharFaceMotionLoad(*D_800F75E4_PiranhaPlantStarStealPeachBoard->omObj1->model, GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character, 0x80);
        MBVecDirGet(&D_800F75E4_PiranhaPlantStarStealPeachBoard->coords, &Hu3DCameraCur->pos, &D_800F75E4_PiranhaPlantStarStealPeachBoard->rot);
        SetFadeInTypeAndTime(0, 0x10);
        HuPrcSleep(0x1A);
        MBMusicPauseFadeDown();
        PlaySound(0x44);
        var_f22 = 0.0f;

        for (i = 0x15E; i >= 0; i -= 0x0A) {
            temp_s0_2 = D_800F74FC_PiranhaPlantStarStealPeachBoard;
            temp_s0_2->coords.x = 0.0f;
            temp_s0_2->coords.y = D_800F752C_PiranhaPlantStarStealPeachBoard.y + 200.0f + (i / 2);
            temp_s0_2->coords.z = D_800F752C_PiranhaPlantStarStealPeachBoard.z;
            var_f22 += 10.0f;
            temp_s0_2->rot.x = sinf(var_f22 * (M_PI/180));
            temp_s0_2 = D_800F74FC_PiranhaPlantStarStealPeachBoard;
            temp_s0_2->rot.z = cosf(var_f22 * (M_PI/180));
            HuPrcVSleep();
        }
        
        PlaySound(0x474);
        MBPlayerVibrateSet(GwCommon.boardWork[GwCommon.boardWork[14]], 4);
        MBModelKill(D_800F74FC_PiranhaPlantStarStealPeachBoard);
        D_800F74FC_PiranhaPlantStarStealPeachBoard = NULL;
        MBTrailStop(D_800F7510_PiranhaPlantStarStealPeachBoard);
        D_800F7510_PiranhaPlantStarStealPeachBoard = NULL;
        MBMotionSet(D_800F75E4_PiranhaPlantStarStealPeachBoard, 1, 0U);
        HuCharFaceMotionLink(*D_800F75E4_PiranhaPlantStarStealPeachBoard->omObj1->model, GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character, 0x81);
        MBStatusFaceReset(GwCommon.boardWork[GwCommon.boardWork[14]], 1);

        if (GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].stars < 99) {
            GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].stars++;
        }
        
        HuPrcSleep(0x24);
        CharFXPlay(0x443, GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character);
        HuPrcSleep(0x30);
        MBMusicPauseFadeUp();
        GwCommon.boardWork[GwCommon.boardWork[14]] = -1;
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }
    
}

void func_800F6FD4_PiranhaPlantStarStealPeachBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F74C4_PiranhaPlantStarStealPeachBoard();
        func_800F7348_PiranhaPlantStarStealPeachBoard();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F7020_PiranhaPlantStarStealPeachBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 0x10);
        arg0->func_ptr = &func_800F6FD4_PiranhaPlantStarStealPeachBoard;
    }
}

void func_800F7064_PiranhaPlantStarStealPeachBoard(void) {
    void* temp_s0;

    D_800F7500_PiranhaPlantStarStealPeachBoard = SprCreate(1, 5);
    temp_s0 = DataRead(0xA0101);
    D_800F7504_PiranhaPlantStarStealPeachBoard = SprAnimRead(temp_s0);
    DataClose(temp_s0);
    SprAnimSet(D_800F7500_PiranhaPlantStarStealPeachBoard, 0, D_800F7504_PiranhaPlantStarStealPeachBoard, 0);
    SprPrioSet(D_800F7500_PiranhaPlantStarStealPeachBoard, 0, 0x47F4);
    SprAttrSet(D_800F7500_PiranhaPlantStarStealPeachBoard, 0, 0x1000U);
    SprPosSet(D_800F7500_PiranhaPlantStarStealPeachBoard, 0, 0xA0, 0x78);
}

void func_800F7120_PiranhaPlantStarStealPeachBoard(void) {
    if (D_800F7500_PiranhaPlantStarStealPeachBoard != -1) {
        SprKill(D_800F7500_PiranhaPlantStarStealPeachBoard);
        D_800F7500_PiranhaPlantStarStealPeachBoard = -1;
    }
    if (D_800F7504_PiranhaPlantStarStealPeachBoard != -1) {
        SprAnimKill(D_800F7504_PiranhaPlantStarStealPeachBoard);
        D_800F7504_PiranhaPlantStarStealPeachBoard = -1;
    }
}

void func_800F718C_PiranhaPlantStarStealPeachBoard(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    D_800F74F0_PiranhaPlantStarStealPeachBoard = MBModelCreate(0xC, &D_800F75BC_PiranhaPlantStarStealPeachBoard);
    HuVecCopyXYZ(&D_800F74F0_PiranhaPlantStarStealPeachBoard->coords, D_800F7514_PiranhaPlantStarStealPeachBoard.x, D_800F7514_PiranhaPlantStarStealPeachBoard.y, D_800F7514_PiranhaPlantStarStealPeachBoard.z);
    HuVecCopyXYZ(&D_800F74F0_PiranhaPlantStarStealPeachBoard->rot, 1.0f, 0.0f, 0.0f);
    D_800F74F8_PiranhaPlantStarStealPeachBoard = MBModelCreate(0xB, NULL);
    D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.x = D_800F7544_PiranhaPlantStarStealPeachBoard.x;
    D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.y = D_800F7544_PiranhaPlantStarStealPeachBoard.y;
    D_800F74F8_PiranhaPlantStarStealPeachBoard->coords.z = D_800F7544_PiranhaPlantStarStealPeachBoard.z;
    MBVecDirGet(&D_800F74F8_PiranhaPlantStarStealPeachBoard->coords, &Hu3DCameraCur->pos, &D_800F74F8_PiranhaPlantStarStealPeachBoard->rot);
    D_800F75E4_PiranhaPlantStarStealPeachBoard = MBModelCreate(MBPlayerModelNoGet(D_800F75E0_PiranhaPlantStarStealPeachBoard), D_800F75A4_PiranhaPlantStarStealPeachBoard[GwPlayer[D_800F75E0_PiranhaPlantStarStealPeachBoard].character]);
    D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.x = D_800F752C_PiranhaPlantStarStealPeachBoard.x;
    D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.y = D_800F752C_PiranhaPlantStarStealPeachBoard.y;
    D_800F75E4_PiranhaPlantStarStealPeachBoard->coords.z = D_800F752C_PiranhaPlantStarStealPeachBoard.z;
    MBVecDirGet(&D_800F75E4_PiranhaPlantStarStealPeachBoard->coords, &D_800F74F0_PiranhaPlantStarStealPeachBoard->coords, &D_800F75E4_PiranhaPlantStarStealPeachBoard->rot);
    D_800F74F4_PiranhaPlantStarStealPeachBoard = MBModelCreate((GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character + 0x1D), NULL);
    D_800F74F4_PiranhaPlantStarStealPeachBoard->coords.x = D_800F7538_PiranhaPlantStarStealPeachBoard.x;
    D_800F74F4_PiranhaPlantStarStealPeachBoard->coords.y = D_800F7538_PiranhaPlantStarStealPeachBoard.y;
    D_800F74F4_PiranhaPlantStarStealPeachBoard->coords.z = D_800F7538_PiranhaPlantStarStealPeachBoard.z;
    D_800F74F4_PiranhaPlantStarStealPeachBoard->omObj1->rot.z = 10.0f;
}

void func_800F7348_PiranhaPlantStarStealPeachBoard(void) {
    MBModelKill(D_800F75E4_PiranhaPlantStarStealPeachBoard);
    MBModelKill(D_800F74F8_PiranhaPlantStarStealPeachBoard);
    
    if (D_800F74F0_PiranhaPlantStarStealPeachBoard != NULL) {
        MBModelKill(D_800F74F0_PiranhaPlantStarStealPeachBoard);
    }
    
    if (D_800F74F4_PiranhaPlantStarStealPeachBoard != NULL) {
        MBModelKill(D_800F74F4_PiranhaPlantStarStealPeachBoard);
    }
    
    if (D_800F74FC_PiranhaPlantStarStealPeachBoard != NULL) {
        MBModelKill(D_800F74FC_PiranhaPlantStarStealPeachBoard);
    }
    
    if (D_800F7510_PiranhaPlantStarStealPeachBoard != NULL) {
        MBTrailStop(D_800F7510_PiranhaPlantStarStealPeachBoard);
    }
    
    if (D_800F7508_PiranhaPlantStarStealPeachBoard != -1) {
        Hu3DModelKill(D_800F7508_PiranhaPlantStarStealPeachBoard);
    }
    
    if (D_800F750C_PiranhaPlantStarStealPeachBoard != -1) {
        Hu3DModelKill(D_800F750C_PiranhaPlantStarStealPeachBoard);
    }
    MBMotionEndShiftClose();
}

void func_800F741C_PiranhaPlantStarStealPeachBoard(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(9);
    func_800F7064_PiranhaPlantStarStealPeachBoard();
}

void func_800F74C4_PiranhaPlantStarStealPeachBoard(void) {
    MBBackKill();
    MBBackClose();
    func_800F7120_PiranhaPlantStarStealPeachBoard();
}
