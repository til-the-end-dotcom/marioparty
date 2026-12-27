#include "common.h"

INCLUDE_ASM("asm/nonmatchings/59510", MBPlayerVibrate);

INCLUDE_ASM("asm/nonmatchings/59510", sMBPlayerVibrateProc);

INCLUDE_ASM("asm/nonmatchings/59510", MBPlayerVibrateObjCreate);

INCLUDE_ASM("asm/nonmatchings/59510", MBPlayerVibrateObjKill);

INCLUDE_ASM("asm/nonmatchings/59510", sMBMapScrollArrowCreate);

INCLUDE_ASM("asm/nonmatchings/59510", sMBMapScrollArrowKill);

INCLUDE_ASM("asm/nonmatchings/59510", sMBMapScrollArrowDispSet);

INCLUDE_ASM("asm/nonmatchings/59510", sMBMapScrollPlayerCreate);

INCLUDE_ASM("asm/nonmatchings/59510", sMBMapScrollPlayerKill);

INCLUDE_ASM("asm/nonmatchings/59510", sMBMapScrollStart);

INCLUDE_ASM("asm/nonmatchings/59510", sMBMapScrollEnd);

INCLUDE_ASM("asm/nonmatchings/59510", sMBMapScrollProc);

//TODO: typing of arg is strange
void MBItemSelExec(void* arg0) { 
    Process* process;
    Process* process_child;

    HuWinPauseF = 1;
    omAllPause();
    process = HuPrcCurrentGet();
    process_child = omAddPrcObj(sMBMapScrollProc, 0x1005U, 0, 0);
    process_child->user_data = arg0;
    omPrcSetStatBit(process_child, 0x80);
    HuPrcChildLink(process, process_child);
    HuPrcChildWatch();
    omAllResume();
    HuWinPauseF = 0;
}

