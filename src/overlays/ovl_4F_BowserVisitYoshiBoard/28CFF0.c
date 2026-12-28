#include "common.h"
#include "28CFF0.h"

void func_800F65E0_BowserVisitYoshiBoard(void) {
    D_800F7620_BowserVisitYoshiBoard = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    func_800F744C_BowserVisitYoshiBoard();
    func_800F7264_BowserVisitYoshiBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(func_800F67F0_BowserVisitYoshiBoard, 0x300U, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F7218_BowserVisitYoshiBoard);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

void func_800F66BC_BowserVisitYoshiBoard(Object* arg0) {
    Hu3DExplodeSpinAngle = D_800F75F4_BowserVisitYoshiBoard;
    
    HmfModelObjAttrSet(*D_800F7628_BowserVisitYoshiBoard->omObj1->model, 0x22000, 0x20000);
    Hu3DModelExplodeSet(*D_800F7628_BowserVisitYoshiBoard->omObj1->model, D_800F75F8_BowserVisitYoshiBoard, D_800F75FC_BowserVisitYoshiBoard, 2);
    
    if (HmfPauseF == 0) {
        D_800F75F4_BowserVisitYoshiBoard += 39.0f;
        D_800F75F8_BowserVisitYoshiBoard = D_800F75F8_BowserVisitYoshiBoard + 0.05f;
        D_800F75FC_BowserVisitYoshiBoard = ((10.0f - D_800F75FC_BowserVisitYoshiBoard) / 30.0f) + D_800F75FC_BowserVisitYoshiBoard;
        if (D_800F75F8_BowserVisitYoshiBoard > 1.0f) {
            MBModelDispOff(D_800F7628_BowserVisitYoshiBoard);
            omDelObj(arg0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0", func_800F67F0_BowserVisitYoshiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0", func_800F705C_BowserVisitYoshiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0", func_800F71CC_BowserVisitYoshiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0", func_800F7218_BowserVisitYoshiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0", func_800F7264_BowserVisitYoshiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0", func_800F7400_BowserVisitYoshiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0", func_800F744C_BowserVisitYoshiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0", func_800F7500_BowserVisitYoshiBoard);
