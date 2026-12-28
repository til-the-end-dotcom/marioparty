#include "common.h"

typedef struct file_1ACF0_struct {
/* 0x00 */ Addr* unk_00;
/* 0x04 */ Addr* unk_04;
/* 0x08 */ char unk_08[0x14];
/* 0x1C */ s32 unk_1C;
/* 0x20 */ s32 unk_20;
/* 0x24 */ Addr* unk_24;
/* 0x28 */ Addr* unk_28;
/* 0x2C */ char unk_2C[0x14];
/* 0x40 */ s32 unk_40;
/* 0x44 */ s32 unk_44;
/* 0x48 */ s32 unk_48;
/* 0x4C */ s32 unk_4C;
/* 0x50 */ s32 unk_50;
/* 0x54 */ s32 unk_54;
} file_1ACF0_struct;


s32 HuSndStart(void);
extern file_1ACF0_struct D_800C18A0;
s32 HuSndStartSub(void);
extern OSMesg HuSndDmaMesg;
extern OSMesgQueue HuSndDmaMesgQ;
extern s8 HuSndMonoF;
void HuAudMgrStop(Addr*);
void alSeqpDelete(s32);
void alSndpDelete(s32);
extern s32 HuSndF;
extern Addr HuSndSettings;
extern s32 HuSndMusPlayer;
extern s32 HuSndMusState;
extern s32 HuSndSePlayer;
extern s32 HuSndSePlayNum;
extern s32 HuSndDmaBufUsed;
extern s32 HuSndMusState;
extern s32 HuSndMusF;
extern f32 HuSndMusFadeSpeed;
extern s32 HuSndMusFadePos;
extern u16 HuSndMusVolLast;
extern s16 HuSndMusMasterVol;

//FXDO related
typedef struct FXDO_Unk {
/* 0x00 */ char unk_00[4];
/* 0x04 */ s32 unk_04;
} FXDO_Unk; //unk size

typedef struct unkB980Struct1 {
    /* 0x00 */ char unk_00[0xA];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ char unk_0C[8];
    /* 0x14 */ s16 unk_14[2]; // unknown array size
    /* 0x18 */ char unk_18[2];
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ char unk_1C[0x38];
} unkB980Struct1; //sizeof 0x54

typedef struct unkB980Struct2 {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x15 */ char unk_10[0x15];
    /* 0x25 */ s8 unk_25;
    /* 0x26 */ char unk_26[3];
    /* 0x29 */ s8 unk_29;
    /* 0x2A */ char unk_2A[2];
} unkB980Struct2; //sizeof 0x2C

extern FXDO_Unk* HuSndFxd;
extern unkB980Struct2* HuSndSeVoiceTbl;
extern s32 HuSndSeF;
extern unkB980Struct1* HuSndSeScriptTbl;
extern s32 HuSndF;

typedef struct FXD0_Unk2 {
    void* FXD0_header;
    void* unk_04;
    s32 unk_08;
} FXD0_Unk2;

extern FXD0_Unk2 HuSndHeap;

void HuSndSePanSet(s16, u8);
s32 HuSndStub(s32, s32, s32);
s32 alHeapDBAlloc(s32, s32, FXD0_Unk2*, s32, s32);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndRomRead);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndVolConv);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndClamp);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndFxdLoad);

s32 HuSndAlloc(s32 arg0) {
    s32 temp_v0 = alHeapDBAlloc(0, 0, &HuSndHeap, 1, arg0);

    if (temp_v0 == 0) {
        HuSndStub(0, 0, 1);
    }
    return temp_v0;
}

s32 HuSndStub(s32 arg0, s32 arg1, s32 arg2) {
    return 0;
}

void HuSndDmaBufUsedSet(s32 arg0) {
    HuSndDmaBufUsed = arg0;
}

s32 HuSndInit(s32 arg0, s32 arg1, Addr* arg2, Addr* arg3) {
    D_800C18A0.unk_48 = arg0;
    D_800C18A0.unk_4C = arg1;
    D_800C18A0.unk_50 = 1;
    D_800C18A0.unk_00 = arg2;
    D_800C18A0.unk_04 = arg3;
    return HuSndStart();
}

INCLUDE_ASM("asm/nonmatchings/B980", HuSndConfigSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndConfigGet);

s32 HuSndStart() {
    osCreateMesgQueue(&HuSndDmaMesgQ, &HuSndDmaMesg, 50);
    HuSndMonoF = 0;
    if (D_800C18A0.unk_00 != 0) {
        if (D_800C18A0.unk_04 != 0) {
            return HuSndStartSub();
        }
    }
    return 1;
}

s32 HuSndClose() {
    if (HuSndMusState == 0) {
        if (HuSndSePlayNum == 0) {
            if (HuSndF & 0x8000) {
                alSeqpDelete(HuSndMusPlayer);
                alSndpDelete(HuSndSePlayer);
                HuAudMgrStop(&HuSndSettings);
                HuSndF = 0;
                return 0;
            }
        } else {
            return 1;
        }
        return 0;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/B980", HuSndStartSub);

Addr* HuSndSettingsGet() {
    return &HuSndSettings;
}

s32 HuSndFxdNumGet() {
    if (HuSndF & 0x8000) {
        return HuSndFxd->unk_04;
    }
    return 0;
}

s32 HuSndVersionGet() {
    return 0x610032;
}

s32 HuSndHeapRestGet() {
    return HuSndHeap.unk_08 - (HuSndHeap.unk_04 - HuSndHeap.FXD0_header);
}

INCLUDE_ASM("asm/nonmatchings/B980", HuSndStat0Get);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndStat0Clear);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndStat1Get);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndStat2Get);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndStat3Get);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndDmaBufUsedGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMonoSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndDummyGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusInit);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusHeadLoad);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusLoad);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusMain);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusKill);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusRomSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusPlay);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusPlayEx);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusStateGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusNumGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusNoGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusStop);

void HuSndMusFadeOut(s16 arg0) {
    if ((HuSndMusState == 1) && !(HuSndMusF & 2)) {
        if (arg0 < 0) {
            arg0 = 1;
        }
        HuSndMusFadePos = 0;
        HuSndMusVolLast = HuSndMusMasterVol;
        HuSndMusFadeSpeed = (f32) HuSndMusMasterVol / arg0;
    }
}

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusFadeTimeGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusVolSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusMasterVolSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusVolGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusTempoSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusTempoGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusPause);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusResume);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndMusChannelGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndOscInit);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndOscUpdate);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndOscStop);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndOscDepthCents);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeInit);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeHeadLoad);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeBankLoad);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeSoundLoad);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeExtraLoad);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeScriptLoad);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVolUpdateAll);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVoiceStart);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeInfoGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndBankSoundNumGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndBankSoundGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndBankSoundIndexGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVoiceFind);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSort);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVoiceUpdate);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeMain);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePosInit);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeEchoInit);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeEchoVoiceKill);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeEchoKillAll);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeEchoCreate);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeEchoMain);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeScriptStart);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeScriptMain);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVoiceNoGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeScriptKill);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeScriptPitch);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeScriptPan);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeScriptVol);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeChildVolSet);

void HuSndSeChildPanSet(s16 arg0, u8 arg1) {
    unkB980Struct1* temp_s1;
    s16 var_v0;
    s16 temp_a0;

    temp_s1 = &HuSndSeScriptTbl[arg0];
    var_v0 = temp_s1->unk_1A;

    while (var_v0 > 0) {
        var_v0--;
        temp_a0 = temp_s1->unk_14[var_v0];
        if (HuSndSeScriptTbl[temp_a0].unk_0A == arg0) {
            HuSndSePanSet(temp_a0, arg1);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeChildPitchSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeChildFxMixSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeKill);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeRomSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePlay);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePlayEx);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePlayPlayer);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVoiceKill);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeDopplerSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePosParamSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePlayPos);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVoiceSearch);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePlayNumGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeStateGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeNumGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeStopAll);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeStop);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeFadeOut);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeFadeTimeGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePause);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeResume);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePosSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePosVolSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePosPitchSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeSpeedSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVolSet);

void HuSndSePanSet(s16 arg0, u8 arg1) {
    unkB980Struct2* temp_s0 = &HuSndSeVoiceTbl[arg0];
    u8 var_s1 = arg1;

    if (temp_s0->unk_0C != 1) {
        return;
    }

    HuSndSeF |= 0x10;

    if (var_s1 > 127) {
        var_s1 = 127;
    }

    if (!(temp_s0->unk_08 & 0x1000)) {
        temp_s0->unk_08 |= 4;
        if (temp_s0->unk_29 == 2) {
            HuSndSeChildPanSet(arg0, var_s1);
        }
    }

    temp_s0->unk_25 = var_s1;
    HuSndSeF &= ~0x10;
}

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePitchSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeFxMixSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeMasterVolSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVolSetAll);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePanSetAll);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePitchSetAll);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeFxMixSetAll);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeVolDefGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePanDefGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSePitchDefGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeFxMixDefGet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeEchoSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeScriptSkipSet);

INCLUDE_ASM("asm/nonmatchings/B980", HuSndSeGroupGet);