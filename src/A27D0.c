#include "common.h"

typedef struct unkTesting { //unk struct of 0x28 size
    char unk_00[0x28];
} unkTesting; //sizeof 0x28
void HuGuLookAtBasisVF(s32, s32, unkTesting*);

INCLUDE_ASM("asm/nonmatchings/A27D0", HuGuLookAtReflectBasisVF);

void HuGuLookAtVF(s32 arg0, s32 arg1) {
    unkTesting sp10;

    HuGuLookAtBasisVF(arg0, arg1, &sp10);
}