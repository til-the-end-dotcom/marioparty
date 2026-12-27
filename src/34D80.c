#include "common.h"
#include "engine/mallocblock.h"

typedef struct unk34D80Struct40 {
    /* 0x00 */ char unk_00[9];
    /* 0x09 */ s8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18[1]; // unknown array size
} unk34D80Struct40; //sizeof unknown

typedef struct unk34D80Struct60 {
    char unk_00[8];
    s16 unk_08;
    char unk_0A[6];
} unk34D80Struct60; //sizeof 0x10

typedef struct unk34D80Struct80 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ char unk_01;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ unk34D80Struct60** unk_04;
    /* 0x08 */ u8* unk_08;
    /* 0x0C */ s16* unk_0C;
    /* 0x10 */ s32* unk_10;
    /* 0x14 */ char unk_14[4];
} unk34D80Struct80; //sizeof 0x18

s16 HmfRecordIndexFind(HmfData*, s16);
u8* HmfChunkFind(s32, u8*, u8*);
u8* HmfChunkNext(u8*);
s16 Hu3DMotionLoad(HmfData*, u8*, s16);
s32 Hu3DMotionChunkRead(unk34D80Struct80*, HmfData*);
s32 Hu3DMotionTrackRead(unk34D80Struct80*, s16, u8*);
s32 Hu3DMotionColorRead(HmfData*, s16, u8*);
s32 Hu3DMotionFileRead(unk34D80Struct80*, unk34D80Struct40*);

extern u16 Hu3DMotionTimeNum;
extern u16 Hu3DMotionValueNum;
extern unk34D80Struct80* Hu3DMotionData;
extern s16 Hu3DMotionMemTag;

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionInit);

s16 Hu3DMotionEntry(u8* arg0, HmfData* arg1) {
    s16 i;

    for (i = 0; i < 128; i++) {
        if (Hu3DMotionData[i].unk_02 == -1) {
            break;
        }
    }

    if (i == 128) {
        return -1;
    }

    if (Hu3DMotionLoad(arg1, arg0, i) != 0) {
        if (arg1 == NULL) {
            return i;
        }
        arg1->motionTime = 0;
        return i;
    }

    return -1;
}

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionFileEntry);

s16 Hu3DMotionLoad(HmfData* arg0, u8* arg1, s16 arg2) {
    unk34D80Struct40* temp_v0;
    s32 temp_s0;
    s32* var_a1;

    var_a1 = (s32*) arg1;

    Hu3DMotionMemTag = arg2 + 10356;
    Hu3DMotionData[arg2].unk_00 = 0;

    if (arg0 != NULL) {
        return Hu3DMotionChunkRead(&Hu3DMotionData[arg2], arg0) != 0;
    }

    temp_s0 = var_a1[1] + 4;
    temp_v0 = HuMemAllocTag(temp_s0, Hu3DMotionMemTag);

    HuMemCopy(arg1, temp_v0, temp_s0);
    Hu3DMotionFileRead(&Hu3DMotionData[arg2], temp_v0);

    return 1;
}

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionKill);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionAllKill);

s32 Hu3DMotionChunkRead(unk34D80Struct80* arg0, HmfData* arg1) {
    HmfColorAnim* temp_v0;
    unk34D80Struct60* sp14;
    s16 sp1E;
    s16 sp26;
    s16 sp2E;
    s16 sp36;
    s16 var_s0;
    s16 var_s5;
    s16 var_s6;
    s16 temp_a0;
    s16 temp_s3;
    s32* sp3C;
    s16* sp44;
    u8* var_s1;
    u8* var_s2;
    s16 i;

    var_s1 = arg1->chunks;
    var_s0 = 0;
    sp2E = 0;

    while (TRUE) {
        var_s1 = HmfChunkFind(0x4D544E31, var_s1, arg1->fileEnd);
        if (var_s1 == NULL) {
            break;
        }

        var_s0 += var_s1[10];
        sp2E++;

        var_s1 = HmfChunkNext(var_s1 + 4);
    }

    if (var_s0 == 0) {
        return 0;
    }

    arg0->unk_04 = HuMemAllocTag(var_s0 * sizeof(unk34D80Struct60*), Hu3DMotionMemTag);
    arg0->unk_08 = HuMemAllocTag(var_s0 * sizeof(u8), Hu3DMotionMemTag);
    sp44 = arg0->unk_0C = HuMemAllocTag(4096 * sizeof(s16), Hu3DMotionMemTag);
    sp3C = arg0->unk_10 = HuMemAllocTag(4096 * sizeof(s32), Hu3DMotionMemTag);

    Hu3DMotionValueNum = 0;
    Hu3DMotionTimeNum = 0;
    sp36 = 0;

    var_s1 = arg1->chunks;
    for (var_s6 = var_s5 = sp1E = 0; sp1E < sp2E; sp1E++) {
        var_s2 = var_s1 = HmfChunkFind(0x4D544E31, var_s1, arg1->fileEnd);
        sp26 = HmfRecordIndexFind(arg1, (var_s2[8] << 8) + var_s2[9]);

        temp_s3 = var_s2[10];
        if (temp_s3 != 0) {
            if ((var_s2[11] << 8) + var_s2[12] > sp36) {
                sp36 = (var_s2[11] << 8) + var_s2[12];
            }

            var_s2 += 13;
            sp14 = HuMemAllocTag(temp_s3 * sizeof(unk34D80Struct60), Hu3DMotionMemTag);

            for (i = 0; i < temp_s3; i++) {
                temp_a0 = var_s2[2];

                arg0->unk_08[var_s5] = temp_a0;
                arg0->unk_04[var_s5] = &sp14[i];

                switch (temp_a0) {
                    case 78:
                        if (Hu3DMotionTrackRead(arg0, var_s5, var_s2 + 2) != 0) {
                            var_s5++;
                        }
                        break;
                    case 13:
                        if (Hu3DMotionTrackRead(arg0, var_s5, var_s2 + 2) != 0) {
                            arg0->unk_04[var_s5]->unk_08 = sp26;
                            if (sp26 == -1) {
                                arg0->unk_08[var_s5] = 78;
                            }
                            var_s5++;
                        }
                        break;
                    case 8:
                        if (var_s6 == 0) {
                            arg1->colorMotion = HuMemAllocTag(sizeof(HmfColorMotion), arg1->memTag + 1);
                        }
                        if (Hu3DMotionColorRead(arg1, var_s6, var_s2 + 4) != 0) {
                            var_s6++;
                        }
                        break;
                }

                var_s2 += (var_s2[0] << 8) + var_s2[1] + 2;
            }

            var_s1 = HmfChunkNext(var_s1 + 4);
        }
    }

    if (var_s6 != 0) {
        arg1->colorMotion->count = var_s6;
        arg1->colorMotion->time = 0;

        for (sp1E = i = 0; i < var_s6; i++) {
            temp_v0 = &arg1->colorMotion->entries[i];
            if (temp_v0->length > sp1E) {
                sp1E = temp_v0->length;
            }
        }

        arg1->colorMotion->length = sp1E;
        arg1->colorMotion->attr = 0;
    }

    arg0->unk_0C = HuMemAllocTag(Hu3DMotionTimeNum * sizeof(s16), Hu3DMotionMemTag);
    HuMemCopy(sp44, arg0->unk_0C, Hu3DMotionTimeNum * sizeof(s16));
    HuMemFree(sp44);

    arg0->unk_10 = HuMemAllocTag(Hu3DMotionValueNum * sizeof(s32), Hu3DMotionMemTag);
    HuMemCopy(sp3C, arg0->unk_10, Hu3DMotionValueNum * sizeof(s32));
    HuMemFree(sp3C);

    arg0->unk_02 = sp36;
    arg0->unk_00 = var_s5;

    return 1;
}

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionTrackRead);

s32 Hu3DMotionColorRead(HmfData* arg0, s16 arg1, u8* arg2) {
    HmfColorAnim* temp_s3;
    s16 temp_s0;
    s16 var_a3;
    s16 i;

    temp_s3 = &arg0->colorMotion->entries[arg1];

    temp_s3->unk_04 = (arg2[0] << 8) + arg2[1];
    temp_s3->materialNo = (arg2[2] << 8) + arg2[3];

    arg0->materials[temp_s3->materialNo].attr |= 5;

    temp_s0 = temp_s3->keyNum = (arg2[6] << 8) + arg2[7];
    temp_s3->times = HuMemAllocTag(temp_s0 * sizeof(u16), arg0->memTag + 1);
    temp_s3->colors = HuMemAllocTag(temp_s0 * sizeof(s32), arg0->memTag + 1);

    arg2 += 8;

    for (var_a3 = i = 0; i < temp_s0; i++) {
        ((u8*) &temp_s3->colors[i])[0] = arg2[0];
        ((u8*) &temp_s3->colors[i])[1] = arg2[1];
        ((u8*) &temp_s3->colors[i])[2] = arg2[2];
        ((u8*) &temp_s3->colors[i])[3] = arg2[3];

        temp_s3->times[i] = (arg2[4] << 8) + arg2[5];
        var_a3 += temp_s3->times[i];

        arg2 += 6;
    }

    temp_s3->times[i - 1]++;
    temp_s3->length = var_a3 + 1;

    return 1;
}

s32 Hu3DMotionFileRead(unk34D80Struct80* arg0, unk34D80Struct40* arg1) {
    s32* var_a1;
    s16 temp_s3;
    s16 i;

    temp_s3 = arg0->unk_00 = arg1->unk_09;
    arg0->unk_02 = arg1->unk_0A;
    arg0->unk_08 = (void*) arg1 + arg1->unk_0C;
    arg0->unk_0C = (void*) arg1 + arg1->unk_10;
    arg0->unk_10 = (void*) arg1 + arg1->unk_14;
    arg0->unk_04 = HuMemAllocTag(temp_s3 * sizeof(unk34D80Struct60*), Hu3DMotionMemTag);

    var_a1 = arg1->unk_18;
    for (i = 0; i < temp_s3; i++) {
        arg0->unk_04[i] = (void*) arg1 + *var_a1;
        var_a1++;
    }

    return 1;
}

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionExec);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DCurveLinear);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DCurveBezier);

INCLUDE_ASM("asm/nonmatchings/34D80", sHu3DBezierCalc);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionBlendExec);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionColorExec);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionColorNext);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionTimeForward);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionTimeBack);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionTimeNext);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionTimeReset);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionTimeEnd);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DMotionTimeGetInt);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DOutViewPair);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DOutViewDebugMove);

INCLUDE_ASM("asm/nonmatchings/34D80", MgModelVtxBufCopy);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DShadowConform);

INCLUDE_ASM("asm/nonmatchings/34D80", HuTriHeightGet);

INCLUDE_ASM("asm/nonmatchings/34D80", sLightDbgMain);

INCLUDE_ASM("asm/nonmatchings/34D80", sLightDbgDirMain);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DLightDbgCreate);

INCLUDE_ASM("asm/nonmatchings/34D80", Hu3DLightDbgKill);
