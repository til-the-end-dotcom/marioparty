#include "common.h"

void HmfSprInit(s16 arg0) {
    s16 i;
    HmfSprModel* temp_v1;

    HmfSprMax = arg0;
    for (i = 0; i < Hu3DBufNum; i++) {
        *(&HmfSprBufTbl + i) = HuMemAllocTag(arg0 << 7, 0x7530);
        *(&HmfSprGfxBufTbl + i) = HuMemAllocTag(arg0 << 8, 0x7530);
    }
    HmfSprData = HuMemAllocTag(arg0 * 0x24, 0x7530);
    for (i = 0; i < arg0; i++) {
        temp_v1 = &HmfSprData[i];
        temp_v1->model = -1;
    }
    HmfSprInitF = 1;
    HmfSprBufferSet();
}

void HmfSprBufferSet() {
    u8 temp_v0;

    if (HmfSprInitF != 0) {
        temp_v0 = Hu3DBufNo;
        HmfSprVtxP = *(&HmfSprBufTbl + temp_v0);
        HmfSprGfxP = *(&HmfSprGfxBufTbl + temp_v0);
    }
}

INCLUDE_ASM("asm/nonmatchings/1EA70", HmfSprModelCreate);

u16 HmfSprModelLink(s16 index, s32 arg1) {
    s16 temp_v0;

    temp_v0 = HmfSprModelCreate((void*) -1, HmfModelData[HmfSprData[index].model].attr, arg1);
    HmfSprData[temp_v0].texture = HmfSprData[index].texture;
    return temp_v0;
}

void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2) {
    HmfSprModel* temp_v1;

    temp_v1 = &HmfSprData[index];
    temp_v1->attr = temp_v1->attr & ~arg1;
    temp_v1->attr = arg2 | temp_v1->attr;
}

void HmfSprFrameSet(s16 index, u16 arg1) {
    HmfSprData[index].frameNo = arg1;
}

u16 HmfSprFrameGet(s16 index) {
    return HmfSprData[index].frameNo;
}

void HmfSprAlphaSet(s16 index, u8 arg1) {
    s32 unk_var;

    if (index != -1) {
        HmfSprData[index].alpha = arg1;
        unk_var = (arg1 != 0xFF) << 0x10;
        HmfModelObjAttrSet(HmfSprData[index].model, 0x10000, unk_var);
    }
}

void HmfSprColorSet(s16 index, u8 arg1, u8 arg2, u8 arg3) {
    if (index != -1) {
        HmfSprData[index].r = arg1;
        HmfSprData[index].g = arg2;
        HmfSprData[index].b = arg3;
    }
}

void HmfSprRestart(s16 index) {
    HmfSprModel* temp_v1;

    temp_v1 = &HmfSprData[index];
    temp_v1->elapsed = 0;
    temp_v1->frameNo = 0;
    temp_v1->attr = temp_v1->attr & 0xFF7F;
    Hu3DModelAttrChange(temp_v1->model, 4, 0);
}

void HmfSprColorFadeSet(s16 index, s8 arg1, s8 arg2, s8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8) {
    if (index != -1) {
        HmfSprAttrChange(index, 0x40, 0x40);
        HmfSprData[index].startR = arg1;
        HmfSprData[index].startG = arg2;
        HmfSprData[index].startB = arg3;
        HmfSprData[index].startA = arg4;
        HmfSprData[index].endR = arg5;
        HmfSprData[index].endG = arg6;
        HmfSprData[index].endB = arg7;
        HmfSprData[index].endA = arg8;
    }
}

void HmfSprColorKeySet(s16 index, s32 arg1) {
    if (index != -1) {
        HmfSprAttrChange(index, 0x40, 0x40);
        HmfSprData[index].colorKeys = arg1;
        HmfSprData[index].colorKeyTime = 0;
        HmfSprData[index].colorKeyNo = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/1EA70", HmfSprExec);

void HmfSprKill(s32 index) {
    if (HmfSprInitF != 0) {
        if ((u16) HmfSprData[index].texture != 0xFFFF) {
            HuAnimDataRelease(HmfSprData[index].texture);
        }
        Hu3DModelKill(HmfSprData[index].model);
        HmfSprData[index].model = -1;
    }
}

void HmfSprClose() {
    s16 i;

    if (HmfSprInitF != 0) {
        for (i = 0; i < HmfSprMax; i++) {
            if (HmfSprData[i].model != -1) {
                HuAnimDataRelease(HmfSprData[i].texture);
            }
        }
        HuMemDelayedFreeAllWithTag(0x7530);
        HmfSprInitF = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/1EA70", Hu3DMotionBake);

INCLUDE_ASM("asm/nonmatchings/1EA70", Hu3DMotionObjBake);

INCLUDE_ASM("asm/nonmatchings/1EA70", Hu3DMotionBakeMain);

INCLUDE_ASM("asm/nonmatchings/1EA70", hotRopeJump_MotionBakeNode);

INCLUDE_ASM("asm/nonmatchings/1EA70", Hu3DMotionBakeSet);

INCLUDE_ASM("asm/nonmatchings/1EA70", Hu3DMotionBakeMtxGet);

INCLUDE_ASM("asm/nonmatchings/1EA70", Hu3DMotionBakeKill);

INCLUDE_ASM("asm/nonmatchings/1EA70", Hu3DObjMtxHookCreate);

INCLUDE_ASM("asm/nonmatchings/1EA70", sObjMtxHookExec);

INCLUDE_ASM("asm/nonmatchings/1EA70", Hu3DModelObjLink);

void Hu3DModelTPLvlSet(s16 index, u8 arg1) {
    s16 i;
    HmfData* temp_a3;

    temp_a3 = HmfModelData[index].hmf;
    for (i = 0; i < temp_a3->objNum; i++) {
        temp_a3->objs[i].tpLvl = arg1;
    }
}

void Hu3DModelColorChangeInit(s16 index) {
    s16 i;
    HmfMaterial* temp_v1;
    HmfData* temp_s0;

    temp_s0 = HmfModelData[index].hmf;
    HmfModelObjAttrSet(index, 0x110000, 0x110000);
    for (i = 0; i < temp_s0->matNum; i++) {
        temp_s0->materials[i].tpLvl = 0xFF;
        temp_v1 = &temp_s0->materials[i];
        temp_v1->attr = temp_v1->attr | 5;
    }
    Hu3DModelRemakeStatic(index);
}

INCLUDE_ASM("asm/nonmatchings/1EA70", HuEffPoolCreate);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuEffPoolKill);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuEffPoolUpdate);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuEffPoolStart);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuEffPoolWaitSet);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuEffPoolScaleSet);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuEffPoolColorSet);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuCharFaceMotionLoad);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuCharFaceDataNoGet);

INCLUDE_ASM("asm/nonmatchings/1EA70", HuCharFaceMotionLink);

INCLUDE_ASM("asm/nonmatchings/1EA70", MgHitEffInit);

void MgHitEffMain() {
    HuEffPoolUpdate(HuHitEffPool);
}

INCLUDE_ASM("asm/nonmatchings/1EA70", MgHitEffStart);
