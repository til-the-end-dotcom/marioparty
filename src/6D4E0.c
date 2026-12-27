#include "common.h"

#define mp1SpaceCharacter 0x10
#define mp1UnkCharacter 0x20

extern TextWindow* HuWinData;
extern s8 HuWinSizeBreakIgnoreF;
extern s8 HuWinComKeyWriteIdx;
extern s8 HuWinComKeyReadIdx;

void HuWinComKeyAdd(s16, s16, s16, s16, s32);

INCLUDE_ASM("asm/nonmatchings/6D4E0", RetraceCallbackVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", PRENMICallbackVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", _InitVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", InitVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", _ResetVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", ResetVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", _StartVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", StartVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", _StopVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", StopVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", _RepeatVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", RepeatVibrator);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinInit);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinCreate);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinFrameRound);

void LoadStringIntoWindow(s16 win_id, void* string_id, s16 a, s16 b) {
    void* text;
    s32 tempVar;
    TextWindow* textWindow = &HuWinData[win_id];

    if (textWindow->string != NULL) {
        if (textWindow->usingStringIDBool != 0) {
            HuStrFree(textWindow->string);
        }
    }
    
    textWindow->timer = 1;
    
    if ((u32) string_id > 0x80000000U) { //is a pointer
        textWindow->usingStringIDBool = 0;
        textWindow->stringPtr = string_id;
    } else {
        textWindow->usingStringIDBool = 1;
        text = HuStrRead((u32)string_id); //get string from index
        textWindow->string = text;
        textWindow->stringPtr = text;
    }
    
    if (!(a < 0)) {
        textWindow->cursorX = a;
    }
    
    else if (a == -2) {
        textWindow->cursorX = (textWindow->w - HuWinMesWidthGet(textWindow->stringPtr, textWindow->fontSize)) / 2;
    }
    
    if (b >= 0) {
        textWindow->cursorY = b;
    } else if (b == -2) {
        tempVar = -(textWindow->fontSize < 1);
        tempVar = (tempVar & 0x0C);
        textWindow->cursorY = (textWindow->h - (tempVar | 8)) / 2;
    }
    
    textWindow->stat = 1;
    textWindow->choiceNum = 0;
}

s16 HuWinStrLen(u8* arg0) {
    s16 var_a1 = 0;

    for (; *arg0 != 0; arg0++) {
        if ((*arg0 >= mp1UnkCharacter) | (*arg0 == mp1SpaceCharacter)) {
            var_a1 += 1;
        }
        
        if (((*arg0 + 0x80) & 0xFF) < 2U) {
            var_a1 -= 1;
        }
    }
    return var_a1;
}

s16 HuWinMesWidthGet(u8* arg0, s16 arg1) {
    s16 var_v1 = 0;

    for (; *arg0 != 0; arg0++) {
        if ((u8)(*arg0 + 0x80) >= 2) {
                var_v1 += (arg1 == 0) ? HuWinCharWidthTbl[*arg0] : HuWinSmallCharWidthTbl[*arg0];
        }
    }
    return var_v1;
}

void HuWinAttrChange(s16 arg0, s32 arg1, s32 arg2) {
    TextWindow* textWindow = &HuWinData[arg0];

    textWindow->attr &= ~arg1;
    textWindow->attr |= arg2;
}

void HuWinInsertMesSet(s16 arg0, void* arg1, s8 arg2) {
    TextWindow* textWindow = &HuWinData[arg0];

    if (textWindow->insertMes[arg2] != NULL) {
        if (textWindow->insertFreeF[arg2] != 0) {
            HuStrFree(textWindow->insertMes[arg2]);
        }
    }
    
    if (0x80000000U < (u32) arg1) { //if arg1 is stringID
        textWindow->insertFreeF[arg2] = 0;
        textWindow->insertMes[arg2] = arg1;
        return;
    }
    
    textWindow->insertFreeF[arg2] = 1;
    textWindow->insertMes[arg2] = HuStrRead((s32)arg1);
}

s16 HuWinSprAdd(s16 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4) {
    TextWindow* temp_s3 = &HuWinData[arg0];
    s16 temp_v0_3;
    s16 i;
    void* file;

    for (i = 12; i < 20; i++) {
       if (temp_s3->sprSlots[i] == -1) {
           break;
        }
    }

    if (i == 20) {
        return -1;
    }
 
    file = DataRead(arg1);
    temp_v0_3 = SprAnimRead(file);
    temp_s3->sprSlots[i] = temp_v0_3;
    HuMemDirectFree(file);
    SprAnimSet(temp_s3->sprGrp, i, temp_v0_3, arg4);
    SprPosSet(temp_s3->sprGrp, i, arg2, arg3);
    HuSprParentSet(temp_s3->sprGrp, i, 0);
    return i;
}

s16 HuWinChoiceSprAdd(s16 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4) {
    TextWindow* temp_s0 = &HuWinData[arg0];
    HuWinChoice* temp_v1;
    s32 temp_v0;

    temp_v0 = HuWinSprAdd(arg0, arg1, arg2, arg3, arg4);
    temp_v1 = &temp_s0->choices[temp_s0->choiceNum];
    temp_v1->x = arg2;
    temp_v1->y = arg3;
    temp_v1->w = 0;
    temp_v1->h = 0;
    temp_v1->stat = 1;
    temp_s0->choiceNum += 1;
    return temp_v0;
}

void HuWinFontSizeSet(s16 arg0, u8 arg1) {
    TextWindow* textWindow = &HuWinData[arg0];
    textWindow->fontSize = arg1;
}

TextWindow* HuWinPtrGet(s16 arg0) {
    return &HuWinData[arg0];
}

s16 HuWinSprIdGet(s16 arg0, s16 arg1) {
    TextWindow* textWindow = &HuWinData[arg0];
    return textWindow->sprSlots[arg1];
}

void HuWinPosSet(s16 arg0, s32 arg1, s16 arg2) {
    TextWindow* textWindow = &HuWinData[arg0];
    SprPosSet(textWindow->sprGrp, 0, arg1, arg2);
}

void HuWinScaleSet(s16 arg0, f32 arg1, f32 arg2) {
    TextWindow* temp_s1 = &HuWinData[arg0];
    s16 i;

    temp_s1->scaleX = arg1;
    temp_s1->scaleY = arg2;

    for (i = 0; i < 11; i++) {
        SprScaleSet(temp_s1->sprGrp, i, arg1, arg2);
    }
}

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinCenterPointSet);

void HuWinZRotSet(s16 arg0, f32 arg1) {
    TextWindow* textWindow = &HuWinData[arg0];
    SprRotSet(textWindow->sprGrp, 0, arg1);
}

void HuWinMesSpeedSet(s16 arg0, s32 arg1) {
    TextWindow* textWindow = &HuWinData[arg0];
    
    textWindow->speed = arg1;
    textWindow->charTime = arg1;
}

void HuWinPriSet(s16 arg0, s32 arg1) {
    TextWindow* temp_s1 = &HuWinData[arg0];
    s16 i;

    temp_s1->prio = arg1;

    for (i = 0; i < 20; i++) {
        SprPrioSet(temp_s1->sprGrp, i, arg1);
    }

    if (temp_s1->cursorSprRes != -1) {
        SprPrioSet(temp_s1->sprGrp, 11, (arg1 - 1));
    }
}

void HuWinBGTPLvlSet(s16 arg0, s16 arg1) {
    TextWindow* temp_s0 = &HuWinData[arg0];
    
    if (arg1 == 0) {
        SprAttrSet(temp_s0->sprGrp, 0, 0x8000);
    } else {
        SprAttrReset(temp_s0->sprGrp, 0, 0x8000);
    }
    
    HuSprAlphaSet(temp_s0->sprGrp, 0, arg1);
}

void HuWinMesTPLvlSet(s16 arg0, s32 arg1) {
    TextWindow* textWindow = &HuWinData[arg0];
    s16 i;

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(textWindow->sprGrp, i, arg1);
    }

    HuSprAlphaSet(textWindow->sprGrp, 0xA, (0xFF - arg1));
}

void HuWinMesColSet(s16 arg0, u8 arg1) {
    TextWindow* textWindow = &HuWinData[arg0];
    textWindow->color = arg1;
}

void HuWinMesPalFirstSet(s16 arg0, u8 arg1, u8 arg2, u8 arg3) {
    TextWindow* textWindow = &HuWinData[arg0];
    HuSprColorSet(textWindow->sprGrp, 1, arg1, arg2, arg3);
}

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinMesProc);

s32 HuWinCursorAdvance(TextWindow* arg0) {
    s32 var_v1;

    arg0->cursorX = (u16) (arg0->cursorX + (arg0->lastCharW + arg0->spaceX));
    
    if (HuWinLanguage == 0) {
        var_v1 = arg0->charW;
    } else if (arg0->fontSize == 8) {
        var_v1 = HuWinSmallCharWidthTbl[*arg0->stringPtr];
    } else {
        var_v1 = HuWinCharWidthTbl[*arg0->stringPtr];
    }
    
    if ((var_v1 + arg0->cursorX) > (arg0->textX + arg0->textW)) {
        if (*arg0->stringPtr >= 0x20) {
            return HuWinNewLine(arg0);
        }
    }
    return 1;
}

s32 HuWinNewLine(TextWindow* arg0) {
    arg0->cursorX = arg0->textX;
    arg0->cursorY = arg0->cursorY + (arg0->charH + arg0->spaceY);
    return ((arg0->cursorY + arg0->charH) > (arg0->textY + arg0->textH)) ^ 1;
}

void HuWinPageClear(TextWindow* arg0) {
    s16 i;
    
    for (i = 1; i < 10; i++) {
        if (arg0->layerPixels[i] != NULL) {
            memset(arg0->layerPixels[i], 0, (arg0->bufW * arg0->h) / 2);
        }
    }

    if (arg0->symbolPixels != NULL) {
        memset(arg0->symbolPixels, 0, arg0->w * arg0->h);
    }
    
    arg0->cursorX = arg0->textX;
    arg0->cursorY = arg0->textY;
    arg0->cursorStat = 0;
}

void sHuWinArrowProc(s16 arg0) {
    TextWindow* textWindow = &HuWinData[arg0];
    
    if ((HuWinTimer & 7) < 6) {
        HuWinCharDraw(arg0, 255, 0, textWindow->arrowX, textWindow->arrowY);
        HuWinCharDraw(arg0, 255, textWindow->defaultColor, (textWindow->arrowX - 1), (textWindow->arrowY - 1));
        return;
    }
    
    HuWinCharErase(arg0, (textWindow->arrowX - 1), (textWindow->arrowY - 1), (textWindow->charW + 1), textWindow->charH + 1);
}

void HuWinMesClear(s16 win_id) {
    HuWinPageClear(&HuWinData[win_id]);
}

void HuWinSizeIgnoreBreaks(void) {
    HuWinSizeBreakIgnoreF = 1;
}

INCLUDE_ASM("asm/nonmatchings/6D4E0", sHuWinScrollProc);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinCharDraw);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinCharErase);

INCLUDE_ASM("asm/nonmatchings/6D4E0", sHuWinLayerGet);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinProc);

s16 HuWinStatGet(s16 arg0) {
    return HuWinData[arg0].stat;
}

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinChoiceWait);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinChoiceProc);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinCursorProc);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinKill);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinAllKill);

void HuWinComKeyWait(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4) {
    HuWinComKeyAdd(-(~arg0 == 0), -(~arg1 == 0), -(~arg2 == 0), -(~arg3 == 0), arg4);
    HuWinComKeyAdd(arg0, arg1, arg2, arg3, 1);
}

void HuWinComKeyGet(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    HuWinComKeyAdd(arg0, arg1, arg2, arg3, 1);
}

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinComKeyAdd);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinComKeyRead);

void HuWinComKeyReset(void) {
    HuWinComKeyWriteIdx = 0;
    HuWinComKeyReadIdx = 0;
}

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinPadButtonGet);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinCharIndexGet);

u8 HuWinCharIndexGet(u8*);

void HuWinStrConvert(u8* arg0, u8* arg1) {
    for (; *arg1 != 0; arg0++, arg1 += 2) {
        *arg0 = HuWinCharIndexGet(arg1);
    }
    *arg0 = 0;
}

void HuWinBGColSet(s16 arg0, u8 arg1, u8 arg2, u8 arg3) {
    TextWindow* textWindow = &HuWinData[arg0];
    
    textWindow->bgR = arg1;
    textWindow->bgG = arg2;
    textWindow->bgB = arg3;
    HuSprColorSet(textWindow->sprGrp, 0, arg1, arg2, arg3);
}

void HuWinPadMaskSet(s16 arg0, s32 arg1) {
    TextWindow* temp_v1 = &HuWinData[arg0];

    temp_v1->padMask = (temp_v1->padMask & 0xF0) | arg1;
}

void HuWinDispOff(s16 arg0) {
    TextWindow* textWindow = &HuWinData[arg0];
    s16 i;

    for (i = 0; i < 10; i++) {
        if (textWindow->layerPixels[i] != NULL) {
            SprAttrSet(textWindow->sprGrp, i, 0x8000);
        }
    }
    
    if (textWindow->symbolPixels != NULL) {
        SprAttrSet(textWindow->sprGrp, 0xA, 0x8000);
    }
    
    if (textWindow->cursorSprRes != -1) {
        SprAttrSet(textWindow->sprGrp, 0xB, 0x8000);
    }
    
    textWindow->attr |= 8;
}

void HuWinDispOn(s16 arg0) {
    TextWindow* textWindow = &HuWinData[arg0];
    s16 i;

    for (i = 0; i < 10; i++) {
        if (textWindow->layerPixels[i] != NULL) {
            SprAttrReset(textWindow->sprGrp, i, 0x8000);
        }
    }
    
    if (textWindow->symbolPixels != NULL) {
        SprAttrReset(textWindow->sprGrp, 0xA, 0x8000);
    }
    
    if (textWindow->cursorSprRes != -1) {
        SprAttrReset(textWindow->sprGrp, 0xB, 0x8000);
    }
    
    textWindow->attr &= ~0x8;
}

void HuWinInputLockSet(s16 arg0, s32 arg1) {
    TextWindow* textWindow = &HuWinData[arg0];

    if (arg1 != 0) {
        textWindow->attr |= 0x10;
    } else {
        textWindow->attr &= ~0x10;
    }
}

void HuWinChoiceDisable(s32 arg0, s16 arg1) {
    TextWindow* textWindow = &HuWinData[arg0];
    textWindow->choices[arg1].stat = 2;
}

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinColorTblSet);

s16 HuWinChoiceNoGet(s32 arg0) {
    return HuWinData[arg0].choiceNo;
}

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinStrStripBreaks);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinInsertMesSetStrip);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinStyledCreate);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinStyledOpen);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinStyledDispOn);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinStyledClose);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinStyledTPLvlSet);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinStyledKill);

INCLUDE_ASM("asm/nonmatchings/6D4E0", HuWinStyledPriSet);

INCLUDE_RODATA("asm/nonmatchings/6D4E0", D_800CB750);

INCLUDE_RODATA("asm/nonmatchings/6D4E0", D_800CB774);

INCLUDE_RODATA("asm/nonmatchings/6D4E0", D_800CB798);

INCLUDE_RODATA("asm/nonmatchings/6D4E0", D_800CB7BC);
