#include "engine/process.h"
#include "293260.h"

Vec3f D_800F6DB0_BowserToadSwapPlacesMarioBoard = {0.0f, -190.0f, -500.0f};
Vec3f D_800F6DBC_BowserToadSwapPlacesMarioBoard = {0.0f, -190.0f, -500.0f};

s32 D_800F6DC8_BowserToadSwapPlacesMarioBoard[] = {0x00000001, 0x000A006A};
s32 D_800F6DD0_BowserToadSwapPlacesMarioBoard[] = {0x00000001, 0x00070004};

void func_800F65E0_BowserToadSwapPlacesMarioBoard(void) {
    D_800F6DF0_BowserToadSwapPlacesMarioBoard = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    func_800F6CE8_BowserToadSwapPlacesMarioBoard();
    func_800F6B1C_BowserToadSwapPlacesMarioBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    omAddPrcObj(func_800F692C_BowserToadSwapPlacesMarioBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F6AC8_BowserToadSwapPlacesMarioBoard);
    SetFadeInTypeAndTime(4, 16);
}

//very odd need for temps?
void func_800F66AC_BowserToadSwapPlacesMarioBoard(f32 arg0) {
    Object* temp_s0;
    Object* var_s0;
    Vec3f* temp;

    if (GwCommon.boardWork[0] != 0) {
        temp_s0 = D_800F6DF4_BowserToadSwapPlacesMarioBoard;
        temp = &D_800F6DBC_BowserToadSwapPlacesMarioBoard;
        temp_s0->coords.x = temp->x + (sinf(arg0 * (M_PI/180)) * 200.0f);
        temp_s0 = D_800F6DF4_BowserToadSwapPlacesMarioBoard;
        temp_s0->coords.z = (cosf(arg0 * (M_PI/180)) * 200.0f) + D_800F6DBC_BowserToadSwapPlacesMarioBoard.z;
        temp_s0 = D_800F6DF4_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.x = sinf(arg0 * (M_PI/180));
        temp_s0 = D_800F6DF4_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.z = cosf(arg0 * (M_PI/180));
        temp_s0 = D_800F6DFC_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.x = sinf(arg0 * (M_PI/180));
        temp_s0 = D_800F6DFC_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.z = cosf(arg0 * (M_PI/180));
        temp_s0 = D_800F6DF8_BowserToadSwapPlacesMarioBoard;
        temp_s0->coords.x = temp->x - (sinf(arg0 * (M_PI/180)) * 200.0f);
        temp_s0 = D_800F6DF8_BowserToadSwapPlacesMarioBoard;
        temp_s0->coords.z = temp->z - (cosf(arg0 * (M_PI/180)) * 200.0f);
        temp_s0 = D_800F6DF8_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.x = -sinf(arg0 * (M_PI/180));
        var_s0 = D_800F6DF8_BowserToadSwapPlacesMarioBoard;
        var_s0->rot.z = -cosf(arg0 * (M_PI/180));
    } else {
        temp_s0 = D_800F6DF8_BowserToadSwapPlacesMarioBoard;
        temp = &D_800F6DBC_BowserToadSwapPlacesMarioBoard;
        temp_s0->coords.x = (sinf(arg0 * (M_PI/180)) * 200.0f) + temp->x;
        temp_s0 = D_800F6DF8_BowserToadSwapPlacesMarioBoard;
        temp_s0->coords.z = (cosf(arg0 * (M_PI/180)) * 200.0f) + D_800F6DBC_BowserToadSwapPlacesMarioBoard.z;
        temp_s0 = D_800F6DF8_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.x = sinf(arg0 * (M_PI/180));
        temp_s0 = D_800F6DF8_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.z = cosf(arg0 * (M_PI/180));
        temp_s0 = D_800F6DFC_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.x = sinf(arg0 * (M_PI/180));
        temp_s0 = D_800F6DFC_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.z = cosf(arg0 * (M_PI/180));
        temp_s0 = D_800F6DF4_BowserToadSwapPlacesMarioBoard;
        temp_s0->coords.x = temp->x - (sinf(arg0 * (M_PI/180)) * 200.0f);
        temp_s0 = D_800F6DF4_BowserToadSwapPlacesMarioBoard;
        temp_s0->coords.z = D_800F6DBC_BowserToadSwapPlacesMarioBoard.z - (cosf(arg0 * (M_PI/180)) * 200.0f);
        temp_s0 = D_800F6DF4_BowserToadSwapPlacesMarioBoard;
        temp_s0->rot.x = -sinf(arg0 * (M_PI/180));
        var_s0 = D_800F6DF4_BowserToadSwapPlacesMarioBoard;
        var_s0->rot.z = -cosf(arg0 * (M_PI/180));
    }
}

void func_800F692C_BowserToadSwapPlacesMarioBoard(void) {
    s32 i;
    f32 var_f20;
    
    HuPrcSleep(26);
    PlaySound(226);

    if (GwCommon.boardWork[0] != 0) {
        PlaySound(1131);
    } else {
        PlaySound(1127);
    }
    
    for (var_f20 = 0.0f; var_f20 >= -180.0f; var_f20 -= 5.0f) {
        func_800F66AC_BowserToadSwapPlacesMarioBoard(var_f20);
        HuPrcVSleep();
    }

    PlaySound(228);
    
    GwCommon.boardWork[0] = (GwCommon.boardWork[0] + 1) & 1;
    
    if (GwCommon.boardWork[0] == 0) {
        PlaySound(1126);
        MBMotionSet(D_800F6DF8_BowserToadSwapPlacesMarioBoard, 0, 2);
        
        for (i = 0; i < 2; i++) {
            MBModelVelYZSet(D_800F6DF8_BowserToadSwapPlacesMarioBoard, 40.0f, -5.0f);
            MBModelJumpWait(D_800F6DF8_BowserToadSwapPlacesMarioBoard);            
        }

    } else {
        PlaySound(1130);
        MBMotionSet(D_800F6DF4_BowserToadSwapPlacesMarioBoard, 0, 2);
        HuPrcSleep(40);
    }
    
    omSysExitReq = 1;
    
    while(1) {
        HuPrcVSleep();
    }
    
}

void func_800F6A84_BowserToadSwapPlacesMarioBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F6D88_BowserToadSwapPlacesMarioBoard();
        func_800F6CB0_BowserToadSwapPlacesMarioBoard();
        MBStatusClose();
        omOvlReturnEx(1);
    }
}

void func_800F6AC8_BowserToadSwapPlacesMarioBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        if (GwCommon.boardWork[0] != 0) {
            InitFadeOut(3, 16);
        } else {
            InitFadeOut(2, 16);
        }
        arg0->func_ptr = &func_800F6A84_BowserToadSwapPlacesMarioBoard;
    }
}

void func_800F6B1C_BowserToadSwapPlacesMarioBoard(void) {
    MBModelInit();
    D_800F6DFC_BowserToadSwapPlacesMarioBoard = MBModelCreate(20, NULL);
    VEC3F_COPY_TO_OBJ(D_800F6DFC_BowserToadSwapPlacesMarioBoard, D_800F6DB0_BowserToadSwapPlacesMarioBoard);
    D_800F6DFC_BowserToadSwapPlacesMarioBoard->xScale = D_800F6DFC_BowserToadSwapPlacesMarioBoard->yScale = D_800F6DFC_BowserToadSwapPlacesMarioBoard->zScale = 1.5f;
    Hu3DModelTaskModeSet(*D_800F6DFC_BowserToadSwapPlacesMarioBoard->omObj1->model, 0);
    D_800F6DF4_BowserToadSwapPlacesMarioBoard = MBModelCreate(108, D_800F6DC8_BowserToadSwapPlacesMarioBoard);
    D_800F6DF4_BowserToadSwapPlacesMarioBoard->coords.x = D_800F6DBC_BowserToadSwapPlacesMarioBoard.x;
    D_800F6DF4_BowserToadSwapPlacesMarioBoard->coords.y = D_800F6DBC_BowserToadSwapPlacesMarioBoard.y;
    D_800F6DF4_BowserToadSwapPlacesMarioBoard->coords.z = D_800F6DBC_BowserToadSwapPlacesMarioBoard.z + 200.0f;
    D_800F6DF4_BowserToadSwapPlacesMarioBoard->xScale = D_800F6DF4_BowserToadSwapPlacesMarioBoard->yScale = D_800F6DF4_BowserToadSwapPlacesMarioBoard->zScale = 1.5f;
    D_800F6DF8_BowserToadSwapPlacesMarioBoard = MBModelCreate(7, D_800F6DD0_BowserToadSwapPlacesMarioBoard);
    D_800F6DF8_BowserToadSwapPlacesMarioBoard->coords.x = D_800F6DBC_BowserToadSwapPlacesMarioBoard.x;
    D_800F6DF8_BowserToadSwapPlacesMarioBoard->coords.y = D_800F6DBC_BowserToadSwapPlacesMarioBoard.y;
    D_800F6DF8_BowserToadSwapPlacesMarioBoard->coords.z = D_800F6DBC_BowserToadSwapPlacesMarioBoard.z + 200.0f;
    Hu3DModelAttrChange(*D_800F6DF4_BowserToadSwapPlacesMarioBoard->omObj2->model, 0x180, 0x80);
    Hu3DModelAttrChange(*D_800F6DF8_BowserToadSwapPlacesMarioBoard->omObj2->model, 0x180, 0x80);
    Hu3DModelRemakeStatic(*D_800F6DF4_BowserToadSwapPlacesMarioBoard->omObj2->model);
    Hu3DModelRemakeStatic(*D_800F6DF8_BowserToadSwapPlacesMarioBoard->omObj2->model);
    func_800F66AC_BowserToadSwapPlacesMarioBoard(0);
}

void func_800F6CB0_BowserToadSwapPlacesMarioBoard(void) {
    MBModelKill(D_800F6DF4_BowserToadSwapPlacesMarioBoard);
    MBModelKill(D_800F6DF8_BowserToadSwapPlacesMarioBoard);
    MBModelKill(D_800F6DFC_BowserToadSwapPlacesMarioBoard);
}


void func_800F6CE8_BowserToadSwapPlacesMarioBoard(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(51);
}

void func_800F6D88_BowserToadSwapPlacesMarioBoard(void) {
    MBBackKill();
    MBBackClose();
}

