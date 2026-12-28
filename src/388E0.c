#include "common.h"
#include "engine/mallocblock.h"

typedef struct unk388E0Struct40 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[0xA];
} unk388E0Struct40; //sizeof 0xC

typedef struct unk388E0Struct80 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ char unk_1E[0xA];
} unk388E0Struct80; //sizeof 0x28

typedef struct unk388E0StructC0 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk_10[8];
} unk388E0StructC0; //sizeof 0x18

u8* HmfChunkFind(s32, u8*, u8*);
u8* HmfChunkNext(u8*);
s16 HmfStringGet(HmfData*, u8*, s16);
s16 HmfStringHash(u8*);
HmfTexEntry* HuTexSearch(HmfData*, u8*);
void HuTexSetup(void*, HmfData*, HmfTexEntry*);
void HuTexLoadPal(HmfData*);
void HuTexAnimInit(void);
void HuAnimDataInit(void);
s32 strcmp(HmfTexEntry*, u8*);
void strcpy(void*, void*);
void HuTexSetup(void*, HmfData*, HmfTexEntry*);

extern s8 HmfLoadFlags;
extern unk388E0Struct80* HuPalTbl;
extern unk388E0Struct40* HmfAnimTbl;
extern HmfTexEntry* HuTexTbl;
extern unk388E0StructC0* HuAnimDataTbl;

void HuTexInit(void) {
    s16 i;

    HuTexTbl = HuMemAlloc(128 * sizeof(HmfTexEntry));
    HuPalTbl = HuMemAlloc(128 * sizeof(unk388E0Struct80));

    for (i = 0; i < 128; i++) {
        HuTexTbl[i].nameHash = 0;
    }

    for (i = 0; i < 128; i++) {
        HuPalTbl[i].unk_1C = 0;
    }

    HmfLoadFlags = 0;
    HuTexAnimInit();
}

void HuTexLoadBmp(HmfData* arg0) {
    HmfTexEntry* var_s0;
    s16 temp_s4;
    u8* var_s1;
    u8 sp10[24];
    s16 i;

    HuTexLoadPal(arg0);

    for (var_s1 = arg0->chunks; var_s1 < (u8*) arg0->fileEnd;) {
        var_s1 = HmfChunkFind(0x424D5031, var_s1, arg0->fileEnd);
        if (var_s1 == NULL) {
            break;
        }

        temp_s4 = HmfStringGet(arg0, sp10, (var_s1[8] << 8) + var_s1[9]);
        for (i = 0; i < 128; i++) {
            if (HuTexTbl[i].nameHash == temp_s4 && strcmp(&HuTexTbl[i], sp10) == 0) {
                break;
            }
        }

        if (i == 128) {
            for (i = 0; i < 128; i++) {
                if (HuTexTbl[i].nameHash == 0) {
                    break;
                }
            }
            if (i == 128) {
                break;
            }
            var_s0 = &HuTexTbl[i];
            var_s0->nameHash = temp_s4;
            strcpy(var_s0, sp10);
            var_s0->file = arg0;
            HuTexSetup(var_s1, arg0, var_s0);
        } else {
            var_s0 = &HuTexTbl[i];
            if (HmfLoadFlags & 2) {
                HuMemDelayedFree(var_s0->img);
                var_s0->file = arg0;
                HuTexSetup(var_s1, arg0, var_s0);
            }
        }

        var_s1 = HmfChunkNext(var_s1 + 4);
    }
}

INCLUDE_ASM("asm/nonmatchings/388E0", HuTexRelease);

HmfTexEntry* HuTexSearchByNum(HmfData* arg0, s16 arg1) {
    u8 sp10[24];

    HmfStringGet(arg0, sp10, arg1);
    return HuTexSearch(arg0, sp10);
}


INCLUDE_ASM("asm/nonmatchings/388E0", HuTexSearchByName);

HmfTexEntry* HuTexSearch(HmfData* arg0, u8* arg1) {
    u16 temp_s2;
    u16 i;

    temp_s2 = HmfStringHash(arg1);

    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash != 0 && HuTexTbl[i].nameHash == temp_s2
            && strcmp(&HuTexTbl[i], arg1) == 0) {
            break;
        }
    }

    if (i == 128) {
        return NULL;
    }

    return &HuTexTbl[i];
}

INCLUDE_ASM("asm/nonmatchings/388E0", HuTexSetup);

INCLUDE_ASM("asm/nonmatchings/388E0", HuTexLoadPal);

INCLUDE_ASM("asm/nonmatchings/388E0", HuPalSearch);

INCLUDE_ASM("asm/nonmatchings/388E0", HuPalFreeFile);

INCLUDE_ASM("asm/nonmatchings/388E0", HuPalFree);

INCLUDE_ASM("asm/nonmatchings/388E0", HuPalSetup);

INCLUDE_ASM("asm/nonmatchings/388E0", HuTexReplaceDefault);

void HuTexAnimInit(void) {
    s16 i;

    HmfAnimTbl = HuMemAlloc(128 * sizeof(unk388E0Struct40));

    for (i = 0; i < 128; i++) {
        HmfAnimTbl[i].unk_00 = -1;
    }

    HuAnimDataInit();
}

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimCreate);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimLink);

void HuAnimDataInit(void) {
    s16 i;

    HuAnimDataTbl = HuMemAlloc(32 * sizeof(unk388E0StructC0));

    for (i = 0; i < 32; i++) {
        HuAnimDataTbl[i].unk_0C = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/388E0", HuAnimDataRead);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimFlagSet);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimBankSet);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimFrameSet);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimFrameCountGet);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimExec);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimSpeedSet);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimKill);

INCLUDE_ASM("asm/nonmatchings/388E0", HuAnimDataRelease);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimKill2);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimKillAll);

INCLUDE_ASM("asm/nonmatchings/388E0", HuTexKillAll);

INCLUDE_ASM("asm/nonmatchings/388E0", HuTexSizeGet);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimSetSegments);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimHide);

INCLUDE_ASM("asm/nonmatchings/388E0", HmfAnimShow);
