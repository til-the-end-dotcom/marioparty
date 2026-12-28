#include "GrabBag.h"

void func_800F65E0_GrabBag(void) {
    Hu3DAnimInit(0x10);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x10);
    omInitObjMan(0x14, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    MgPlayStatInitSet();
    Center.x = -10.0f;
    Center.y = 0.0f;
    Center.z = -105.0f;
    CRot.x = -36.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1880.0f;
    func_800F66F8_GrabBag();
    func_800F7260_GrabBag();
    func_800F67BC_GrabBag();
    func_800F6C08_GrabBag();
    func_800F7680_GrabBag();
    Hu3DBGColorSet(0, 0, 0);
    SetFadeInTypeAndTime(0, 0x10);
}


void func_800F66F8_GrabBag(void) {
    s16 temp_v0;

    omCameraInit(1);
    temp_v0 = omCameraViewAdd();
    ScissorSet(temp_v0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(temp_v0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(temp_v0, 30.0f, 80.0f, 8000.0f);
}


void func_800F67BC_GrabBag(void) {
}


INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_GrabBag/1837D0", func_800F67C4_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_GrabBag/1837D0", func_800F69D4_GrabBag);


void func_800F6C08_GrabBag(void) {
    s32 i;

    MgObjNum = 0;
    for (i = 0; i < ARRAY_COUNT(MgObjs); i++) {
        MgObjs[MgObjNum++] = omAddObj(3, 2, 0, -1, func_800F6C98_GrabBag);
    }
}


INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_GrabBag/1837D0", func_800F6C98_GrabBag);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1C_GrabBag/1837D0", func_800F6E90_GrabBag);
