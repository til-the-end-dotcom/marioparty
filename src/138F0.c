#include "common.h"

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudMgrInit);

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudMgrStart);

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudMgrStop);

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudThreadProc);

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudFrameBuild);

void HuAudFrameDone(void) {
}

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudDmaCallback);

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudDmaNew);

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudDmaClean);

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudSchedClientSet);

INCLUDE_ASM("asm/nonmatchings/138F0", HuAudTaskBuild);
