#include "common.h"

INCLUDE_ASM("asm/nonmatchings/engine/nnsched", InitScheduler);

INCLUDE_ASM("asm/nonmatchings/engine/nnsched", AddSchedulerClient);

INCLUDE_ASM("asm/nonmatchings/engine/nnsched", RemoveSchedulerClient);

INCLUDE_ASM("asm/nonmatchings/engine/nnsched", EventBroadcast);

INCLUDE_ASM("asm/nonmatchings/engine/nnsched", EventHandler);

INCLUDE_ASM("asm/nonmatchings/engine/nnsched", ScExecuteAudio);

INCLUDE_ASM("asm/nonmatchings/engine/nnsched", ScExecuteGraphics);
