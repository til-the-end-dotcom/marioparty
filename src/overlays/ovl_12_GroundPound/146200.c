#include "GroundPound.h"

void func_800F65E0_GroundPound(void) {
    D_800FA26C_GroundPound = -1;
    Hu3DAnimInit(0x18);
    HmfSprInit(0x40);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    omInitObjMan(32, 0);
    omSysObjInit();
    func_800F9E80_GroundPound(2500.0f, 315.0f, 0.0f, 0.0f, -330.0f, 458.0f, 375.0f);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    Hu3DBackClearSet(0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &omOutView), 160);
    omAddObj(0, 0, 0, -1, &func_800F67E0_GroundPound);
    func_800F7FEC_GroundPound();
    D_800FA43C_GroundPound = omAddObj(8, 0xA, 0x64, -1, &func_800F8C20_GroundPound);
    omAddObj(0x2710, 0, 0, -1, &func_800F6EE4_GroundPound);
    SetFadeInTypeAndTime(0, 0x10);
    D_800FA262_GroundPound = 3;
    PlaySound(0x1A2);
}

void func_800F67E0_GroundPound(omObjData* arg0) {
    D_800FA260_GroundPound = 0;
    D_800FA266_GroundPound = 30;
    D_800FA268_GroundPound = 30;
    mgPlayStat = 0;
    arg0->func_ptr = &func_800F6814_GroundPound;
}

void func_800F6814_GroundPound(void) {
    if (omOvlChangeF != 1) {
        switch (D_800FA260_GroundPound) {
        case 0:
            func_800F6924_GroundPound();
            return;
        case 1:
            D_800FA268_GroundPound--;
            if (D_800FA268_GroundPound == 0) {
                if (D_800FA266_GroundPound != 0) {
                    D_800FA266_GroundPound--;
                    GMesTimerValueSet(D_800FA266_GroundPound);
                }
                D_800FA268_GroundPound = 30;
            }
            if (D_800FA266_GroundPound == 0 || D_800FA310_GroundPound != 0) {
                D_800FA260_GroundPound = 2;
                D_800FA264_GroundPound = 1;
                return;
            }
            break;
        case 2:
            func_800F6B0C_GroundPound();
            break;
        }
        
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_GroundPound/146200", func_800F6924_GroundPound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_GroundPound/146200", func_800F6A84_GroundPound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_GroundPound/146200", func_800F6B0C_GroundPound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_12_GroundPound/146200", func_800F6EE4_GroundPound);
