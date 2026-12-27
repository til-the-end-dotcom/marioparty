#include "common.h"
#include "engine/process.h"

void func_800F6EEC_BowserVisitEternalStar(void);
void func_800F7030_BowserVisitEternalStar(void);
void func_800F66BC_BowserVisitEternalStar(void);
void func_800F6DD4_BowserVisitEternalStar(void);
void func_800F6F90_BowserVisitEternalStar(void);
void func_800F6D88_BowserVisitEternalStar(omObjData*);
void sMBWinInputExec(s32, u8);
void MBStatusFaceReset(u8, s32);

Object* D_800F7060_BowserVisitEternalStar = NULL;
s32 D_800F7064_BowserVisitEternalStar = -1;
s32 D_800F7068_BowserVisitEternalStar = -1;
void* D_800F706C_BowserVisitEternalStar = NULL;

Vec3f D_800F7070_BowserVisitEternalStar = {-115.0f, 0.0f, 1120.0f};
Vec3f D_800F707C_BowserVisitEternalStar = {115.0f, 0.0f, 1520.0f};

s32 D_800F7088_BowserVisitEternalStar[] = {0x00000004, 0x000A0068, 0x000A006A, 0x000A006C, 0x000A006B};
s32 D_800F709C_BowserVisitEternalStar[] = {0x00000002, 0x0001000A, 0x0001003E};
s32 D_800F70A8_BowserVisitEternalStar[] = {0x00000002, 0x0002000A, 0x0002003E};
s32 D_800F70B4_BowserVisitEternalStar[] = {0x00000002, 0x0006000A, 0x0006003E};
s32 D_800F70C0_BowserVisitEternalStar[] = {0x00000002, 0x0003000A, 0x0003003E};
s32 D_800F70CC_BowserVisitEternalStar[] = {0x00000002, 0x0004000A, 0x0004003E};
s32 D_800F70D8_BowserVisitEternalStar[] = {0x00000002, 0x0005000A, 0x0005003E};
s32* D_800F70E4_BowserVisitEternalStar[] = {D_800F709C_BowserVisitEternalStar, D_800F70A8_BowserVisitEternalStar, D_800F70B4_BowserVisitEternalStar, D_800F70C0_BowserVisitEternalStar, D_800F70CC_BowserVisitEternalStar, D_800F70D8_BowserVisitEternalStar};

//bss
extern u8 D_800F7110_BowserVisitEternalStar;
extern Object* D_800F7114_BowserVisitEternalStar;
extern Object* D_800F7118_BowserVisitEternalStar;

void func_800F65E0_BowserVisitEternalStar(void) {
    D_800F7110_BowserVisitEternalStar = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    func_800F6F90_BowserVisitEternalStar();
    func_800F6DD4_BowserVisitEternalStar();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(func_800F66BC_BowserVisitEternalStar, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F6D88_BowserVisitEternalStar);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

void func_800F66BC_BowserVisitEternalStar(void) {
    char sp10;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f22;
    f32 var_f24;
    s32 var_s2;
    s32 var_s1_3;
    Object* temp_s0_4;
    omObjData* tempStruct04;
    s32 windowID;
    s32 temp;

    HuPrcSleep(0x10);
    PlaySound(0x46A);
    HuPrcSleep(0xA);

    if (GwPlayer[D_800F7110_BowserVisitEternalStar].stars != 0) {
        windowID = CreateTextWindow(0x28, 0x28, 0x15, 3);
        LoadStringIntoWindow(windowID, (void* )0x1F8, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7110_BowserVisitEternalStar);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(D_800F7114_BowserVisitEternalStar, 3, 0);
        HuPrcSleep(15);
        PlaySound(0x6C);
        HuPrcSleep(5);
        MBMotionSet(D_800F7118_BowserVisitEternalStar, 0, 0);
        D_800F7068_BowserVisitEternalStar = LoadFormFile(0x1E, 0x6B9);
        var_s1_3 = 0;
        Hu3DModelPosSet(D_800F7068_BowserVisitEternalStar, D_800F7118_BowserVisitEternalStar->coords.x, D_800F7118_BowserVisitEternalStar->coords.y, D_800F7118_BowserVisitEternalStar->coords.z);
        Hu3DModelScaleSet(D_800F7068_BowserVisitEternalStar, 0.5f, 0.5f, 0.5f);
        MBStatusFaceReset(D_800F7110_BowserVisitEternalStar, 2);
        GwPlayer[D_800F7110_BowserVisitEternalStar].stars--;
        MBPlayerVibrateSet(D_800F7110_BowserVisitEternalStar, 6);
        CharFXPlayPlayer(0x44A, D_800F7110_BowserVisitEternalStar);
        PlaySound(0x79);
        D_800F7060_BowserVisitEternalStar = MBModelCreate(0x25, 0);
        D_800F7060_BowserVisitEternalStar->coords.x = D_800F707C_BowserVisitEternalStar.x;
        D_800F7060_BowserVisitEternalStar->coords.y = D_800F707C_BowserVisitEternalStar.y + 200.0f;
        D_800F7060_BowserVisitEternalStar->coords.z = D_800F707C_BowserVisitEternalStar.z;
        tempStruct04 = D_800F7060_BowserVisitEternalStar->omObj1;
        tempStruct04->rot.x = 90.0f;
        D_800F7060_BowserVisitEternalStar->xScale = D_800F7060_BowserVisitEternalStar->yScale = D_800F7060_BowserVisitEternalStar->zScale = 0.5f;
        D_800F706C_BowserVisitEternalStar = MBTrailCreate(D_800F7060_BowserVisitEternalStar, 0);
        var_f24 = 0.0f;
        var_f22 = 7.0f;
        do {
            temp_s0_4 = D_800F7060_BowserVisitEternalStar;
            temp_s0_4->coords.y = D_800F707C_BowserVisitEternalStar.y + 200.0f + (f32) (var_s1_3 / 2);
            temp_f20 = var_s1_3 * 5 * (M_PI/180);
            temp_s0_4->coords.x = (sinf(temp_f20) * var_f22) + D_800F707C_BowserVisitEternalStar.x;
            temp_s0_4 = D_800F7060_BowserVisitEternalStar;
            temp_s0_4->coords.z = (cosf(temp_f20) * var_f22) + D_800F707C_BowserVisitEternalStar.z;
            temp_s0_4 = D_800F7060_BowserVisitEternalStar;
            temp_f20_2 = var_f24 * (M_PI/180);
            temp_s0_4->rot.x = sinf(temp_f20_2);
            temp_s0_4 = D_800F7060_BowserVisitEternalStar;
            temp_s0_4->rot.z = cosf(temp_f20_2);
            HuPrcVSleep();
            if (var_s1_3 == 0x4B) {
                MBMotionSet(D_800F7114_BowserVisitEternalStar, 1, 0);
                MBMotionEndShiftSet(D_800F7114_BowserVisitEternalStar, 0, 2);
                PlaySound(0x9E);
                D_800F7064_BowserVisitEternalStar = LoadFormFile(0x1D, 0x6B9);
                Hu3DModelPosSet(D_800F7064_BowserVisitEternalStar, D_800F7118_BowserVisitEternalStar->coords.x, D_800F7118_BowserVisitEternalStar->coords.y, D_800F7118_BowserVisitEternalStar->coords.z);
            }
            var_s1_3 += 5;
            var_f24 += 10.0f;
            var_f22 += 0.0f;
        } while (var_s1_3 < 0x15F);
        MBModelKill(D_800F7060_BowserVisitEternalStar);
        D_800F7060_BowserVisitEternalStar = NULL;
        MBTrailStop(D_800F706C_BowserVisitEternalStar);
        D_800F706C_BowserVisitEternalStar = NULL;
        windowID = CreateTextWindow(0x3C, 0x28, 0x0F, 2);
        LoadStringIntoWindow(windowID, (void*)0x1F9, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x469);
        sMBWinInputExec(windowID, D_800F7110_BowserVisitEternalStar);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(D_800F7114_BowserVisitEternalStar, 2, 0);
        HuPrcSleep(30);     
    }

    else if (GwPlayer[D_800F7110_BowserVisitEternalStar].coins == 0) {
        windowID = CreateTextWindow(0x3C, 0x28, 0x14, 3);
        LoadStringIntoWindow(windowID, (void* )0x1FB, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7110_BowserVisitEternalStar);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(D_800F7114_BowserVisitEternalStar, 2, 0);
        HuPrcSleep(30);
    } else {
        windowID = CreateTextWindow(0x28, 0x28, 0x15, 3);
        temp = GwPlayer[D_800F7110_BowserVisitEternalStar].coins;
        
        if (temp < 20) {
            var_s2 = temp;
        } else {
            var_s2 = 20;
        }
        
        sprintf(&sp10, "%d", var_s2);
        HuWinInsertMesSet(windowID, &sp10, 0);
        LoadStringIntoWindow(windowID, (void*)0x1FA, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7110_BowserVisitEternalStar);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(D_800F7114_BowserVisitEternalStar, 3, 0);
        HuPrcSleep(15);
        PlaySound(0x6C);
        HuPrcSleep(5);
        MBMotionShiftSetQuick(D_800F7118_BowserVisitEternalStar, 1, 0);
    
        MBCoinTakeCreate(D_800F7110_BowserVisitEternalStar, -var_s2);
        MBPlayerVibrateSet(D_800F7110_BowserVisitEternalStar, 5);
    
        CharFXPlayPlayer(0x44A, D_800F7110_BowserVisitEternalStar);
        HuPrcSleep(30);
        MBMotionSet(D_800F7114_BowserVisitEternalStar, 1, 0);
        MBMotionEndShiftSet(D_800F7114_BowserVisitEternalStar, 0, 2);
        HuPrcSleep(30);
        windowID = CreateTextWindow(0x3C, 0x28, 0x0F, 2);
        LoadStringIntoWindow(windowID, (void*)0x1F9, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x469);
        sMBWinInputExec(windowID, D_800F7110_BowserVisitEternalStar);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(D_800F7114_BowserVisitEternalStar, 2, 0);
        HuPrcSleep(30);        
    }

    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void func_800F6D3C_BowserVisitEternalStar(void) {
    if (WipeStatGet() == 0) {
        func_800F7030_BowserVisitEternalStar();
        func_800F6EEC_BowserVisitEternalStar();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F6D88_BowserVisitEternalStar(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 0x10);
        HuAudSeqFadeOut(0x20);
        arg0->func_ptr = &func_800F6D3C_BowserVisitEternalStar;
    }
}

void func_800F6DD4_BowserVisitEternalStar(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    D_800F7114_BowserVisitEternalStar = MBModelCreate(6, &D_800F7088_BowserVisitEternalStar);
    D_800F7114_BowserVisitEternalStar->coords.x = D_800F7070_BowserVisitEternalStar.x;
    D_800F7114_BowserVisitEternalStar->coords.y = D_800F7070_BowserVisitEternalStar.y;
    D_800F7114_BowserVisitEternalStar->coords.z = D_800F7070_BowserVisitEternalStar.z;
    D_800F7114_BowserVisitEternalStar->zScale = 1.5f;
    D_800F7114_BowserVisitEternalStar->yScale = 1.5f;
    D_800F7114_BowserVisitEternalStar->xScale = 1.5f;
    D_800F7118_BowserVisitEternalStar = MBModelCreate(MBPlayerModelNoGet(D_800F7110_BowserVisitEternalStar), D_800F70E4_BowserVisitEternalStar[GwPlayer[D_800F7110_BowserVisitEternalStar].character]);
    D_800F7118_BowserVisitEternalStar->coords.x = D_800F707C_BowserVisitEternalStar.x;
    D_800F7118_BowserVisitEternalStar->coords.y = D_800F707C_BowserVisitEternalStar.y;
    D_800F7118_BowserVisitEternalStar->coords.z = D_800F707C_BowserVisitEternalStar.z;
    MBVecDirGet(&D_800F7118_BowserVisitEternalStar->coords, &D_800F7114_BowserVisitEternalStar->coords, &D_800F7118_BowserVisitEternalStar->rot);
    MBVecDirGet(&D_800F7114_BowserVisitEternalStar->coords, &D_800F7118_BowserVisitEternalStar->coords, &D_800F7114_BowserVisitEternalStar->rot);
}

void func_800F6EEC_BowserVisitEternalStar(void) {
    MBModelKill(D_800F7118_BowserVisitEternalStar);
    MBModelKill(D_800F7114_BowserVisitEternalStar);

    if (D_800F7060_BowserVisitEternalStar != NULL) {
        MBModelKill(D_800F7060_BowserVisitEternalStar);
    }

    if (D_800F706C_BowserVisitEternalStar != NULL) {
        MBTrailStop(D_800F706C_BowserVisitEternalStar);
    }
    
    if (D_800F7064_BowserVisitEternalStar != -1) {
        Hu3DModelKill(D_800F7064_BowserVisitEternalStar);
    }
    
    if (D_800F7068_BowserVisitEternalStar != -1) {
        Hu3DModelKill(D_800F7068_BowserVisitEternalStar);
    }
    
    MBMotionEndShiftClose();
}

void func_800F6F90_BowserVisitEternalStar(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x46);
}

void func_800F7030_BowserVisitEternalStar(void) {
    MBBackKill();
    MBBackClose();
}
