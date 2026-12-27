#include "common.h"
#include "2888A0.h"

//is GwCommon.boardWork[18] the start of a u16 array for the data?
void func_800F65E0_FlowerLotteryPeachBoard(void) {
    D_800F78E0_FlowerLotteryPeachBoard = GwSystem.curPlayerIndex;
    if ((u32) ((u16)GwCommon.boardWork[18] - 1) >= 3U) {
        GwCommon.boardWork[18] = 4U;
        GwCommon.boardWork[19] = rand8() & 3 & 0xFF;
        GwCommon.boardWork[20] = GwCommon.boardWork[21] = GwCommon.boardWork[22] = GwCommon.boardWork[23] = -1;
    }
    omInitObjMan(50, 10);
    func_800F76EC_FlowerLotteryPeachBoard();
    func_800F744C_FlowerLotteryPeachBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(func_800F6A48_FlowerLotteryPeachBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F7320_FlowerLotteryPeachBoard);
    SetFadeInTypeAndTime(1, 0x10);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 100.0f, 100.0f, 300.0f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_FlowerLotteryPeachBoard/2888A0", func_800F6740_FlowerLotteryPeachBoard);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4B_FlowerLotteryPeachBoard/2888A0", D_800F78C0_FlowerLotteryPeachBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_FlowerLotteryPeachBoard/2888A0", func_800F6A48_FlowerLotteryPeachBoard);

void func_800F72D4_FlowerLotteryPeachBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F7794_FlowerLotteryPeachBoard();
        func_800F7658_FlowerLotteryPeachBoard();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F7320_FlowerLotteryPeachBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 0x10);
        arg0->func_ptr = &func_800F72D4_FlowerLotteryPeachBoard;
    }
}

void func_800F7364_FlowerLotteryPeachBoard(void) {
    void* temp_s0;

    D_800F78EC_FlowerLotteryPeachBoard = SprCreate(1, 5);
    temp_s0 = DataRead(0xA0101);
    D_800F78F0_FlowerLotteryPeachBoard = SprAnimRead(temp_s0);
    DataClose(temp_s0);
    SprAnimSet(D_800F78EE_FlowerLotteryPeachBoard[0], 0, D_800F78F2_FlowerLotteryPeachBoard, 0);
    SprPrioSet(D_800F78EE_FlowerLotteryPeachBoard[0], 0, 0x47F4);
    SprAttrSet(D_800F78EE_FlowerLotteryPeachBoard[0], 0, 0x1000U);
    SprPosSet(D_800F78EE_FlowerLotteryPeachBoard[0], 0, 0xA0, 0x78);
}

void func_800F7420_FlowerLotteryPeachBoard(void) {
    SprKill( D_800F78EE_FlowerLotteryPeachBoard[0]);
    SprAnimKill(D_800F78F2_FlowerLotteryPeachBoard);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4B_FlowerLotteryPeachBoard/2888A0", func_800F744C_FlowerLotteryPeachBoard);

void func_800F7658_FlowerLotteryPeachBoard(void) {
    s32 i;

    MBModelKill(D_800F78E8_FlowerLotteryPeachBoard);
    MBModelKill(D_800F78E4_FlowerLotteryPeachBoard);
    
    if (D_800F77C0_FlowerLotteryPeachBoard != NULL) {
        MBModelKill(D_800F77C0_FlowerLotteryPeachBoard);
    }
    
    for (i = 0; i < 4; i++) {
        if (D_800F77C4_FlowerLotteryPeachBoard[i] != NULL) {
            MBModelKill(D_800F77C4_FlowerLotteryPeachBoard[i]);
        }
    }
    MBMotionEndShiftClose();
    MBSprSlotKillAll();
}

void func_800F76EC_FlowerLotteryPeachBoard(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(9);
    func_800F7364_FlowerLotteryPeachBoard();
}

void func_800F7794_FlowerLotteryPeachBoard(void) {
    MBBackKill();
    MBBackClose();
    func_800F7420_FlowerLotteryPeachBoard();
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4B_FlowerLotteryPeachBoard/2888A0", D_800F78C8_FlowerLotteryPeachBoard);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4B_FlowerLotteryPeachBoard/2888A0", D_800F78CC_FlowerLotteryPeachBoard);
