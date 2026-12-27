#include "common.h"
#include "engine/process.h"

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_OvlCall);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_OvlCallInit);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_OvlCallExec);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_OvlEnd);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_RestartCall);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_SaveLoad);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_Init);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_Exit);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_StateInit);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_CameraFocusModeSet);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_CameraFocusModeGet);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_CameraFocusPosSet);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_CameraFocusProc);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_ExitProc);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_MainProc);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_Start);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_ExitOvlDataSet);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_ExitWorldSet);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_ExitEndSet);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_PlayerPosSave);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_PlayerPosLoad);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_FlagCheck);

INCLUDE_ASM("asm/nonmatchings/5CDB0", island_FlagSet);

void island_FlagClear(s32 flag) {
    GwQuest.mgFlag[flag / 8] &= ~(1 << flag % 8);
}