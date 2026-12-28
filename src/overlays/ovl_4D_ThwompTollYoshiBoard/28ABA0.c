#include "common.h"
#include "28ABA0.h"

void func_800F65E0_ThwompTollYoshiBoard(void) {
    D_800F76B0_ThwompTollYoshiBoard = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    func_800F7550_ThwompTollYoshiBoard();
    func_800F741C_ThwompTollYoshiBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&func_800F6A98_ThwompTollYoshiBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F73BC_ThwompTollYoshiBoard);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_ThwompTollYoshiBoard/28ABA0", func_800F66D0_ThwompTollYoshiBoard);

s32 func_800F68C8_ThwompTollYoshiBoard(void) { //slightly odd match with assignments in elseif statement
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = MBRand(100.0f);
    if ((GwCommon.boardWork[GwCommon.boardWork[2]] + 40) < GwPlayer[D_800F76B0_ThwompTollYoshiBoard].coins) {
        if (GwPlayer[D_800F76B0_ThwompTollYoshiBoard].cpu_difficulty_copy == 0) {
            var_v0 = 1;
            if (temp_v0 >= 80) {
                var_v0 = (-(temp_v0 >= 95) & 3) | 2;
            }
        } else {
            if (temp_v0 >= 60) {
                if (temp_v0 < 80) {
                    var_v0 = 2;
                } else {
                    var_v0 = 4;
                    if (temp_v0 < 90) {
                        var_v0 = 3;
                    }
                }
            } else {
                var_v0 = 1;
            }   
        }

    } else {
        if ((GwCommon.boardWork[GwCommon.boardWork[2]] + 20) < GwPlayer[D_800F76B0_ThwompTollYoshiBoard].coins) {
            if (GwPlayer[D_800F76B0_ThwompTollYoshiBoard].cpu_difficulty_copy != 0) {
                if (temp_v0 >= 70) {
                    var_v0 = (-(temp_v0 >= 90) & 3) | 2;
                } else {
                    var_v0 = 1;
                }
            } else {
                var_v0 = 1;
                if (temp_v0 >= 80) {
                    var_v0 = (-(temp_v0 >= 95) & 3) | 2;
                }
            }
        } else if ((GwPlayer[D_800F76B0_ThwompTollYoshiBoard].cpu_difficulty_copy == 0) || (var_v0 = temp_v0 < 95, ((temp_v0 < 80) != 0))) {
            var_v0 = 1;
        } else {
            var_v0 = (-(temp_v0 >= 95) & 3) | 2;
        }
    }
    
    var_v0 += GwCommon.boardWork[GwCommon.boardWork[2]];
    
    if (var_v0 >= 51) {
        var_v0 = 50;
    }
    
    if (GwPlayer[D_800F76B0_ThwompTollYoshiBoard].coins < var_v0) {
        var_v0 = GwPlayer[D_800F76B0_ThwompTollYoshiBoard].coins;
    }
    
    return var_v0;
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4D_ThwompTollYoshiBoard/28ABA0", D_800F7690_ThwompTollYoshiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4D_ThwompTollYoshiBoard/28ABA0", func_800F6A98_ThwompTollYoshiBoard);

void func_800F7340_ThwompTollYoshiBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F75F0_ThwompTollYoshiBoard();
        func_800F7524_ThwompTollYoshiBoard();
        MBStatusClose();
        HuWinAllKill();
        if (D_800F7620_ThwompTollYoshiBoard == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x4D, D_800F7622_ThwompTollYoshiBoard);
    }
}

void func_800F73BC_ThwompTollYoshiBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        if (D_800F7620_ThwompTollYoshiBoard != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        arg0->func_ptr = &func_800F7340_ThwompTollYoshiBoard;
    }
}

void func_800F741C_ThwompTollYoshiBoard(void) {
    MBModelInit();
    D_800F76B4_ThwompTollYoshiBoard = MBModelCreate(13, NULL);
    D_800F76B4_ThwompTollYoshiBoard->coords.x = D_800F7624_ThwompTollYoshiBoard.x;
    D_800F76B4_ThwompTollYoshiBoard->coords.y = D_800F7624_ThwompTollYoshiBoard.y;
    D_800F76B4_ThwompTollYoshiBoard->coords.z = D_800F7624_ThwompTollYoshiBoard.z;
    HuVecCopyXYZ(&D_800F76B4_ThwompTollYoshiBoard->xScale, 2.0f, 2.0f, 2.0f);
    D_800F76B8_ThwompTollYoshiBoard = MBModelCreate(MBPlayerModelNoGet(D_800F76B0_ThwompTollYoshiBoard), D_800F7678_ThwompTollYoshiBoard[GwPlayer[D_800F76B0_ThwompTollYoshiBoard].character]);
    D_800F76B8_ThwompTollYoshiBoard->coords.x = D_800F7630_ThwompTollYoshiBoard.x;
    D_800F76B8_ThwompTollYoshiBoard->coords.y = D_800F7630_ThwompTollYoshiBoard.y;
    D_800F76B8_ThwompTollYoshiBoard->coords.z = D_800F7630_ThwompTollYoshiBoard.z;
    MBVecDirGet(&D_800F76B8_ThwompTollYoshiBoard->coords, &D_800F76B4_ThwompTollYoshiBoard->coords, &D_800F76B8_ThwompTollYoshiBoard->rot);
    MBVecDirGet(&D_800F76B4_ThwompTollYoshiBoard->coords, &D_800F76B8_ThwompTollYoshiBoard->coords, &D_800F76B4_ThwompTollYoshiBoard->rot);
}

void func_800F7524_ThwompTollYoshiBoard(void) {
    MBModelKill(D_800F76B8_ThwompTollYoshiBoard);
    MBModelKill(D_800F76B4_ThwompTollYoshiBoard);
}

void func_800F7550_ThwompTollYoshiBoard(void) {
    omCameraInit(1);
    ScissorSet(0U, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0U, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x15);
}

void func_800F75F0_ThwompTollYoshiBoard(void) {
    MBBackKill();
    MBBackClose();
}
