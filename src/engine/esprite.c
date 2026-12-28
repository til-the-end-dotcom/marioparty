#include "common.h"
#include "engine/esprite.h"

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espInit);

s32 InitSprite(s32 arg0) {
    s16 temp_s0;
    void* temp_s1;

    temp_s1 = DataRead(arg0);
    temp_s0 = SprAnimRead(temp_s1);
    espFileTbl[espFileNum++] = temp_s0;
    HuMemDirectFree(temp_s1);
    return temp_s0;
}

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espFilePaletteScale);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espClose);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espMain);

void ShowBasicSprite(s32 arg0) {
    SprAttrReset(espData[arg0 & 0xFFFF].sprGrp, 0, 0x8000);
        //[arg0 & 0xFFFF] required to match for other calls to this function
        //perhaps an implicit declaration
}

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espDispOff);

void SetBasicSpritePos(s32 arg0, s16 arg1, s16 arg2) {
    EspData* spriteInstance = &espData[arg0 & 0xFFFF];
        //[arg0 & 0xFFFF] required to match for other calls to this function
        //perhaps an implicit declaration

    spriteInstance->x = arg1;
    spriteInstance->y = arg2;
}

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espTPLvlSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espAttrSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espPriSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espSpeedSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espImageSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espAnimFrameSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espAnimTypeSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espAttrGet);

void SetBasicSpriteSize(u16 arg0, f32 arg1, f32 arg2) {
    EspData* spriteInstance = &espData[arg0];
    
    SprScaleSet(spriteInstance->sprGrp, 0, arg1, arg2);
}

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espColorSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espTPLvlFadeSet);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espTPLvlFadeStop);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", InitEspriteSlot);

INCLUDE_ASM("asm/nonmatchings/engine/esprite", espKill);
