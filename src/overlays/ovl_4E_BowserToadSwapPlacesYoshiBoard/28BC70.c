#include "engine/process.h"
#include "28BC70.h"

Object* D_800F7840_BowserToadSwapPlacesYoshiBoard = NULL;
Object* D_800F7844_BowserToadSwapPlacesYoshiBoard = NULL;
Object* D_800F7848_BowserToadSwapPlacesYoshiBoard = NULL;
Object* D_800F784C_BowserToadSwapPlacesYoshiBoard = NULL;
s32 D_800F7850_BowserToadSwapPlacesYoshiBoard = -1;
omObjData* D_800F7854_BowserToadSwapPlacesYoshiBoard = NULL;
Object* D_800F7858_BowserToadSwapPlacesYoshiBoard = NULL;
omObjData* D_800F785C_BowserToadSwapPlacesYoshiBoard = NULL;

Vec3f D_800F7860_BowserToadSwapPlacesYoshiBoard = {0.0f, 0.0f, 1120.0f};
Vec3f D_800F786C_BowserToadSwapPlacesYoshiBoard = {-250.0f, 0.0f, 80.0f};
Vec3f D_800F7878_BowserToadSwapPlacesYoshiBoard = {0.0f, -100.0f, -6000.0f};
Vec3f D_800F7884_BowserToadSwapPlacesYoshiBoard = {0.0f, 0.0f, 1120.0f};
Vec3f D_800F7890_BowserToadSwapPlacesYoshiBoard = {-6000.0f, 0.0f, -6000.0f};
Vec3f D_800F789C_BowserToadSwapPlacesYoshiBoard[] = {{-1500.0f, 0.0f, -2500.0f}, {-500.0f, 0.0f, -1500.0f}};
Vec3f D_800F78B4_BowserToadSwapPlacesYoshiBoard = {-2500.0f, 0.0f, -3500.0f};
Vec3f D_800F78C0_BowserToadSwapPlacesYoshiBoard = {700.0f, 0.0f, -6000.0f};
Vec3f D_800F78CC_BowserToadSwapPlacesYoshiBoard = {-300.0f, 0.0f, -300.0f};
Vec3f D_800F78D8_BowserToadSwapPlacesYoshiBoard = {0.0f, 0.0f, 1120.0f};
Vec3f D_800F78E4_BowserToadSwapPlacesYoshiBoard = {-800.0f, 0.0f, -300.0f};

s32 D_800F78F0_BowserToadSwapPlacesYoshiBoard[] = { 0x00000003, 0x000A0068, 0x000A006A, 0x000A006C }; //cheep cheep (probaby some type of struct)
s32 D_800F7900_BowserToadSwapPlacesYoshiBoard[] = { 0x00000002, 0x00070006, 0x00070008, 0x00000000 }; //toad

void func_800F65E0_BowserToadSwapPlacesYoshiBoard(void) {
    D_800F7960_BowserToadSwapPlacesYoshiBoard = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    func_800F7764_BowserToadSwapPlacesYoshiBoard();
    func_800F73C0_BowserToadSwapPlacesYoshiBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(func_800F67BC_BowserToadSwapPlacesYoshiBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F737C_BowserToadSwapPlacesYoshiBoard);
    SetFadeInTypeAndTime(4, 0x10);
}

void func_800F66B4_BowserToadSwapPlacesYoshiBoard(omObjData* arg0) {
    Hu3DModelObjVtxBlendEx(*D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->model, D_800F7850_BowserToadSwapPlacesYoshiBoard, arg0->trans.x, "pukuSa-bmerge1", "pukuSa-bmerge2", 0);
}

void func_800F6708_BowserToadSwapPlacesYoshiBoard(omObjData* arg0) {
    Object* temp_s0;

    temp_s0 = D_800F7858_BowserToadSwapPlacesYoshiBoard;
    temp_s0->rot.x = sinf(arg0->trans.x * ((M_PI/180)));
    temp_s0 = D_800F7858_BowserToadSwapPlacesYoshiBoard;
    temp_s0->rot.z = cosf(arg0->trans.x * ((M_PI/180)));
    arg0->trans.x += 5.0f;
    if (arg0->trans.x >= 360.0f) {
        arg0->trans.x -= 360.0f;
    }
}

void func_800F67BC_BowserToadSwapPlacesYoshiBoard(void) {
    Vec3f sp18 = {0.0f, 0.0f, 0.0f};
    Vec3f sp28 = {200.0f, 0.0f, 0.0f};
    omObjData* temp_s0;
    omObjData* temp_s0_2;
    s32 temp_s1, temp_s3, temp_s4;
    s32 i;
    s32 var_s2;

    MBEffSlotInit();
    temp_s3 = MBEffSlotCreate(0xA0146, 0xA);
    MBEffSlotScaleSet(temp_s3, 5.0f, 5.0f, 5.0f);
    temp_s4 = MBEffSlotCreate(0xA0148, 0x16);
    MBEffSlotScaleSet(temp_s4, 5.0f, 5.0f, 5.0f);
    MBMusicFadeDown();
    HuPrcSleep(0x1A);
    MBEffSlotStart(temp_s3, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.x - 100.0f, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.y + 100.0f, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.z + 1000.0f, 1);
    MBEffSlotStart(temp_s3, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.x + 100.0f, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.y + 100.0f, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.z + 1000.0f, 1);
    PlaySound(0xB2);
    MBTweenArcCreate(D_800F7848_BowserToadSwapPlacesYoshiBoard, &D_800F7884_BowserToadSwapPlacesYoshiBoard, 0x2D, &sp18);
    MBModelVelYZSet(D_800F7848_BowserToadSwapPlacesYoshiBoard, 30.0f, -1.3f);
    
    for (i = 0; i < 0x37; i++) {
        temp_s0 = D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1;
        temp_s0->rot.x = -sinf( ((i * 6) + 0x1E) * ((M_PI/180))) * 30.0f;
        if (i == 10) {
            MBTweenTurnCreate(0, &D_800F7878_BowserToadSwapPlacesYoshiBoard, 0x14, D_800F7840_BowserToadSwapPlacesYoshiBoard);
        }

        if (i == 0x2D) {
            PlaySound(0xAE);
        }

        if ((i < 0x2D) == 0) {
            D_800F7854_BowserToadSwapPlacesYoshiBoard->trans.x = 1.0f - ((i - 0x2D) / 10.0f);
            D_800F7840_BowserToadSwapPlacesYoshiBoard->coords.y += 5.0f;
            D_800F7840_BowserToadSwapPlacesYoshiBoard->flags |= 1;
            
        }
        HuPrcVSleep();
    }

    D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->rot.x = 0.0f;
    D_800F7854_BowserToadSwapPlacesYoshiBoard->trans.x = 0.0f;
    HuPrcSleep(0xA);
    HuVecCopyXYZ(&D_800F7840_BowserToadSwapPlacesYoshiBoard->xScale, 0.5f, 0.5f, 0.5f);
    MBTweenTurnCreate(0, &D_800F7890_BowserToadSwapPlacesYoshiBoard, 0x28, D_800F7848_BowserToadSwapPlacesYoshiBoard);
    MBTweenTurnCreate(0, &D_800F7890_BowserToadSwapPlacesYoshiBoard, 0x28, D_800F7840_BowserToadSwapPlacesYoshiBoard);
    
    for (i = 0, var_s2 = 0; i < 3;) {
        temp_s0_2 = D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1;
        temp_s0_2->rot.x = -sinf((var_s2 * ((M_PI/180)))) * 20.0f;
        temp_s0 = D_800F7840_BowserToadSwapPlacesYoshiBoard->omObj1;
        temp_s0->rot.x = -sinf((var_s2 * ((M_PI/180)))) * 20.0f;
        
        if (MBModelJumpCheck(D_800F7848_BowserToadSwapPlacesYoshiBoard) == 0) {
            if (i != 2) {
                MBModelVelYZSet(D_800F7848_BowserToadSwapPlacesYoshiBoard, 60.0f, -5.0f);
                MBModelVelYZSet(D_800F7840_BowserToadSwapPlacesYoshiBoard, 60.0f, -5.0f);
            }
            
            if (i == 0) {
                PlaySound(0xB0);
            }
            i++;
        }
        
        var_s2 += 0x28;
        HuPrcVSleep();
    }

    MBTweenArcCreate(D_800F7848_BowserToadSwapPlacesYoshiBoard, &D_800F7890_BowserToadSwapPlacesYoshiBoard, 0x2D, &sp18);
    MBModelVelYZSet(D_800F7848_BowserToadSwapPlacesYoshiBoard, 60.0f, -1.3f);
    MBTweenArcCreate(D_800F7840_BowserToadSwapPlacesYoshiBoard, &D_800F7890_BowserToadSwapPlacesYoshiBoard, 0x2D, &sp18);
    MBModelVelYZSet(D_800F7840_BowserToadSwapPlacesYoshiBoard, 60.0f, -1.3f);
    HuPrcSleep(0x14);
    MBTweenArcCreate(D_800F7844_BowserToadSwapPlacesYoshiBoard, &D_800F78CC_BowserToadSwapPlacesYoshiBoard, 0x2D, &sp28);
    MBTweenArcCreate(D_800F784C_BowserToadSwapPlacesYoshiBoard, &D_800F78CC_BowserToadSwapPlacesYoshiBoard, 0x2D, &sp28);
    
    for (i = 0; i < 0x2D; i++) {
        if (!(i & 1)) {
            MBEffSlotStart(temp_s3, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.x, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.y, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.z, 1);
            MBEffSlotStart(temp_s4, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.x, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.y, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.z, 4);
        }
        HuPrcVSleep();
    }

    D_800F7844_BowserToadSwapPlacesYoshiBoard->flags &= ~0x1;
    MBTweenMoveCreate(0, &D_800F78D8_BowserToadSwapPlacesYoshiBoard, 0x14, D_800F7844_BowserToadSwapPlacesYoshiBoard);
    MBTweenMoveCreate(0, &D_800F78E4_BowserToadSwapPlacesYoshiBoard, 5, D_800F784C_BowserToadSwapPlacesYoshiBoard);
    PlaySound(0xB5);
    MBModelVelYZSet(D_800F7844_BowserToadSwapPlacesYoshiBoard, 30.0f, -3.5f);

    for (i = 0; i < 5; i++) {
        MBEffSlotStart(temp_s3, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.x, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.y, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.z, 1);
        MBEffSlotStart(temp_s4, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.x, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.y, D_800F784C_BowserToadSwapPlacesYoshiBoard->coords.z, 4);
        HuPrcVSleep();        
    }

    MBModelDispOff(D_800F784C_BowserToadSwapPlacesYoshiBoard);
    HuPrcSleep(0xD);
    PlaySound(0xB7);
    HuPrcSleep(0xA);
    InitFadeOut(0, 4);
    HuPrcSleep(6);
    MBBackKill();
    MBModelKill(D_800F7844_BowserToadSwapPlacesYoshiBoard);
    MBModelKill(D_800F784C_BowserToadSwapPlacesYoshiBoard);
    D_800F7844_BowserToadSwapPlacesYoshiBoard = NULL;
    D_800F784C_BowserToadSwapPlacesYoshiBoard = NULL;
    HuPrcSleep(5);
    MBModelDispOn(D_800F7858_BowserToadSwapPlacesYoshiBoard);
    GwCommon.boardWork[5] = (GwCommon.boardWork[5] + 1) & 1;

    if (!(GwCommon.boardWork[5] & 1)) {
        LoadBackgroundIndex(0x16);
    } else {
        LoadBackgroundIndex(0x17);
    }
    
    SetFadeInTypeAndTime(0, 4);
    HuPrcSleep(4);
    HuVecCopyXYZ(&D_800F7840_BowserToadSwapPlacesYoshiBoard->xScale, 0.5f, 0.5f, 0.5f);
    D_800F7840_BowserToadSwapPlacesYoshiBoard->height = 80.0f;
    MBModelDispOn(D_800F7840_BowserToadSwapPlacesYoshiBoard);
    D_800F7848_BowserToadSwapPlacesYoshiBoard->flags |= 1;
    D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->rot.x = 0.0f;
    D_800F7840_BowserToadSwapPlacesYoshiBoard->omObj1->rot.x = 0.0f;
    HuVecCopyXYZ(&D_800F7848_BowserToadSwapPlacesYoshiBoard->coords, D_800F789C_BowserToadSwapPlacesYoshiBoard[0].x, D_800F789C_BowserToadSwapPlacesYoshiBoard[0].y, D_800F789C_BowserToadSwapPlacesYoshiBoard[0].z);
    MBVecDirGet(&D_800F7848_BowserToadSwapPlacesYoshiBoard->coords, &D_800F789C_BowserToadSwapPlacesYoshiBoard[1], &D_800F7848_BowserToadSwapPlacesYoshiBoard->rot);
    HuVecCopyXYZ(&D_800F7840_BowserToadSwapPlacesYoshiBoard->coords, D_800F789C_BowserToadSwapPlacesYoshiBoard[0].x, D_800F789C_BowserToadSwapPlacesYoshiBoard[0].y, D_800F789C_BowserToadSwapPlacesYoshiBoard[0].z);
    MBVecDirGet(&D_800F7840_BowserToadSwapPlacesYoshiBoard->coords, &D_800F789C_BowserToadSwapPlacesYoshiBoard[1], &D_800F7840_BowserToadSwapPlacesYoshiBoard->rot);
    MBTweenMoveCreate(0, &D_800F789C_BowserToadSwapPlacesYoshiBoard[1], 0xF, D_800F7848_BowserToadSwapPlacesYoshiBoard);
    MBTweenMoveCreate(0, &D_800F789C_BowserToadSwapPlacesYoshiBoard[1], 0xF, D_800F7840_BowserToadSwapPlacesYoshiBoard);

    for (i = 0; i < 15; i++) {
        MBEffSlotStart(temp_s3, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.x, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.y + 100.0f, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.z, 1);
        HuPrcVSleep();
    }

    D_800F7840_BowserToadSwapPlacesYoshiBoard->coords.y -= 30.0f;

    for (i = 0; i < 5; i++) {
        HuPrcVSleep();
    }
    
    Hu3DMotionAttrChange(*D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->model, 2, 1);

    for (i = 0; i >= -0x1E; i -= 2) {
        D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->rot.x = i;
        HuPrcVSleep();
    }
    
    HuPrcSleep(5);

    for (; i <= 0; i += 10) {
        D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->rot.x = i;
        D_800F7854_BowserToadSwapPlacesYoshiBoard->trans.x = (i / 30.0f) + 1.0f;
        HuPrcVSleep();
    }
    
    PlaySound(0xAC);
    MBMotionShiftSetQuick(D_800F7840_BowserToadSwapPlacesYoshiBoard, 0, 0);
    MBMotionEndShiftSet(D_800F7840_BowserToadSwapPlacesYoshiBoard, -1, 2);
    D_800F7840_BowserToadSwapPlacesYoshiBoard->flags &= ~0x1;
    MBVecDirGet(&D_800F7840_BowserToadSwapPlacesYoshiBoard->coords, &D_800F7860_BowserToadSwapPlacesYoshiBoard, &D_800F7840_BowserToadSwapPlacesYoshiBoard->rot);
    HuVecCopyXYZ(&D_800F7840_BowserToadSwapPlacesYoshiBoard->xScale, 0.5f, 0.5f, 0.5f);
    MBTweenMoveCreate(0, &D_800F7860_BowserToadSwapPlacesYoshiBoard, 0xA, D_800F7840_BowserToadSwapPlacesYoshiBoard);
    
    MBModelVelYZSet(D_800F7840_BowserToadSwapPlacesYoshiBoard, 10.0f, -3.0f);

    for (i = 0; i < 10; i++) {
        HuVecCopyXYZ(&D_800F7840_BowserToadSwapPlacesYoshiBoard->xScale, (i / 20.0f) + 0.5f, (i / 20.0f) + 0.5f, (i / 20.0f) + 0.5f);
        HuPrcVSleep();
    }
    
    HuVecCopyXYZ(&D_800F7840_BowserToadSwapPlacesYoshiBoard->xScale, 1.0f, 1.0f, 1.0f);
    MBTweenTurnCreate(0, Hu3DCameraCur, 0x1E, D_800F7840_BowserToadSwapPlacesYoshiBoard);
    Hu3DMotionAttrChange(*D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->model, 1, 2);
    MBTweenTurnCreate(0, &D_800F78B4_BowserToadSwapPlacesYoshiBoard, 0x14, D_800F7848_BowserToadSwapPlacesYoshiBoard);

    for (i = 0; i < 20; i++) {
        HuPrcVSleep();
    }
    
    MBTweenMoveCreate(0, &D_800F78B4_BowserToadSwapPlacesYoshiBoard, 0xA, D_800F7848_BowserToadSwapPlacesYoshiBoard);

    for (i = 0; i < 10; i++) {
        MBEffSlotStart(temp_s3, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.x, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.y + 100.0f, D_800F7848_BowserToadSwapPlacesYoshiBoard->coords.z, 1);
        HuPrcVSleep();
    }

    temp_s1 = CreateTextWindow(0x60, 0x3C, 0xB, 3);
    LoadStringIntoWindow(temp_s1, (void* )0x1C3, -1, -1);
    HuWinMesSpeedSet(temp_s1, 0);
    ShowTextWindow(temp_s1);
    sMBWinInputExec(temp_s1, D_800F7960_BowserToadSwapPlacesYoshiBoard);
    HideTextWindow(temp_s1);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}


void func_800F7330_BowserToadSwapPlacesYoshiBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F7818_BowserToadSwapPlacesYoshiBoard();
        func_800F7680_BowserToadSwapPlacesYoshiBoard();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F737C_BowserToadSwapPlacesYoshiBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(4, 16);
        arg0->func_ptr = &func_800F7330_BowserToadSwapPlacesYoshiBoard;
    }
}

void func_800F73C0_BowserToadSwapPlacesYoshiBoard(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    D_800F7844_BowserToadSwapPlacesYoshiBoard = MBModelCreate(6, &D_800F78F0_BowserToadSwapPlacesYoshiBoard);
    HuVecCopyXYZ(&D_800F7844_BowserToadSwapPlacesYoshiBoard->xScale, 1.5f, 1.5f, 1.5f);
    HuVecCopyXYZ(&D_800F7844_BowserToadSwapPlacesYoshiBoard->coords, D_800F78C0_BowserToadSwapPlacesYoshiBoard.x, D_800F78C0_BowserToadSwapPlacesYoshiBoard.y, D_800F78C0_BowserToadSwapPlacesYoshiBoard.z);
    D_800F7844_BowserToadSwapPlacesYoshiBoard->height = 130.0f;
    D_800F7844_BowserToadSwapPlacesYoshiBoard->flags |= 1;
    D_800F784C_BowserToadSwapPlacesYoshiBoard = MBModelCreate(0x70, NULL);
    HuVecCopyXYZ(&D_800F784C_BowserToadSwapPlacesYoshiBoard->coords, D_800F78C0_BowserToadSwapPlacesYoshiBoard.x, D_800F78C0_BowserToadSwapPlacesYoshiBoard.y, D_800F78C0_BowserToadSwapPlacesYoshiBoard.z);
    D_800F784C_BowserToadSwapPlacesYoshiBoard->height = 130.0f;
    D_800F7840_BowserToadSwapPlacesYoshiBoard = MBModelCreate(7, &D_800F7900_BowserToadSwapPlacesYoshiBoard);
    HuVecCopyXYZ(&D_800F7840_BowserToadSwapPlacesYoshiBoard->coords, D_800F7860_BowserToadSwapPlacesYoshiBoard.x, D_800F7860_BowserToadSwapPlacesYoshiBoard.y, D_800F7860_BowserToadSwapPlacesYoshiBoard.z);
    D_800F7848_BowserToadSwapPlacesYoshiBoard = MBModelCreate(0x5C, NULL);
    HuVecCopyXYZ(&D_800F7848_BowserToadSwapPlacesYoshiBoard->coords, D_800F7878_BowserToadSwapPlacesYoshiBoard.x, D_800F7878_BowserToadSwapPlacesYoshiBoard.y, D_800F7878_BowserToadSwapPlacesYoshiBoard.z);
    HmfModelObjAttrSet(*D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(*D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->model);
    D_800F7850_BowserToadSwapPlacesYoshiBoard = LoadFormFile(0xA00B1, 0x2AD) & 0xFFFF;
    HmfModelObjAttrSet(D_800F7850_BowserToadSwapPlacesYoshiBoard, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(D_800F7850_BowserToadSwapPlacesYoshiBoard);
    Hu3DModelVtxBufferCopy(*D_800F7848_BowserToadSwapPlacesYoshiBoard->omObj1->model);
    D_800F7854_BowserToadSwapPlacesYoshiBoard = omAddObj(0x1000, 0, 0, -1, &func_800F66B4_BowserToadSwapPlacesYoshiBoard);
    D_800F7854_BowserToadSwapPlacesYoshiBoard->trans.x = 1.0f;
    D_800F7858_BowserToadSwapPlacesYoshiBoard = MBModelCreate(0x71, NULL);
    HuVecCopyXYZ(&D_800F7858_BowserToadSwapPlacesYoshiBoard->coords, -1500.0f, 0.0f, -1500.0f);
    HuVecCopyXYZ(&D_800F7858_BowserToadSwapPlacesYoshiBoard->xScale, 5.0f, 1.0f, 5.0f);
    Hu3DModelAttrChange(*D_800F7858_BowserToadSwapPlacesYoshiBoard->omObj1->model, 0x80000, 0x80000);
    Hu3DModelRemakeStatic(*D_800F7858_BowserToadSwapPlacesYoshiBoard->omObj1->model);
    MBModelDispOff(D_800F7858_BowserToadSwapPlacesYoshiBoard);
    D_800F785C_BowserToadSwapPlacesYoshiBoard = omAddObj(0x1000, 0, 0, -1, &func_800F6708_BowserToadSwapPlacesYoshiBoard);
    D_800F785C_BowserToadSwapPlacesYoshiBoard->trans.x = 0.0f;
}

void func_800F7680_BowserToadSwapPlacesYoshiBoard(void) {
    if (D_800F7844_BowserToadSwapPlacesYoshiBoard != NULL) {
        MBModelKill(D_800F7844_BowserToadSwapPlacesYoshiBoard);
    }
    
    if (D_800F7848_BowserToadSwapPlacesYoshiBoard != NULL) {
        MBModelKill(D_800F7848_BowserToadSwapPlacesYoshiBoard);
    }
    
    if (D_800F7840_BowserToadSwapPlacesYoshiBoard != NULL) {
        MBModelKill(D_800F7840_BowserToadSwapPlacesYoshiBoard);
    }
    
    if (D_800F784C_BowserToadSwapPlacesYoshiBoard != NULL) {
        MBModelKill(D_800F784C_BowserToadSwapPlacesYoshiBoard);
    }

    if (D_800F7858_BowserToadSwapPlacesYoshiBoard != NULL) {
        MBModelKill(D_800F7858_BowserToadSwapPlacesYoshiBoard);
    }
    
    if (D_800F7850_BowserToadSwapPlacesYoshiBoard != -1) {
        Hu3DModelKill(D_800F7850_BowserToadSwapPlacesYoshiBoard);
    }
    
    if (D_800F7854_BowserToadSwapPlacesYoshiBoard != NULL) {
        omDelObj(D_800F7854_BowserToadSwapPlacesYoshiBoard);
    }

    if (D_800F785C_BowserToadSwapPlacesYoshiBoard != NULL) {
        omDelObj(D_800F785C_BowserToadSwapPlacesYoshiBoard);
    }
    
    MBMotionEndShiftClose();
}

void func_800F7764_BowserToadSwapPlacesYoshiBoard(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    if (GwCommon.boardWork[5] == 0) {
        LoadBackgroundIndex(0x16);
    } else {
        LoadBackgroundIndex(0x17);
    }
}

void func_800F7818_BowserToadSwapPlacesYoshiBoard(void) {
    MBBackKill();
    MBBackClose();
}
