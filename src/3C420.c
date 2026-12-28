#include "common.h"

void* sMBArrowCreate() {
    Object* temp_v0_2;
    MBArrow* temp_v0;

    temp_v0 = MallocTemp(0x8);
    temp_v0->flags = 0;
    temp_v0_2 = MBModelCreate(0x24, NULL);
    temp_v0->obj = temp_v0_2;
    Hu3DModelAttrChange(*temp_v0_2->omObj1->model, 0x180, 0);
    Hu3DModelRemakeStatic(*temp_v0->obj->omObj1->model);
    Hu3DModelTaskModeSet(*temp_v0->obj->omObj1->model, 0x1400);
    return temp_v0;
}

void sMBArrowKill(MBArrow* arg0) {
    MBModelKill(arg0->obj);
    FreeTemp(arg0);
}

void MBArrowSelCreate() {
    MBArrowSel* temp_v0;

    temp_v0 = MallocTemp(0x6C);
    temp_v0->flags = 0;
    temp_v0->num = 0;
    temp_v0->arrows = 0;
    temp_v0->proc = 0;
    temp_v0->selected = 0;
    temp_v0->player = 0;
}

void MBArrowSelKill(MBArrowSel* arg0) {
    Process* temp_a0_2;
    s16 temp_v0;
    s32 var_s0;
    MBArrow** var_s1;
    MBArrow* temp_a0;

    temp_v0 = arg0->num;
    if (temp_v0 != 0) {
        var_s1 = arg0->arrows;
        for (var_s0 = 0; var_s0 < arg0->num; var_s0++) {
            temp_a0 = *var_s1;
            var_s1++;
            sMBArrowKill(temp_a0);
        }
        FreeTemp(arg0->arrows);
    }
    temp_a0_2 = arg0->proc;
    if (temp_a0_2 != NULL) {
        EndProcess(temp_a0_2);
    }
    FreeTemp(arg0);
}

void MBArrowSelAdd(MBArrowSel* arg0, s16* arg1, s16 arg2) {
    s16** temp_a0_2;
    s16** temp_v0;
    s16** temp_v0_2;
    s16** var_a0;
    s16** var_a1;
    s32 var_v1;
    u16 temp_a0;

    temp_a0 = arg0->num + 1;
    arg0->num = temp_a0;
    temp_v0 = MallocTemp((temp_a0 << 0x10) >> 0xE);
    temp_v0_2 = arg0->arrows;
    var_a0 = temp_v0;
    if (temp_v0_2 != NULL) {
        var_a1 = temp_v0_2;
        for (var_v1 = 0; var_v1 < (arg0->num - 1); var_v1++) {
            *var_a0 = *var_a1;
            var_a1++;
            var_a0++;
        }
    }
    *var_a0 = arg1;
    temp_a0_2 = arg0->arrows;
    if (temp_a0_2 != NULL) {
        FreeTemp(temp_a0_2);
    }
    arg0->arrows = temp_v0;
    *arg1 = arg2;
    if (arg2 & 1) {
        arg0->selected = arg0->num - 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/3C420", MBArrowSelRemove);

INCLUDE_ASM("asm/nonmatchings/3C420", MBArrowSelArrowGet);

INCLUDE_ASM("asm/nonmatchings/3C420", sMBArrowSelProc);

INCLUDE_ASM("asm/nonmatchings/3C420", MBArrowSelMesgSend);

INCLUDE_ASM("asm/nonmatchings/3C420", sMBArrowSelPadProc);

INCLUDE_ASM("asm/nonmatchings/3C420", MBArrowSelStart);

INCLUDE_ASM("asm/nonmatchings/3C420", DirectionPrompt);

INCLUDE_ASM("asm/nonmatchings/3C420", MBArrowPlace);

INCLUDE_ASM("asm/nonmatchings/3C420", sMBArrowSelSpacesCreate);
