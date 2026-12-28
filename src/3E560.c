#include "common.h"

INCLUDE_ASM("asm/nonmatchings/3E560", sMBMotionUseInit);

INCLUDE_ASM("asm/nonmatchings/3E560", MBMotionLock);

INCLUDE_ASM("asm/nonmatchings/3E560", MBMotionFileCreate);

INCLUDE_ASM("asm/nonmatchings/3E560", MBMotionKill);

INCLUDE_ASM("asm/nonmatchings/3E560", sMBMotionLink);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelInit);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelClose);

INCLUDE_ASM("asm/nonmatchings/3E560", sMBModelAlloc);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelCreate);

INCLUDE_ASM("asm/nonmatchings/3E560", sMBModelMain);

INCLUDE_ASM("asm/nonmatchings/3E560", sMBModelShadowMain);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelTempAllocFree);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelIDSet);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelParamCreate);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelAttrSetDispOn);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelDispOn);

void MBModelAttrSetDispOff(Object* arg0) {
    Hu3DModelAttrChange(*arg0->omObj1->model, 4, 4);
    if (arg0->omObj2 != NULL) {
        Hu3DModelAttrChange(*arg0->omObj2->model, 4, 4);
    }
}

void MBModelDispOff(Object* arg0) {
    MBModelAttrSetDispOff(arg0);
    arg0->flags &= ~8;
}

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelKill);

INCLUDE_ASM("asm/nonmatchings/3E560", MBModelCheck);

INCLUDE_ASM("asm/nonmatchings/3E560", MBMotionSet);

INCLUDE_ASM("asm/nonmatchings/3E560", MBMotionShiftSet);

INCLUDE_ASM("asm/nonmatchings/3E560", MBMotionCheck);
