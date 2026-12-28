// Sound driver: music (HuSndMus...) and sound effects (HuSndSe...). It has both halves in one file.
// objmain.c has the functions that the game calls (PlayMusic, PlaySound, HuAudFX...), 138F0.c makes the sound data of each frame.

#include "common.h"
#include "PR/libaudio.h"
#include "B980.h"

s32 HuSndStart(void);
s32 HuSndStartSub(void);
extern OSMesg HuSndDmaMesg;
extern OSMesgQueue HuSndDmaMesgQ;
void HuAudMgrStop(Addr*);

extern s32 HuSndDmaBufUsed; // buffers of samples in use

// Start of the file with the effect settings.
typedef struct HuSndFxdHead {
/* 0x00 */ char magic[4]; // "FXD0"
/* 0x04 */ s32 num;
} HuSndFxdHead; //unk size

// Script of a voice.
typedef struct HuSndSeScript {
    /* 0x00 */ u8 *cmd;
    /* 0x04 */ s32 flags; // 2: vibrato, 8 and 0x10: position fades, 0x20: pitch table, 0x100: stop the sound, 0x200: script has ended
    /* 0x08 */ s16 scriptNo; // -1: none
    /* 0x0A */ s16 parent; // voice whose script has started this one
    /* 0x0C */ s16 wait;
    /* 0x0E */ u16 pitch;
    /* 0x10 */ u16 vol;
    /* 0x12 */ s16 pan;
    /* 0x14 */ s16 child[2]; // voices that this script has started, up to three (the third is in unk_18)
    /* 0x18 */ char unk_18[2];
    /* 0x1A */ s16 childNum;
    /* 0x1C */ u8 repeat;
    /* 0x1D */ s8 waveType;
    /* 0x1E */ u8 waveDepthNo;
    /* 0x1F */ u8 waveRate;
    /* 0x20 */ s16 waveTime;
    /* 0x22 */ s16 wavePeriod;
    /* 0x24 */ s16 waveDepth;
    /* 0x26 */ s16 wavePhase;
    /* 0x28 */ f32 waveValue;
    /* 0x2C */ f32 waveScale;
    /* 0x30 */ s16 slide;
    /* 0x32 */ s16 slidePitch;
    /* 0x34 */ s16 slideTime;
    /* 0x36 */ s16 slideLength;
    /* 0x38 */ s32 table;
    /* 0x3C */ s32 tableStart;
    /* 0x40 */ f32 tableScale;
    /* 0x44 */ s16 tableDelay;
    /* 0x46 */ s16 tableBase;
    /* 0x48 */ char unk_48[2];
    /* 0x4A */ s16 tableValue;
    /* 0x4C */ s16 tableCount;
    /* 0x4E */ s16 panFadePos;
    /* 0x50 */ s16 panFadeLength;
    /* 0x52 */ char unk_52[1];
    /* 0x53 */ s8 skipCnt;
} HuSndSeScript; //sizeof 0x54

// One voice of the sound effects.
typedef struct HuSndSeVoice {
    /* 0x00 */ ALSound *sound;
    /* 0x04 */ f32 basePitch; // from the file
    /* 0x08 */ s32 flags; // changed: 1 pitch, 2 volume, 4 position, 8 effect. 0x10: keeps its effect, 0x20: is an echo, 0x40: stops in a pause, 0x100: goes on in a pause, 0x1000: about to start, 0x2000: stopping
    /* 0x0C */ s32 state; // 0: free, 1: playing, 2: stopping
    /* 0x10 */ s32 soundState; // state of the sound library
    /* 0x14 */ s16 seNo;
    /* 0x16 */ s16 soundId; // number in the sound library, -1: none
    /* 0x18 */ s16 scriptPitch;
    /* 0x1A */ s16 pitch;
    /* 0x1C */ f32 posPitch;
    /* 0x20 */ s16 baseVol;
    /* 0x22 */ s8 vol;
    /* 0x23 */ s8 posVol;
    /* 0x24 */ u8 basePan;
    /* 0x25 */ u8 pan;
    /* 0x26 */ u8 priority;
    /* 0x27 */ u8 age;
    /* 0x28 */ u8 fxMix;
    /* 0x29 */ s8 type; // 1: plain, 2: has a script, 3: started by the script of another voice
    /* 0x2A */ char unk_2A[1];
    /* 0x2B */ s8 playerNo; // -1: none
} HuSndSeVoice;

extern HuSndFxdHead* HuSndFxd; // list of effect settings (reverb and so on) in the ROM
extern HuSndSeVoice* HuSndSeVoiceTbl;
extern HuSndSeScript* HuSndSeScriptTbl;

typedef struct HuSndHeapWork {
/* 0x00 */ ALHeap heap;
/* 0x10 */ s32 stat[4]; // HuSndStat0 to HuSndStat3
} HuSndHeapWork;

extern HuSndHeapWork HuSndHeap;

void HuSndSePanSet(s16, u8);
s32 HuSndStub(s32, s32, s32);

f32 HuSndOscDepthCents(u8 depth);

void HuSndMusKill(void);

void HuSndSeKill(void);
void HuSndSeStopAll(void);

typedef struct OscNode {
    /* 0x00 */ struct OscNode *next;
    /* 0x04 */ char unk_04[0x10];
} OscNode;

extern OscNode *HuSndOscFree; // oscillators that are not in use
extern OscNode HuSndOscNode[];

typedef struct MusOsc {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 phase;
    /* 0x06 */ u16 period;
    /* 0x08 */ u16 count;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ union {
        struct {
            u8 depth;
            u8 center;
            u8 alt;
        } b;
        f32 f;
        s32 i;
    } a;
    /* 0x10 */ union {
        f32 f;
        s32 i;
    } b;
} MusOsc;

enum {
    OSC_VOL_SINE = 1,
    OSC_VOL_SQUARE,
    OSC_VOL_SAW_DOWN,
    OSC_VOL_SAW_UP,
    OSC_VOL_TRIANGLE,
    OSC_VOL_SINE_BELOW, // half waves below the full volume
    OSC_VOL_SINE_ABOVE,
    OSC_VOL_TRIANGLE_BELOW,
    OSC_VOL_TRIANGLE_ABOVE,
    OSC_PITCH_SINE = 0x80,
    OSC_PITCH_SQUARE,
    OSC_PITCH_SAW_DOWN,
    OSC_PITCH_SAW_UP,
    OSC_PITCH_TRIANGLE,
    OSC_PITCH_SQUARE_LOW,   // 0x85 to 0x8A begin at the plain pitch or with the other half of the wave
    OSC_PITCH_SQUARE_HIGH,
    OSC_PITCH_SAW_DOWN2,
    OSC_PITCH_SAW_UP2,
    OSC_PITCH_TRIANGLE_LOW,
    OSC_PITCH_SINE_LOW
};

s32 HuStartDma(OSIoMesg * msg, u8 pri, s32 direction, u32 src, u8 *dest, u32 size, OSMesgQueue * retQueue);

// Settings that a game may give to the driver.
typedef struct HuSndConfig {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 maxVoices;
    /* 0x08 */ s32 maxUpdates;
    /* 0x0C */ s32 outputFrequency;
    /* 0x10 */ u8 fxType;
    /* 0x14 */ s32 fxParams;
    /* 0x18 */ s32 musVoiceNum;
    /* 0x1C */ s32 musEventNum;
    /* 0x20 */ s32 seAutoVoiceNum;
    /* 0x24 */ s32 seFixedVoiceNum;
    /* 0x28 */ s32 seEventNum;
    /* 0x2C */ u16 numDmaBuffers;
    /* 0x30 */ s32 dmaBufferSize;
    /* 0x34 */ s32 frequencyFactor;
    /* 0x38 */ s32 maxCommands;
} HuSndConfig; // sizeof 0x3C


extern s32 HuSndStat0;
extern s32 HuSndStat1;
extern s32 HuSndStat2;
extern s32 HuSndStat3;
s32 HuSndMusPlayEx(s16 musNo, s32 mode, s32 param);

// Start of the music file.
typedef struct HuSndMusHeadData {
/* 0x00 */ s16 magic; // "S1" or "S2"
/* 0x02 */ s16 num;
/* 0x04 */ s32 unk_04;
/* 0x08 */ s32 unk_08;
/* 0x0C */ s32 unk_0C;
/* 0x10 */ s32 unk_10[1];
} HuSndMusHeadData;

extern HuSndMusHeadData *HuSndMusHead; // start of the music file: number and list of the pieces
s32 HuSndMusStateGet(void);
s16 HuSndSePlayEx(s16 seNo, s32 lock);

// Start of the sound effect file. The entries follow at 0x04.
typedef struct HuSndSeHeadData {
/* 0x00 */ s16 magic; // "T1", "T2" or "T3"
/* 0x02 */ s16 num;
/* 0x04 */ u8 unk_04;
/* 0x05 */ u8 unk_05;
/* 0x06 */ u8 unk_06;
/* 0x07 */ u8 unk_07;
/* 0x08 */ u16 unk_08;
/* 0x0A */ u16 unk_0A;
} HuSndSeHeadData;

// A sound effect in the file. In format T1 the first three bytes are bank, instrument and sound.
typedef struct HuSndSeEntry {
    /* 0x00 */ s8 panScript; // position, or 0x80 + upper part of the script number
    /* 0x01 */ u8 volScript; // volume (0x80: goes on in a pause), or lower part of the script number
    /* 0x02 */ u8 minVol;
    /* 0x03 */ u8 priorityVoice; // priority * 16 + fixed voice (0: any)
    /* 0x04 */ u16 soundNo; // with 0x8000: keeps its effect, 0x4000: stops in a pause, 0x2000: group 1
    /* 0x06 */ u16 freq;
} HuSndSeEntry; // size 0x8

extern HuSndSeHeadData *HuSndSeHead; // start of the sound effect file: number and list of the sound effects

// HuSndSePos, as HuSndSeSpeedSet writes it.
typedef struct HuSndSePosSpeed {
/* 0x00 */ s32 listenerSpeed;
/* 0x04 */ f32 sourceSpeed;
/* 0x08 */ char pad_08[0x8];
} HuSndSePosSpeed;

s32 HuSndVolConv(s8 vol);
void HuSndSeVolUpdateAll(void);
void HuSndSeScriptSkipSet(s32);
void HuSndSePosSet(s16 voiceNo, s16 angle, f32 dist);
s32 HuAudMgrInit(void *, void *);
void HuAudMgrStart(void *);
void HuSndSePitchSet(s16 voiceNo, s16 pitch);
void HuSndSeChildPitchSet(s16 voiceNo, s16 pitch);
void HuSndSeFxMixSet(s16 voiceNo, s8 fxMix);
void HuSndSeStop(s16 voiceNo);
void HuSndSort(s16 *keys, u16 *values, s16 left, s16 right);
HuSndSeEntry *HuSndSeInfoGet(s16 seNo, HuSndSeInfo *info);
s32 HuSndBankSoundGet(ALBankFile *file, u8 bankNo, u8 instNo, u8 soundNo);
ALSound *HuSndBankSoundIndexGet(ALBankFile *file, s16 index);
void HuSndSeScriptMain(s16 voiceNo);
void HuSndSeEchoCreate(s16 voiceNo, s8 echoVol);
void HuSndSeVoiceUpdate(s16 voiceNo);
s16 HuSndSeVoiceFind(HuSndSeInfo *info, s32 checkOnly);
void HuSndSePosVolSet(s16 voiceNo, s8 vol);
void HuSndSePosPitchSet(s16 voiceNo, f32 pitch);
int guRandom(void);
void HuSndpNew(ALSndPlayer *sndp, ALSndpConfig *c);
s32 HuSndSeHeadLoad(s32 size);
s32 HuSndSeBankLoad(void);
s32 HuSndSeSoundLoad(HuSndSeFileHead *head);
s32 HuSndSeExtraLoad(HuSndSeFileHead *head);
s32 HuSndSeScriptLoad(HuSndSeFileHead *head);
s16 HuSndBankSoundNumGet(ALBankFile *file);
s32 HuSndSePosInit(void);
s32 HuSndSeEchoInit(void);
s16 HuSndSeVoiceNoGet(s16 seNo);
s16 HuSndSePlayPlayer(s32 seNo, s32 playerNo);

// 0x8000: the driver is running.
s32 HuSndF = 0;
// Settings of the driver. HuAudMgrInit reads them too.
HuAudSettings HuSndSettings = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x7D00, 24, 512, 1, 0, 0x1000, 32, 0x800, 1, 1, 60, 24, 256, 2, 11, 384, 0, 0, 0 };
// Age for the next sound effect. The voice with the lowest age is the oldest.
u8 HuSndSeAgeNext = 1;

// Loads data from the ROM and waits for it.
void HuSndRomRead(u32 src, u8 *dst, s32 size) {
    OSIoMesg mesg;

    osInvalDCache(dst, size);
    HuStartDma(&mesg, 0, 0, src, dst, size, &HuSndDmaMesgQ);
    osRecvMesg(&HuSndDmaMesgQ, NULL, 1);
}

// Volume 0 to 127 to a volume of the sound library (0 to 0x7FFF).
s32 HuSndVolConv(s8 vol) {
    if (vol <= 0) {
        return 0;
    }
    return (vol << 8) | 0xFF;
}

// Keeps a value between 0 and max.
void HuSndClamp(s16 *value, s16 max) {
    if (*value < 0) {
        *value = 0;
    } else if (*value > max) {
        *value = max;
    }
}

s32 HuSndAlloc(s32 size);

// address of HuSndSettings.fxdStart, defined in undefined_syms.txt: this function matches only with a symbol of its own
extern s32 HuSndSettingsFxd[];

// Loads the settings of the effect (reverb), if fxType asks for one of the file. Returns 0 if all is well.
s32 HuSndFxdLoad(void) {
    s32 index;

    HuSndFxd = (HuSndFxdHead *) HuSndAlloc(8);
    if (HuSndFxd == NULL) {
        return 1;
    }
    HuSndFxd->num = 0;
    if (HuSndSettingsFxd[0] != 0) {
        HuSndRomRead(HuSndSettingsFxd[0], (u8 *) HuSndFxd, 8);
        if (*(s32 *) HuSndFxd != 0x46584430) {
            HuSndFxd->num = 0;
        }
    }
    if (HuSndSettings.fxType >= 0x14) {
        index = HuSndSettings.fxType - 0x14;
        if (index < HuSndFxd->num) {
            index = HuSndSettingsFxd[0] + index * 0x208 + 0x10;
            HuSndSettingsFxd[8] = HuSndAlloc(0x208);
            if (HuSndSettingsFxd[8] == 0) {
                return 1;
            }
            HuSndRomRead(index, (u8 *) HuSndSettingsFxd[8], 0x208);
            return 0;
        }
    } else if (HuSndSettings.fxType < 6) {
        HuSndSettings.fxParams = 0;
        return 0;
    } else if (HuSndSettings.fxType == 6 && HuSndSettings.fxParams != 0) {
        return 0;
    }
    HuSndStub(0, 0, 0x20);
    return 100;
}

// Memory from the heap of the driver. Nothing gives it back.
s32 HuSndAlloc(s32 size) {
    s32 ptr = (s32) alHeapDBAlloc(0, 0, &HuSndHeap.heap, 1, size);

    if (ptr == 0) {
        HuSndStub(0, 0, 1);
    }
    return ptr;
}

// Does nothing. Probably reported errors: the last argument is an error number.
s32 HuSndStub(s32 unused0, s32 unused1, s32 unused2) {
    return 0;
}

// Notes how many buffers of samples are in use.
void HuSndDmaBufUsedSet(s32 num) {
    HuSndDmaBufUsed = num;
}

// Starts the driver.
s32 HuSndInit(s32 threadPriority, s32 threadId, Addr* heapStart, Addr* heapSize) {
    HuSndSettings.threadPriority = threadPriority;
    HuSndSettings.threadId = threadId;
    HuSndSettings.schedClient = 1;
    HuSndSettings.heapStart = (s32) heapStart;
    HuSndSettings.heapSize = (s32) heapSize;
    return HuSndStart();
}

// Copies the sizes and numbers of the caller into the settings. Unused in the game.
void HuSndConfigSet(HuSndConfig *config) {
    HuSndSettings.maxVoices = config->maxVoices;
    HuSndSettings.maxUpdates = config->maxUpdates;
    HuSndSettings.fxType = config->fxType;
    HuSndSettings.fxParams = config->fxParams;
    HuSndSettings.musVoiceNum = config->musVoiceNum;
    HuSndSettings.musEventNum = config->musEventNum;
    HuSndSettings.seAutoVoiceNum = config->seAutoVoiceNum;
    HuSndSettings.seFixedVoiceNum = config->seFixedVoiceNum;
    HuSndSettings.seEventNum = config->seEventNum;
    HuSndSettings.numDmaBuffers = config->numDmaBuffers;
    HuSndSettings.dmaBufferSize = config->dmaBufferSize;
    HuSndSettings.frequencyFactor = config->frequencyFactor;
    HuSndSettings.maxCommands = config->maxCommands;
    HuSndSettings.outputFrequency = config->outputFrequency;
}

// Copies the sizes and numbers of the settings to the caller. Unused in the game.
void HuSndConfigGet(HuSndConfig *config) {
    config->maxVoices = HuSndSettings.maxVoices;
    config->maxUpdates = HuSndSettings.maxUpdates;
    config->fxType = HuSndSettings.fxType;
    config->fxParams = HuSndSettings.fxParams;
    config->musVoiceNum = HuSndSettings.musVoiceNum;
    config->musEventNum = HuSndSettings.musEventNum;
    config->seAutoVoiceNum = HuSndSettings.seAutoVoiceNum;
    config->seFixedVoiceNum = HuSndSettings.seFixedVoiceNum;
    config->seEventNum = HuSndSettings.seEventNum;
    config->numDmaBuffers = HuSndSettings.numDmaBuffers;
    config->dmaBufferSize = HuSndSettings.dmaBufferSize;
    config->frequencyFactor = HuSndSettings.frequencyFactor;
    config->maxCommands = HuSndSettings.maxCommands;
    config->outputFrequency = HuSndSettings.outputFrequency;
}

// Starts the driver with the settings that are there. Returns 0 if all is well.
s32 HuSndStart() {
    osCreateMesgQueue(&HuSndDmaMesgQ, &HuSndDmaMesg, 50);
    HuSndMonoF = 0;
    if (HuSndSettings.heapStart != 0) {
        if (HuSndSettings.heapSize != 0) {
            return HuSndStartSub();
        }
    }
    return 1;
}

// Ends the driver as soon as nothing plays. Returns 1 while something plays.
s32 HuSndClose() {
    if (HuSndMusState == 0) {
        if (HuSndSePlayNum == 0) {
            if (HuSndF & 0x8000) {
                alSeqpDelete(HuSndMusPlayer);
                alSndpDelete(HuSndSePlayer);
                HuAudMgrStop((Addr *) &HuSndSettings);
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

s32 HuSndMusInit(void);

s32 HuSndSeInit(void);

// Makes the heap, the audio manager, the music and the sound effects, in this order.
s32 HuSndStartSub(void) {
    s32 result;

    alHeapInit(&HuSndHeap.heap, (u8 *) HuSndSettings.heapStart, HuSndSettings.heapSize);
    HuSndHeap.stat[0] = HuSndHeap.stat[1] = HuSndHeap.stat[2] = HuSndHeap.stat[3] = 0;
    result = HuSndFxdLoad();
    if (result != 0) {
        return result;
    }
    result = HuAudMgrInit((Addr *) &HuSndSettings, &HuSndHeap);
    if (result != 0) {
        return result;
    }
    result = HuSndMusInit();
    if (result != 0) {
        return result;
    }
    result = HuSndSeInit();
    if (result != 0) {
        return result;
    }
    HuAudMgrStart((Addr *) &HuSndSettings);
    HuSndF = 0x8000;
    return 0;
}

// Settings of the driver.
Addr* HuSndSettingsGet() {
    return (void *) &HuSndSettings;
}

// Number of effect settings in the ROM. Unused in the game.
s32 HuSndFxdNumGet() {
    if (HuSndF & 0x8000) {
        return HuSndFxd->num;
    }
    return 0;
}

// Always 0x610032, probably the version of the driver. Unused in the game.
s32 HuSndVersionGet() {
    return 0x610032;
}

// Free bytes in the heap of the driver. Unused in the game.
s32 HuSndHeapRestGet() {
    return HuSndHeap.heap.len - (HuSndHeap.heap.cur - HuSndHeap.heap.base);
}

// First of four values that the driver only clears. Unused in the game.
s32 HuSndStat0Get(void) {
    return HuSndStat0;
}

// Unused in the game.
void HuSndStat0Clear(void) {
    HuSndStat0 = 0;
}

// Unused in the game.
s32 HuSndStat1Get(void) {
    return HuSndStat1;
}

// Unused in the game.
s32 HuSndStat2Get(void) {
    return HuSndStat2;
}

// Unused in the game.
s32 HuSndStat3Get(void) {
    return HuSndStat3;
}

// Number of buffers of samples in use.
s32 HuSndDmaBufUsedGet(void) {
    return HuSndDmaBufUsed;
}

// Mono (1) or stereo (0).
void HuSndMonoSet(s32 monoF) {
    s32 i;

    HuSndMonoF = monoF & 1;
    for (i = 0; i < HuSndSeVoiceNum; i++) {
        HuSndSeVoice *voice = &HuSndSeVoiceTbl[i];

        if (voice->state == 1) {
            voice->flags |= 4;
        }
    }
}

// Always 0. Unused in the game.
s32 HuSndDummyGet(void) {
    return 0;
}

s32 HuSndOscInit(void **oscState, f32 *initVal, u8 type, u8 rate, u8 depth, u8 delay);
void HuSndOscStop(OscNode *node);
s32 HuSndOscUpdate(void *oscState, f32 *updateVal);

s32 HuSndMusHeadLoad(s32 size);

// Makes the music player, and loads the list of the pieces and the first instruments. Returns 0 if all is well.
s32 HuSndMusInit(void) {
    ALSeqpConfig config;
    OscNode *node;
    s16 count;
    s32 last;
    s32 i;
    s32 size;
    s32 seqSize;
    s32 bankSize;
    s32 bank;
    s32 table;

    last = 0;
    HuSndMusF = 0;
    HuSndMusState = 0;
    HuSndMusFadeSpeed = 0;
    HuSndMusMasterVol = 0x7FFF;
    HuSndMusPlayer = (ALSeqPlayer *) HuSndAlloc(0x7C);
    if (HuSndMusPlayer == NULL) {
        return 1;
    }
    config.maxVoices = HuSndSettings.musVoiceNum;
    config.maxEvents = HuSndSettings.musEventNum;
    config.maxChannels = 16;
    config.debugFlags = 0;
    config.heap = &HuSndHeap.heap;
    config.initOsc = HuSndOscInit;
    config.updateOsc = HuSndOscUpdate;
    config.stopOsc = HuSndOscStop;
    alCSPNew((ALCSPlayer *) HuSndMusPlayer, &config);
    if (HuSndSettings.musStart == 0) {
        return 0;
    }
    if (HuSndMusHeadLoad(4) != 0) {
        return 1;
    }
    count = HuSndMusHead->num;
    switch (HuSndMusHead->magic) {
        case 0x5331: // "S1"
            if (HuSndMusHeadLoad(count * 8 + 4) != 0) {
                return 1;
            }
            alSeqFileNew((ALSeqFile *) HuSndMusHead, (u8 *) HuSndSettings.musStart);
            seqSize = 0;
            for (i = 0; i < count; i++) {
                if (seqSize < ((ALSeqFile *) HuSndMusHead)->seqArray[i].len) {
                    seqSize = ((ALSeqFile *) HuSndMusHead)->seqArray[i].len;
                }
            }
            bankSize = HuSndSettings.bankEnd - HuSndSettings.bankStart;
            bank = HuSndSettings.bankStart;
            table = HuSndSettings.waveStart;
            size = bankSize;
            break;
        case 0x5332: // "S2"
            size = count;
            if (HuSndMusHeadLoad(size * 24 + 4) != 0) {
                return 1;
            }
            HuSndMusTbl = (HuSndMusEntry *) (count * 8 + 4 + (u8 *) HuSndMusHead);
            seqSize = 0;
            bankSize = 0;
            for (i = 0; i < count; i++) {
                if (((ALSeqFile *) HuSndMusHead)->seqArray[i].len >= 0) {
                    ((ALSeqFile *) HuSndMusHead)->seqArray[i].offset += HuSndSettings.musStart;
                    HuSndMusTbl[i].bankAddr += HuSndSettings.musStart;
                    HuSndMusTbl[i].waveAddr += HuSndSettings.musStart;
                    last = i;
                    if (bankSize < HuSndMusTbl[i].bankSize) {
                        bankSize = HuSndMusTbl[i].bankSize;
                    }
                    if (seqSize < ((ALSeqFile *) HuSndMusHead)->seqArray[i].len) {
                        seqSize = ((ALSeqFile *) HuSndMusHead)->seqArray[i].len;
                    }
                }
            }
            bank = HuSndMusTbl[last].bankAddr;
            table = HuSndMusTbl[last].waveAddr;
            size = HuSndMusTbl[last].bankSize;
            break;
        default:
            seqSize = HuSndSettings.musEnd - HuSndSettings.musStart;
            bankSize = HuSndSettings.bankEnd - HuSndSettings.bankStart;
            HuSndMusHead->num = 1;
            bank = HuSndSettings.bankStart;
            table = HuSndSettings.waveStart;
            size = bankSize;
            break;
    }
    if (bankSize == 0 || seqSize == 0) {
        return 0;
    }
    HuSndMusSeq = HuSndAlloc(0xF8);
    if (HuSndMusSeq == 0) {
        return 1;
    }
    seqSize += seqSize & 1;
    HuSndMusSeqBuf = HuSndAlloc(seqSize);
    if (HuSndMusSeqBuf == 0) {
        return 1;
    }
    bankSize += bankSize & 1;
    HuSndMusBank = HuSndAlloc(bankSize);
    if (HuSndMusBank == 0) {
        return 1;
    }
    size += size & 1;
    HuSndRomRead(bank, (u8 *) HuSndMusBank, size);
    alBnkfNew(HuSndMusBank, table);
    HuSndMusBankAddr = bank;
    HuSndOscFree = HuSndOscNode;
    node = HuSndOscNode;
    for (i = 0; i < 197; i++) {
        node->next = &HuSndOscNode[i + 1];
        node = node->next;
    }
    node->next = NULL;
    HuSndMusF = 0x8000;
    return 0;
}

// Loads the start of the music file.
s32 HuSndMusHeadLoad(s32 size) {
    HuSndMusHeadData *head;
    s32 result;

    size = (size & 1) + size;
    head = (HuSndMusHeadData *) HuSndAlloc(size);
    HuSndMusHead = head;
    if (head != NULL) {
        HuSndRomRead(HuSndSettings.musStart, (u8 *) head, size);
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

// Loads the instruments and notes of a piece, a part in every call, and then starts it.
void HuSndMusLoad(void) {
    HuSndMusEntry *entry;
    s32 start;
    s32 table;
    s32 size;
    s32 offset;
    u8 bank;
    ALSeqData *seq;
    u32 source;
    u32 end;

    if (HuSndMusF & 0x10) {
        return;
    }
    bank = 0;
    if (HuSndMusHead->magic == 0x5332) {
        entry = &HuSndMusTbl[HuSndMusNo];
        start = entry->bankAddr;
        table = entry->waveAddr;
        size = entry->bankSize;
        bank = entry->bankNo;
        if (start != HuSndMusBankAddr) {
            if (HuSndMusF & 0x100) {
                offset = size - HuSndMusBankRest;
                if (HuSndMusBankRest > 0x4000) {
                    size = 0x4000;
                } else {
                    size = HuSndMusBankRest;
                }
                HuSndRomRead(start + offset, (u8 *) (offset + HuSndMusBank), size);
                HuSndMusBankRest -= size;
                if (HuSndMusBankRest != 0) {
                    return;
                }
                HuSndMusF &= ~0x100;
            } else {
                if (size > 0x4000) {
                    HuSndMusBankRest = size - 0x4000;
                    HuSndMusF |= 0x100;
                    HuSndRomRead(start, (u8 *) HuSndMusBank, 0x4000);
                    return;
                }
                HuSndRomRead(start, (u8 *) HuSndMusBank, size);
            }
            alBnkfNew(HuSndMusBank, table);
            HuSndMusBankAddr = start;
            return;
        }
    }
    if (!(HuSndMusF & 0x200)) {
        HuSndMusF |= 0x200;
        switch (HuSndMusHead->magic) {
            case 0x5331: // "S1"
            case 0x5332: // "S2"
                seq = &((ALSeqFile *) HuSndMusHead)->seqArray[HuSndMusNo];
                size = seq->len;
                source = (u32) seq->offset;
                break;
            default:
                end = HuSndSettings.musEnd;
                source = HuSndSettings.musStart;
                size = end - source;
                break;
        }
        HuSndRomRead(source, (u8 *) HuSndMusSeqBuf, size + (size & 1));
        return;
    }
    alSeqpSetBank(HuSndMusPlayer, ((ALBankFile *) HuSndMusBank)->bankArray[bank]);
    alCSeqNew((ALCSeq *) HuSndMusSeq, (u8 *) HuSndMusSeqBuf);
    alSeqpSetSeq(HuSndMusPlayer, (ALSeq *) HuSndMusSeq);
    if (HuSndMusF & 8) {
        alSeqpSetVol(HuSndMusPlayer, 0);
    } else {
        alSeqpSetVol(HuSndMusPlayer, HuSndMusMasterVol * HuSndMusVol / 32767);
    }
    if (HuSndMusF & 2) {
        HuSndMusF &= ~1;
    } else {
        alSeqpPlay(HuSndMusPlayer);
        HuSndMusF = 0x8000;
    }
}

// Called for each frame of sound: state and fades of the music.
void HuSndMusMain(void) {
    s32 state;
    s16 volume;

    state = alSeqpGetState(HuSndMusPlayer);
    switch (state) {
        case 1:
            if (HuSndMusState != 2) {
                HuSndMusState = 1;
            }
            break;
        case 2:
            HuSndMusState = state;
            if (HuSndMusF & 3) {
                HuSndMusState = 1;
            }
            break;
        default:
            if (HuSndMusF & 1) {
                HuSndMusState = 1;
                HuSndMusLoad();
            } else {
                HuSndMusState = 0;
                if (HuSndMusF & 2) {
                    HuSndMusState = 1;
                }
            }
            break;
    }
    if (HuSndMusF & 4) {
        if (state == 0) {
            alSeqpPlay(HuSndMusPlayer);
            HuSndMusF &= ~4;
        }
        HuSndMusState = 1;
    }
    if (state != 0) {
        if (HuSndMusFadeSpeed > 0.0f) {
            HuSndMusFadePos += HuSndMusFadeSpeed;
            if (HuSndMusFadePos >= HuSndMusMasterVol) {
                alSeqpStop(HuSndMusPlayer);
                HuSndMusState = 2;
                HuSndMusFadeSpeed = 0.0f;
            } else if (HuSndMusFadePos != 0.0f) {
                volume = HuSndMusMasterVol - HuSndMusFadePos;
                if (HuSndMusVolLast != volume) {
                    alSeqpSetVol(HuSndMusPlayer, volume * HuSndMusVol / 32767);
                    HuSndMusVolLast = volume;
                }
            }
        }
        if (HuSndMusFadeSpeed < 0.0f && !(HuSndMusF & 8)) {
            HuSndMusFadePos -= HuSndMusFadeSpeed;
            if (HuSndMusFadePos >= HuSndMusMasterVol) {
                HuSndMusFadeSpeed = 0.0f;
                volume = HuSndMusMasterVol;
            } else {
                volume = HuSndMusFadePos;
            }
            if (HuSndMusVolLast != volume) {
                alSeqpSetVol(HuSndMusPlayer, volume * HuSndMusVol / 32767);
                HuSndMusVolLast = volume;
            }
        }
    }
}

// Ends the music player.
void HuSndMusKill(void) {
    alSeqpStop(HuSndMusPlayer);
    alSeqpDelete(HuSndMusPlayer);
}

// Where the music is in the ROM.
void HuSndMusRomSet(s32 musStart, s32 musEnd, s32 bankStart, s32 bankEnd, s32 waveStart) {
    HuSndSettings.musStart = musStart;
    HuSndSettings.musEnd = musEnd;
    HuSndSettings.bankStart = bankStart;
    HuSndSettings.bankEnd = bankEnd;
    HuSndSettings.waveStart = waveStart;
}

// Plays a piece of music.
s16 HuSndMusPlay(s16 musNo) {
    return HuSndMusPlayEx(musNo, 0, 0);
}

// Plays a piece of music. mode 1: the old piece fades out in param frames, 2: the new one fades in, 3: param is the volume.
s32 HuSndMusPlayEx(s16 musNo, s32 mode, s32 param) {
    s8 volume;

    if (!(HuSndMusF & 0x8000)) {
        return -1;
    }
    if (musNo >= HuSndMusHead->num || musNo < 0) {
        return -1;
    }
    HuSndMusF = 0x8010;
    switch (HuSndMusHead->magic) {
        case 0x5332: // "S2"
            if (((ALSeqFile *) HuSndMusHead)->seqArray[musNo].len < 0) {
                HuSndMusF = 0x8000;
                return -1;
            }
            volume = ((u8 (*)[16]) HuSndMusTbl)[musNo][1];
            break;
        case 0x5331: // "S1"
            if (((ALSeqFile *) HuSndMusHead)->seqArray[musNo].len < 0) {
                return -1;
            }
        default:
            volume = 127;
            break;
    }
    HuSndMusVol = HuSndVolConv(volume);
    switch (mode) {
        case 1:
            if (HuSndMusStateGet() == 1) {
                HuSndMusFadeOut(param);
            }
            break;
        case 2:
            if (param >= 2) {
                HuSndMusFadePos = 0.0f;
                HuSndMusVolLast = 0;
                HuSndMusFadeSpeed = -(HuSndMusMasterVol / (f32) param);
                HuSndMusF |= 8;
            }
            break;
        case 3:
            HuSndMusVol = HuSndVolConv(param);
        default:
            HuSndMusFadeSpeed = 0.0f;
            break;
    }
    if (mode != 1 && HuSndMusStateGet() == 1) {
        alSeqpStop(HuSndMusPlayer);
    }
    HuSndMusState = 1;
    HuSndMusNo = musNo;
    HuSndMusF = (HuSndMusF | 1) & ~0x10;
    return 0;
}

// 0: stopped, 1: playing, 2: stopping, 0x100: paused, 0x200: starting.
s32 HuSndMusStateGet(void) {

    if (HuSndMusF & 2) {
        return 0x100;
    }
    if (HuSndMusF & 1) {
        return 0x200;
    }
    return HuSndMusState;
}

// Number of pieces of music. Unused in the game.
s16 HuSndMusNumGet(void) {
    s32 num;

    if (HuSndMusF & 0x8000) {
        num = HuSndMusHead->num;
    } else {
        num = 0;
    }
    return num;
}

// Piece that plays. Unused in the game.
s16 HuSndMusNoGet(void) {
    return HuSndMusNo;
}

// Stops the music.
void HuSndMusStop(void) {
    s32 channel;

    if (HuSndMusF & 0x8000) {
        HuSndMusF |= 0x10;
        if (HuSndMusStateGet() == 1) {
            channel = 0;
            do {
                alSeqpSetChlFXMix(HuSndMusPlayer, channel & 0xFF, 0);
                channel++;
            } while ((u32) (channel & 0xFF) < 0x10);
            alSeqpStop(HuSndMusPlayer);
            HuSndMusState = 2;
        }
        HuSndMusF = 0x8000;
    }
}

// Fades the music out in time frames.
void HuSndMusFadeOut(s16 time) {
    if ((HuSndMusState == 1) && !(HuSndMusF & 2)) {
        if (time < 0) {
            time = 1;
        }
        HuSndMusFadePos = 0;
        HuSndMusVolLast = HuSndMusMasterVol;
        HuSndMusFadeSpeed = (f32) HuSndMusMasterVol / time;
    }
}

// Frames that a fade still takes, below 0 for a fade in. Unused in the game.
s16 HuSndMusFadeTimeGet(void) {
    f32 speed;
    s32 time;
    s16 result;

    if (HuSndMusState != 1) {
        return 0;
    }
    if (HuSndMusFadeSpeed == 0.0f) {
        return 0;
    }
    if (HuSndMusFadeSpeed < 0.0f) {
        speed = -HuSndMusFadeSpeed;
    } else {
        speed = HuSndMusFadeSpeed;
    }
    time = HuSndMusMasterVol / speed - HuSndMusFadePos / speed;
    result = time;
    if (HuSndMusFadeSpeed < 0.0f) {
        result = -time;
    }
    return result;
}

// Volume of the piece (0 to 127).
void HuSndMusVolSet(s8 vol) {
    if (HuSndMusF & 0x8000) {
        HuSndMusVol = HuSndVolConv(vol);
        alSeqpSetVol(HuSndMusPlayer, HuSndMusMasterVol * HuSndMusVol / 32767);
    }
}

// Volume of all music (0 to 127). Ends a fade.
void HuSndMusMasterVolSet(s8 vol) {
    if (HuSndMusF & 0x8000) {
        HuSndMusFadeSpeed = 0.0f;
        HuSndMusMasterVol = HuSndVolConv(vol);
        alSeqpSetVol(HuSndMusPlayer, HuSndMusMasterVol * HuSndMusVol / 32767);
    }
}

// Volume of the piece (0 to 127).
s8 HuSndMusVolGet(void) {
    s32 vol;

    vol = HuSndMusVol;
    if (vol < 0) {
        vol += 0xFF;
    }
    return ((vol << 0x10) >> 0x18);
}

// Speed of the music in beats per minute.
void HuSndMusTempoSet(s16 tempo) {
    s16 bpm;

    bpm = tempo;
    if (HuSndMusF & 0x8000) {
        if ((tempo << 0x10) <= 0) {
            bpm = 1;
        }
        alSeqpSetTempo(HuSndMusPlayer, ((60.0f / bpm) * 1000.0f * 1000.0f));
    }
}

// Speed of the music in beats per minute.
s16 HuSndMusTempoGet(void) {
    s32 usec;

    if (HuSndMusF & 0x8000) {
        usec = alCSPGetTempo((ALCSPlayer *) HuSndMusPlayer);
        if (usec == 0) {
            return 0;
        }
        return 60.0f / (usec / 1000000.0f);
    }
    return 0;
}

// Pauses the music.
void HuSndMusPause(void) {
    s32 flags;

    flags = HuSndMusF | 0x10;
    HuSndMusF = flags & ~4;
    if (!(flags & 2)) {
        if (HuSndMusStateGet() == 1) {
            alSeqpStop(HuSndMusPlayer);
        }
        HuSndMusF |= 2;
    }
    HuSndMusF &= ~0x10;
}

// Goes on after a pause, with a fade in of time frames.
void HuSndMusResume(s16 time) {
    if (HuSndMusF & 2) {
        HuSndMusF |= 0x10;
        HuSndMusF &= ~2;
        if (HuSndMusF & 1) {
            HuSndMusF &= ~0x10;
            return;
        }
        if (time != 0 && HuSndMusFadeSpeed <= 0.0f) {
            HuSndMusFadePos = 0.0f;
            HuSndMusVolLast = 0;
            alSeqpSetVol(HuSndMusPlayer, 0);
            HuSndMusFadeSpeed = -((f32) HuSndMusMasterVol / time);
        }
        HuSndMusF |= 4;
        HuSndMusState = 1;
        HuSndMusF &= ~0x10;
    }
}

// A channel of the music.
typedef struct HuSndMusChannel {
    /* 0x00 */ s32 program;
    /* 0x04 */ u8 vol;
    /* 0x05 */ u8 pan;
    /* 0x06 */ u8 fxMix;
} HuSndMusChannel;

// Instrument, volume, position and effect of a channel of the music.
void HuSndMusChannelGet(u8 channel, HuSndMusChannel *dst) {
    s32 flags;

    if (!(HuSndMusF & 0x8000)) {
        return;
    }
    flags = HuSndMusF | 0x10;
    HuSndMusF = flags;
    if (HuSndMusState == 1) {
        // NO-EFFECT-REVIEW: both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if.
        if (flags < 0) {
            dst->program = alSeqpGetChlProgram(HuSndMusPlayer, channel);
            dst->vol = alSeqpGetChlVol(HuSndMusPlayer, channel);
            dst->pan = alSeqpGetChlPan(HuSndMusPlayer, channel);
            dst->fxMix = alSeqpGetChlFXMix(HuSndMusPlayer, channel);
            HuSndMusF &= ~0x10;
        } else {
            dst->program = alSeqpGetChlProgram(HuSndMusPlayer, channel);
            dst->vol = alSeqpGetChlVol(HuSndMusPlayer, channel);
            dst->pan = alSeqpGetChlPan(HuSndMusPlayer, channel);
            dst->fxMix = alSeqpGetChlFXMix(HuSndMusPlayer, channel);
            HuSndMusF &= ~0x10;
        }
    }
}

// Starts an oscillator (tremolo or vibrato) of a note. The sound library calls it.
s32 HuSndOscInit(void **oscState, f32 *initVal, u8 type, u8 rate, u8 depth, u8 delay) {
    OscNode *node;
    MusOsc *osc;
    s32 deltaTime = 0;
    s32 cents;

    node = HuSndOscFree;
    if (node != NULL) {
        osc = (MusOsc *)node;
        HuSndOscFree = node->next;
        osc->type = type;
        *oscState = osc;
        deltaTime = delay << 14;
        switch (type) {
            case OSC_VOL_SINE:
                osc->count = 0;
                osc->period = 259 - rate;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127 - osc->a.b.depth;
                *initVal = osc->a.b.center;
                break;
            case OSC_VOL_SINE_BELOW:
            case OSC_VOL_SINE_ABOVE:
                osc->count = 0;
                osc->period = 259 - rate;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127;
                *initVal = 127.0f;
                break;
            case OSC_VOL_SQUARE:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                osc->a.b.alt = 127 - depth;
                osc->a.b.depth = osc->a.b.center = 127;
                *initVal = 127.0f;
                break;
            case OSC_VOL_SAW_DOWN:
                osc->period = 256 - rate;
                osc->count = 0;
                osc->a.b.center = depth;
                osc->a.b.depth = 127;
                *initVal = 127.0f;
                break;
            case OSC_VOL_SAW_UP:
                osc->period = 256 - rate;
                osc->count = 0;
                osc->a.b.center = depth;
                osc->a.b.depth = 127 - depth;
                *initVal = osc->a.b.depth;
                break;
            case OSC_VOL_TRIANGLE:
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127 - osc->a.b.depth;
                osc->phase = 0;
                *initVal = osc->a.b.center;
                break;
            case OSC_VOL_TRIANGLE_BELOW:
            case OSC_VOL_TRIANGLE_ABOVE:
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                osc->a.b.depth = depth >> 1;
                osc->a.b.center = 127;
                osc->phase = 0;
                *initVal = osc->a.b.center;
                break;
            case OSC_PITCH_SINE:
            case OSC_PITCH_SINE_LOW:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->count = 0;
                osc->period = 259 - rate;
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SQUARE:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                cents = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-cents);
                *initVal = osc->b.f = alCents2Ratio(cents);
                break;
            case OSC_PITCH_SAW_DOWN:
                osc->count = osc->period = 256 - rate;
                cents = HuSndOscDepthCents(depth);
                osc->a.i = cents;
                osc->b.i = cents * 2;
                *initVal = alCents2Ratio(osc->a.i);
                break;
            case OSC_PITCH_SAW_UP:
                osc->count = osc->period = 256 - rate;
                cents = HuSndOscDepthCents(depth);
                osc->a.i = -cents;
                osc->b.i = cents * 2;
                *initVal = alCents2Ratio(osc->a.i);
                break;
            case OSC_PITCH_SQUARE_LOW:
                osc->count = osc->period = 256 - rate;
                osc->phase = 0;
                cents = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-cents);
                osc->b.f = alCents2Ratio(cents);
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SQUARE_HIGH:
                osc->count = osc->period = 256 - rate;
                osc->phase = 1;
                cents = HuSndOscDepthCents(depth);
                osc->a.f = alCents2Ratio(-cents);
                osc->b.f = alCents2Ratio(cents);
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SAW_DOWN2:
                osc->period = 256 - rate;
                osc->count = 0;
                cents = HuSndOscDepthCents(depth);
                osc->a.i = cents;
                osc->b.i = cents * 2;
                *initVal = 1.0f;
                break;
            case OSC_PITCH_SAW_UP2:
                osc->period = 256 - rate;
                osc->count = 0;
                cents = HuSndOscDepthCents(depth);
                osc->a.i = -cents;
                osc->b.i = cents * 2;
                *initVal = 1.0f;
                break;
            case OSC_PITCH_TRIANGLE:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->phase = 0;
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                *initVal = 1.0f;
                break;
            case OSC_PITCH_TRIANGLE_LOW:
                osc->a.f = HuSndOscDepthCents(depth);
                osc->phase = 2;
                osc->count = 0;
                osc->period = (259 - rate) / 4;
                *initVal = 1.0f;
                break;
            case 0xC9:
                cents = HuSndOscDepthCents(depth);
                osc->a.f = cents;
                osc->count = 0;
                osc->period = 259 - rate;
                osc->phase = delay;
                *initVal = alCents2Ratio(-cents);
                deltaTime = 1 << 14;
                break;
            default:
                deltaTime = 0xFF << 14;
                break;
        }
    }
    return deltaTime;
}

// Next value of an oscillator. Returns the time until the next call.
s32 HuSndOscUpdate(void *oscState, f32 *updateVal) {
    MusOsc *osc = oscState;
    s32 deltaTime = 16000;
    f32 value;

    switch (osc->type) {
        case OSC_VOL_SINE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value = sinf(value * 6.2831853) * osc->a.b.depth;
            *updateVal = osc->a.b.center + value;
            break;
        case OSC_VOL_SINE_BELOW:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value = sinf(value * 3.14159265) * osc->a.b.depth;
            *updateVal = value < 0.0f ? osc->a.b.center + value : osc->a.b.center - value;
            break;
        case OSC_VOL_SINE_ABOVE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value = sinf(value * 3.14159265) * osc->a.b.depth;
            *updateVal = value < 0.0f ? osc->a.b.center - value : osc->a.b.center + value;
            break;
        case OSC_VOL_SQUARE:
            if (osc->phase == 0) {
                *updateVal = osc->a.b.alt;
                osc->phase = 1;
            } else {
                *updateVal = osc->a.b.center;
                osc->phase = 0;
            }
            deltaTime *= osc->period;
            break;
        case OSC_VOL_SAW_DOWN:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value *= osc->a.b.center;
            *updateVal = osc->a.b.depth - value;
            break;
        case OSC_VOL_SAW_UP:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value *= osc->a.b.center;
            *updateVal = osc->a.b.depth + value;
            break;
        case OSC_VOL_TRIANGLE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase++;
                osc->phase &= 3;
            }
            value = osc->count / (f32) osc->period;
            switch (osc->phase) {
                case 0:
                    value *= osc->a.b.depth;
                    break;
                case 1:
                    value = 1.0f - value;
                    value *= osc->a.b.depth;
                    break;
                case 2:
                    value = -value;
                    value *= osc->a.b.depth;
                    break;
                case 3:
                    value -= 1.0f;
                    value *= osc->a.b.depth;
                    break;
            }
            *updateVal = osc->a.b.center + value;
            break;
        case OSC_VOL_TRIANGLE_BELOW:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase++;
                osc->phase &= 1;
            }
            value = osc->count / (f32) osc->period;
            switch (osc->phase) {
                case 0:
                    value = -value;
                    value *= osc->a.b.depth;
                    break;
                case 1:
                    value -= 1.0f;
                    value *= osc->a.b.depth;
                    break;
            }
            *updateVal = osc->a.b.center + value;
            break;
        case OSC_VOL_TRIANGLE_ABOVE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase++;
                osc->phase &= 1;
            }
            value = osc->count / (f32) osc->period;
            switch (osc->phase) {
                case 0:
                    value *= osc->a.b.depth;
                    break;
                case 1:
                    value = 1.0f - value;
                    value *= osc->a.b.depth;
                    break;
            }
            *updateVal = osc->a.b.center + value;
            break;
        case OSC_PITCH_SINE:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value = sinf(value * 6.2831853) * osc->a.f;
            *updateVal = alCents2Ratio(value);
            break;
        case OSC_PITCH_SINE_LOW:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value = sinf(value * 6.2831853) * -osc->a.f;
            *updateVal = alCents2Ratio(value);
            break;
        case OSC_PITCH_SQUARE:
        case OSC_PITCH_SQUARE_LOW:
        case OSC_PITCH_SQUARE_HIGH:
            if (osc->phase == 0) {
                osc->phase = 1;
                *updateVal = osc->a.f;
            } else {
                osc->phase = 0;
                *updateVal = osc->b.f;
            }
            deltaTime *= osc->period;
            break;
        case OSC_PITCH_SAW_DOWN:
        case OSC_PITCH_SAW_DOWN2:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value *= osc->b.i;
            value = osc->a.i - value;
            *updateVal = alCents2Ratio(value);
            break;
        case OSC_PITCH_SAW_UP:
        case OSC_PITCH_SAW_UP2:
            osc->count++;
            if (osc->count > osc->period) {
                osc->count = 0;
            }
            value = osc->count / (f32) osc->period;
            value *= osc->b.i;
            value += osc->a.i;
            *updateVal = alCents2Ratio(value);
            break;
        case OSC_PITCH_TRIANGLE:
        case OSC_PITCH_TRIANGLE_LOW:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
                osc->phase++;
                osc->phase &= 3;
            }
            value = osc->count / (f32) osc->period;
            switch (osc->phase) {
                case 0:
                    value *= osc->a.f;
                    break;
                case 1:
                    value = 1.0f - value;
                    value *= osc->a.f;
                    break;
                case 2:
                    value = -value;
                    value *= osc->a.f;
                    break;
                case 3:
                    value -= 1.0f;
                    value *= osc->a.f;
                    break;
            }
            *updateVal = alCents2Ratio(value);
            break;
        case 0xC9:
            osc->count++;
            if (osc->count >= osc->period) {
                osc->count = 0;
            }
            if (osc->phase != 0) {
                if (osc->count == 0) {
                    osc->a.f = HuSndOscDepthCents(0x61);
                    osc->period = 14;
                    *updateVal = 1.0f;
                    deltaTime = osc->phase << 14;
                    osc->phase = 0;
                } else {
                    value = osc->count / (f32) osc->period;
                    value = osc->a.f - value * osc->a.f;
                    *updateVal = alCents2Ratio(-value);
                }
            } else {
                value = osc->count / (f32) osc->period;
                value = sinf(value * 6.2831853) * osc->a.f;
                *updateVal = alCents2Ratio(value);
            }
            break;
    }
    return deltaTime;
}

// Gives an oscillator back.
void HuSndOscStop(OscNode *node) {
    node->next = HuSndOscFree;
    HuSndOscFree = node;
}

// Strength of a vibrato in cents: 1.031 to the power of depth.
f32 HuSndOscDepthCents(u8 depth) {
    f32 base = 1.0309929847717285f;
    f32 result = 1.0f;

    while (depth != 0) {
        if (depth & 1) {
            result *= base;
        }
        depth >>= 1;
        base *= base;
    }
    return result;
}

// Makes the sound effect player and loads the sound effect file. Returns 0 if all is well.
s32 HuSndSeInit(void) {
    ALSndpConfig config;
    HuSndSeFileHead *header;
    s32 size;
    s32 addr;
    HuSndSeVoice *voice;
    s32 i;

    HuSndSeF = 0;
    HuSndSeScriptHead = NULL;
    HuSndSeExtraTbl = NULL;
    config.maxSounds = HuSndSeVoiceNum = HuSndSettings.seAutoVoiceNum + HuSndSettings.seFixedVoiceNum;
    config.maxEvents = HuSndSettings.seEventNum;
    config.heap = &HuSndHeap.heap;
    HuSndSePlayer = (ALSndPlayer *) HuSndAlloc(sizeof(ALSndPlayer));
    if (HuSndSePlayer == NULL) {
        return 1;
    }
    HuSndpNew(HuSndSePlayer, &config);
    HuSndSeVoiceTbl = (HuSndSeVoice *) HuSndAlloc(HuSndSeVoiceNum * sizeof(HuSndSeVoice));
    if (HuSndSeVoiceTbl == NULL) {
        return 1;
    }
    HuSndSePitchDef = 0;
    HuSndSeVolDef = 0x7F;
    HuSndSePanDef = 0x40;
    HuSndSeFxMixDef = 0;
    HuSndSeMasterVolCur = HuSndSeMasterVol = 0x7FFF;
    HuSndSePlayNum = 0;
    HuSndSeFadeSpeed = 0.0f;
    for (i = 0; i < HuSndSeVoiceNum; i++) {
        voice = &HuSndSeVoiceTbl[i];
        voice->state = 0;
        voice->soundState = 0;
        voice->flags = 0;
        voice->soundId = -1;
        voice->priority = 0;
        voice->vol = HuSndSeVolDef;
        voice->pan = voice->basePan = HuSndSePanDef;
        voice->fxMix = HuSndSeFxMixDef;
        voice->pitch = voice->scriptPitch = HuSndSePitchDef;
        voice->posPitch = 1.0f;
        voice->type = 0;
    }
    if (HuSndSePosInit() != 0) {
        return 1;
    }
    if (HuSndSeHeadLoad(4) != 0) {
        return 1;
    }
    switch (HuSndSeHead->magic) {
        case 0x5431: // "T1"
            if (HuSndSettings.seBankStart == 0) {
                return 0;
            }
            size = HuSndSeHead->num;
            if (HuSndSeHeadLoad(size * 8 + 4) != 0) {
                return 1;
            }
            i = HuSndSeBankLoad();
            if (i != 0) {
                return i - 1;
            }
            break;
        case 0x5432: // "T2"
        case 0x5433: // "T3"
            size = HuSndSeHead->num;
            size = size * 8 + 4;
            if (HuSndSeHeadLoad(size) != 0) {
                return 1;
            }
            addr = size + HuSndSettings.seStart;
            addr += size % 8;
            size = 0x24;
            header = (HuSndSeFileHead *) HuSndAlloc(size);
            if (header == NULL) {
                return 1;
            }
            HuSndRomRead(addr, (u8 *) header, size);
            header->bankAddr = HuSndSettings.seStart + header->bankAddr;
            header->waveAddr = HuSndSettings.seStart + header->waveAddr;
            i = HuSndSeSoundLoad(header);
            if (i != 0) {
                return i - 1;
            }
            if (HuSndSeScriptLoad((HuSndSeFileHead *) header) != 0) {
                return 1;
            }
            if (HuSndSeHead->magic != 0x5432) {
                i = HuSndSeExtraLoad((HuSndSeFileHead *) header);
                if (i != 0) {
                    return i - 1;
                }
                if (HuSndSeEchoInit() != 0) {
                    return 1;
                }
            }
            break;
        default:
            if (HuSndSettings.seBankStart == 0) {
                return 0;
            }
            i = HuSndSeBankLoad();
            if (i != 0) {
                return i - 1;
            }
            HuSndSeHead->num = HuSndBankSoundNumGet((ALBankFile *) HuSndSeBank);
            break;
    }
    HuSndSeF = 0x8000;
    return 0;
}

// Loads the start of the sound effect file.
s32 HuSndSeHeadLoad(s32 size) {
    size += size & 1;
    HuSndSeHead = (HuSndSeHeadData *) HuSndAlloc(size);
    if (HuSndSeHead == NULL) {
        return 1;
    }
    if (HuSndSettings.seStart == 0) {
        HuSndSeHead->magic = 0;
    } else {
        HuSndRomRead(HuSndSettings.seStart, (u8 *) HuSndSeHead, size);
    }
    return 0;
}

// Loads the sounds of the old formats, a bank file.
s32 HuSndSeBankLoad(void) {
    s32 size = HuSndSettings.seBankEnd - HuSndSettings.seBankStart;

    if (size == 0) {
        return 1;
    }
    size += size & 1;
    HuSndSeBank = (HuSndSeBankData *) HuSndAlloc(size);
    if (HuSndSeBank == NULL) {
        return 2;
    }
    HuSndRomRead(HuSndSettings.seBankStart, (u8 *) HuSndSeBank, size);
    if (HuSndSeBank->magic != 0x4231) {
        return 1;
    }
    alBnkfNew((ALBankFile *) HuSndSeBank, (u8 *) HuSndSettings.seWaveStart);
    return 0;
}

// Loads the sounds of the formats T2 and T3, and turns their offsets into addresses.
s32 HuSndSeSoundLoad(HuSndSeFileHead *head) {
    s32 size;
    s32 i;
    ALSound *sound;
    ALWaveTable *wave;

    size = head->bankSize;
    if (size == 0) {
        return 1;
    }
    size += size & 1;
    HuSndSeBank = (HuSndSeBankData *) HuSndAlloc(size);
    if (HuSndSeBank == NULL) {
        return 2;
    }
    HuSndSettings.seBankStart = head->bankAddr;
    HuSndRomRead(HuSndSettings.seBankStart, (u8 *) HuSndSeBank, size);
    for (i = 0; i < head->soundNum; i++) {
        sound = &((ALSound *) HuSndSeBank)[i];
        if (sound->flags == 0) {
            sound->flags = 1;
            sound->envelope = (ALEnvelope *) ((s32) sound->envelope + (s32) HuSndSeBank);
            wave = sound->wavetable = (ALWaveTable *) ((s32) sound->wavetable + (s32) HuSndSeBank);
            if (wave->flags == 0) {
                wave->flags = 1;
                wave->base += head->waveAddr;
                wave->waveInfo.adpcmWave.book = (ALADPCMBook *) ((s32) wave->waveInfo.adpcmWave.book + (s32) HuSndSeBank);
                if (wave->waveInfo.adpcmWave.loop != NULL) {
                    wave->waveInfo.adpcmWave.loop = (ALADPCMloop *) ((s32) wave->waveInfo.adpcmWave.loop + (s32) HuSndSeBank);
                }
            }
        }
    }
    return 0;
}

// Loads the additional settings of format T3.
s32 HuSndSeExtraLoad(HuSndSeFileHead *head) {
    s32 size;

    if (head->extraAddr == 0) {
        return 1;
    }
    if (head->extraSize == 0) {
        return 1;
    }
    size = head->extraSize;
    size += size & 1;
    HuSndSeExtraTbl = (HuSndSeExtra *) HuSndAlloc(size);
    if (HuSndSeExtraTbl == NULL) {
        return 2;
    }
    head->extraAddr += HuSndSettings.seStart;
    HuSndRomRead(head->extraAddr, (u8 *) HuSndSeExtraTbl, size);
    return 0;
}

void HuSndSeScriptKill(s16 voiceNo);

// Loads the scripts of the sound effects.
s32 HuSndSeScriptLoad(HuSndSeFileHead *head) {
    s32 size;
    s32 i;

    if (head->scriptAddr == 0 || head->scriptSize == 0) {
        return 0;
    }
    size = head->scriptSize;
    size += size & 1;
    HuSndSeScriptHead = (HuSndSeScriptFile *) HuSndAlloc(size);
    if (HuSndSeScriptHead == NULL) {
        return 1;
    }
    head->scriptAddr += HuSndSettings.seStart;
    HuSndRomRead(head->scriptAddr, (u8 *) HuSndSeScriptHead, size);
    *(s32 *) HuSndSeScriptHead = (s32) HuSndSeScriptHead + (s32) HuSndSeScriptHead->scriptTbl;
    HuSndSeScriptHead->pitchTbl = (u16 *) ((s32) HuSndSeScriptHead + (s32) HuSndSeScriptHead->pitchTbl);
    HuSndSeScriptTbl = (HuSndSeScript *) HuSndAlloc(HuSndSeVoiceNum * sizeof(HuSndSeScript));
    if (HuSndSeScriptTbl == NULL) {
        return 1;
    }
    for (i = 0; i < HuSndSeVoiceNum; i++) {
        HuSndSeScriptKill(i);
    }
    HuSndSeScriptSkip = 0;
    return 0;
}

// Marks the volume of all voices as changed.
void HuSndSeVolUpdateAll(void) {
    s32 i;

    for (i = 0; i < HuSndSeVoiceNum; i++) {
        if (HuSndSeVoiceTbl[i].state == 1) {
            HuSndSeVoiceTbl[i].flags |= 2;
        }
    }
}

void HuSndSeScriptStart(s16 scriptNo, s16 voiceNo, s8 voiceType);

// Starts a voice that HuSndSePlay has prepared.
void HuSndSeVoiceStart(s16 voiceNo) {
    HuSndSeInfo info;
    HuSndSeVoice *voice;

    if (!(HuSndSeF & 0x10)) {
        voice = &HuSndSeVoiceTbl[voiceNo];
        voice->flags &= ~0x1000;
        voice->state = 0;
        HuSndSeInfoGet(voice->seNo, &info);
        voice->sound = info.sound;
        if (voice->sound != NULL) {
            voice->soundId = alSndpAllocate(HuSndSePlayer, voice->sound);
            if (voice->soundId >= 0) {
                alSndpSetPriority(HuSndSePlayer, voice->soundId, voice->priority + 11);
                HuSndSeScriptStart(info.scriptNo, voiceNo, voice->type);
                if (!(info.flags & 0x100)) {
                    HuSndSeScriptMain(voiceNo);
                    HuSndSeEchoCreate(voiceNo, info.echoVol);
                }
                voice->flags |= 0xF;
                HuSndSeVoiceUpdate(voiceNo);
                alSndpSetSound(HuSndSePlayer, voice->soundId);
                alSndpPlay(HuSndSePlayer);
                voice->state = 1;
            }
        }
    }
}

// Reads the settings of a sound effect from the file, whichever format it has.
HuSndSeEntry *HuSndSeInfoGet(s16 seNo, HuSndSeInfo *info) {
    HuSndSeEntry *entry;
    HuSndSeEntry *result;
    HuSndSeExtra *extra;

    info->seNo = seNo;
    info->vol = 0x7F;
    info->pan = 0x40;
    info->scriptNo = -1;
    info->flags = 0;
    info->fxMix = 0;
    info->echoVol = 0;
    info->minVol = 0;
    info->playerVoice = 0;
    info->groupNo = 0;
    switch (HuSndSeHead->magic) {
        case 0x5431: { // "T1"
                HuSndSeEntry *data = (HuSndSeEntry *) ((u8 *) ((HuSndSeEntry *) HuSndSeHead + seNo) + 4);

                result = data;
            info->sound = (ALSound *) HuSndBankSoundGet((ALBankFile *) HuSndSeBank, result->panScript, result->volScript, result->minVol);
            info->pitch = result->freq / (f32) HuSndSettings.outputFrequency;
            info->priorityVoice = result->priorityVoice;
            break;
        }
        case 0x5432: // "T2"
        case 0x5433: // "T3"
            result = entry = (HuSndSeEntry *) ((u8 *) HuSndSeHead + seNo * sizeof(HuSndSeEntry) + 4);
            info->sound = (ALSound *) &HuSndSeBank[result->soundNo & 0x1FFF];
            if (result->soundNo & 0x8000) {
                info->flags |= 0x10;
            }
            if (entry->soundNo & 0x4000) {
                info->flags |= 0x40;
            }
            if (entry->soundNo & 0x2000) {
                info->groupNo = 1;
            }
            if (entry->panScript < 0 && HuSndSeScriptHead != NULL) {
                info->scriptNo = ((entry->panScript & 0x7F) << 8) + entry->volScript;
            } else {
                info->vol = (s8) entry->volScript & 0x7F;
                info->pan = entry->panScript & 0x7F;
                if ((s8) entry->volScript < 0) {
                    info->flags |= 0x100;
                }
            }
            info->minVol = entry->minVol;
            info->pitch = entry->freq / (f32) HuSndSettings.outputFrequency;
            info->priorityVoice = entry->priorityVoice;
            if (HuSndSeHead->magic != 0x5432 && HuSndSeExtraTbl != NULL) {
                extra = &HuSndSeExtraTbl[seNo];
                info->fxMix = extra->fxMix;
                info->echoVol = extra->echoVol;
                info->playerVoice = extra->playerVoice;
                info->groupNo = extra->groupNo;
            }
            break;
        default:
            result = NULL;
            info->sound = HuSndBankSoundIndexGet((ALBankFile *) HuSndSeBank, seNo);
            info->pitch = 1.0f;
            info->priorityVoice = 0x50;
            break;
    }
    return result;
}

// Number of sounds in a bank file.
s16 HuSndBankSoundNumGet(ALBankFile *file) {
    s16 num = 0;
    s16 i;
    s16 j;
    s16 bankCount = file->bankCount;

    for (i = 0; i < bankCount; i++) {
        ALBank *bank = file->bankArray[i];
        s16 instCount = bank->instCount;

        for (j = 0; j < instCount; j++) {
            num += bank->instArray[j]->soundCount;
        }
    }
    return num;
}

// A sound of a bank file, by bank, instrument and sound.
s32 HuSndBankSoundGet(ALBankFile *file, u8 bankNo, u8 instNo, u8 soundNo) {
    ALBank *bank;
    ALInstrument *inst;

    if (file->bankCount < bankNo) {
        return 0;
    }
    bank = file->bankArray[bankNo];
    if (bank->instCount < instNo) {
        return 0;
    }
    inst = bank->instArray[instNo];
    if (inst->soundCount < soundNo) {
        return 0;
    }
    return (s32) inst->soundArray[soundNo];
}

// A sound of a bank file, by its number over all instruments.
ALSound *HuSndBankSoundIndexGet(ALBankFile *file, s16 index) {
    s16 count = 0;
    s16 i;
    s16 j;
    s16 k;
    s16 bankCount;
    s16 instCount;
    s16 soundCount;
    ALBank *bank;
    ALInstrument *inst;
    ALSound *sound;

    bankCount = file->bankCount;
    for (i = 0; i < bankCount; i++) {
        bank = file->bankArray[i];
        instCount = bank->instCount;
        for (j = 0; j < instCount; j++) {
            inst = bank->instArray[j];
            soundCount = inst->soundCount;
            for (k = 0; k < soundCount; k++) {
                sound = inst->soundArray[k];
                if (count == index) {
                    return sound;
                }
                count++;
            }
        }
    }
    return NULL;
}

// Picks the voice for a sound effect: a fixed one, a free one, or the oldest one that is not more important.
s16 HuSndSeVoiceFind(HuSndSeInfo *info, s32 checkOnly) {
    s16 keys[16];
    s16 order[16];
    HuSndSeVoice *voice;
    s32 no;
    s32 i;
    u8 priority;

    voice = NULL;
    no = info->priorityVoice & 0xF;
    priority = info->priorityVoice >> 4;
    if (HuSndSettings.seFixedVoiceNum == 0) {
        no = 0;
    }
    if (no != 0 || HuSndSettings.seAutoVoiceNum < 2) {
        if (HuSndSettings.seFixedVoiceNum < no) {
            return -1;
        }
        if (HuSndSettings.seAutoVoiceNum != 0) {
            no = no + HuSndSettings.seAutoVoiceNum - 1;
        }
        voice = &HuSndSeVoiceTbl[no];
        if (voice->state == 1 && voice->priority > priority) {
            return -1;
        }
        return no;
    }
    for (no = 0; no < HuSndSettings.seAutoVoiceNum; no++) {
        voice = &HuSndSeVoiceTbl[no];
        if (voice->state != 1) {
            break;
        }
        keys[no] = voice->age;
        order[no] = no;
    }
    if (no == HuSndSettings.seAutoVoiceNum) {
        HuSndSort(keys, (u16 *) order, 0, HuSndSettings.seAutoVoiceNum - 1);
        for (i = 0; i < HuSndSettings.seAutoVoiceNum; i++) {
            no = order[i];
            voice = &HuSndSeVoiceTbl[no];
            if (voice->priority <= priority) {
                break;
            }
        }
        if (i == HuSndSettings.seAutoVoiceNum) {
            return -1;
        }
        priority = 0xFF;
    }
    if (checkOnly == 0) {
        voice->age = HuSndSeAgeNext++;
        if (HuSndSeAgeNext == 0) {
            if (priority == 0xFF) {
                voice->age = HuSndSettings.seAutoVoiceNum;
                for (i = HuSndSettings.seAutoVoiceNum - 1; i >= 0; i--) {
                    if (order[i] != no) {
                        HuSndSeVoiceTbl[order[i]].age = i;
                    }
                }
            } else {
                priority = 0;
                for (i = 0; i < HuSndSettings.seAutoVoiceNum; i++) {
                    voice = &HuSndSeVoiceTbl[i];
                    if (voice->state == 1) {
                        keys[priority] = voice->age;
                        order[priority] = i;
                        priority++;
                    }
                }
                HuSndSort(keys, (u16 *) order, 0, priority - 1);
                HuSndSeVoiceTbl[no].age = priority;
                for (i = priority - 1; i >= 0; i--) {
                    HuSndSeVoiceTbl[order[i]].age = i;
                }
            }
        }
    }
    return no;
}

// Sorts keys (quicksort) and moves values in the same way.
void HuSndSort(s16 *keys, u16 *values, s16 left, s16 right) {
    s32 i;
    s32 j;
    s16 key;
    u16 value;
    s32 fromRight = 1;

    if (left < right) {
        i = left;
        j = right;
        while (i < j) {
            if (keys[i] > keys[j]) {
                key = keys[i];
                keys[i] = keys[j];
                keys[j] = key;
                value = values[i];
                values[i] = values[j];
                values[j] = value;
                if (fromRight != 0) {
                    fromRight = 0;
                } else {
                    fromRight = 1;
                }
            }
            if (fromRight != 0) {
                j--;
            } else {
                i++;
            }
        }
        HuSndSort(keys, values, left, i - 1);
        HuSndSort(keys, values, i + 1, right);
    }
}

// Gives changed pitch, volume, effect and position of a voice to the sound library.
void HuSndSeVoiceUpdate(s16 voiceNo) {
    HuSndSeVoice *voice = &HuSndSeVoiceTbl[voiceNo];
    f32 pitch;
    s16 volume;
    s16 pan;

    if (voice->soundId < 0) {
        voice->flags &= ~0xF;
        return;
    }
    if (voice->flags & 1) {
        pitch = alCents2Ratio(voice->scriptPitch + voice->pitch) * voice->posPitch;
        alSndpSetSound(HuSndSePlayer, voice->soundId);
        alSndpSetPitch(HuSndSePlayer, pitch * voice->basePitch);
        voice->flags &= ~1;
    }
    if (voice->flags & 2) {
        volume = voice->baseVol * voice->vol * voice->posVol / 16129;
        if ((HuSndSeF & 1) && !(voice->flags & 0x100)) {
            volume = volume * HuSndSePauseVol / 127;
        }
        alSndpSetSound(HuSndSePlayer, voice->soundId);
        if (voice->flags & 0x100) {
            alSndpSetVol(HuSndSePlayer, volume);
        } else {
            alSndpSetVol(HuSndSePlayer, volume * HuSndSeMasterVolCur / 32767);
        }
        voice->flags &= ~2;
    }
    if (voice->flags & 8) {
        alSndpSetSound(HuSndSePlayer, voice->soundId);
        alSndpSetFXMix(HuSndSePlayer, voice->fxMix);
        voice->flags &= ~8;
    }
    if (voice->flags & 4) {
        if (HuSndMonoF & 1) {
            alSndpSetSound(HuSndSePlayer, voice->soundId);
            alSndpSetPan(HuSndSePlayer, 64);
        } else {
            pan = voice->pan + (u16) (voice->basePan - 64);
            if (pan < 0) {
                pan = 0;
            }
            if (pan >= 128) {
                pan = 127;
            }
            alSndpSetSound(HuSndSePlayer, voice->soundId);
            alSndpSetPan(HuSndSePlayer, pan);
        }
        voice->flags &= ~4;
    }
}

void HuSndSeEchoMain(void);

// Called for each frame of sound: starts prepared voices, runs scripts, echoes and fades.
void HuSndSeMain(void) {
    HuSndSeVoice *voice;
    s16 soundBak;
    s16 i;

    soundBak = alSndpGetSound(HuSndSePlayer);
    HuSndSePlayNum = 0;
    for (i = 0; i < HuSndSeVoiceNum; i++) {
        voice = &HuSndSeVoiceTbl[i];
        if (voice->soundId >= 0) {
            alSndpSetSound(HuSndSePlayer, voice->soundId);
            voice->state = voice->soundState = alSndpGetState(HuSndSePlayer);
            switch (voice->state) {
                case 0:
                    alSndpDeallocate(HuSndSePlayer, voice->soundId);
                    voice->soundId = -1;
                    voice->flags &= ~0x2000;
                    break;
                case 2:
                    if (voice->flags & 0x1000) {
                        voice->state = 1;
                    }
                    voice->flags &= ~0x2000;
                    HuSndSePlayNum++;
                    break;
                case 1:
                    if (voice->flags & 0x2000) {
                        alSndpStop(HuSndSePlayer);
                    } else if (!(HuSndSeF & 1)) {
                        HuSndSeScriptMain(i);
                    }
                    HuSndSePlayNum++;
                    break;
            }
            if (voice->flags & 0xF) {
                HuSndSeVoiceUpdate(i);
            }
        }
        if ((HuSndSeF & 1) && !(voice->flags & 0x100)) {
            if (HuSndSePauseVol >= 0) {
                voice->flags |= 2;
                HuSndSeVoiceUpdate(i);
            }
        } else if ((voice->flags & 0x1000) && voice->soundId < 0) {
            HuSndSeVoiceStart(i);
            HuSndSePlayNum++;
        }
    }
    if (HuSndSeF & 1) {
        if (HuSndSePauseVol > 0) {
            HuSndSePauseVol >>= 1;
            if (HuSndSePauseVol < 10) {
                HuSndSePauseVol = 0;
            }
        } else if (HuSndSePauseVol == 0) {
            HuSndSePauseVol = -1;
        }
    } else {
        HuSndSeEchoMain();
        if (HuSndSeFadeSpeed > 0.0f) {
            HuSndSeFadePos += HuSndSeFadeSpeed;
            if (HuSndSeFadePos >= HuSndSeMasterVol) {
                HuSndSeStopAll();
                HuSndSeFadeSpeed = 0.0f;
                HuSndSeMasterVolCur = HuSndSeMasterVol;
            } else {
                i = HuSndSeMasterVol - HuSndSeFadePos;
                if (HuSndSeMasterVolCur != i) {
                    HuSndSeMasterVolCur = i;
                    HuSndSeVolUpdateAll();
                }
            }
        }
        if (HuSndSeFadeSpeed < 0.0f) {
            HuSndSeFadePos -= HuSndSeFadeSpeed;
            if (HuSndSeFadePos >= HuSndSeMasterVol) {
                HuSndSeFadeSpeed = 0.0f;
                i = HuSndSeMasterVol;
            } else {
                i = HuSndSeFadePos;
            }
            if (HuSndSeMasterVolCur != i) {
                HuSndSeMasterVolCur = i;
                HuSndSeVolUpdateAll();
            }
        }
    }
    if (soundBak >= 0) {
        alSndpSetSound(HuSndSePlayer, soundBak);
    }
}

// Settings for sound effects with a position. Returns 0 if all is well.
s32 HuSndSePosInit(void) {
    HuSndSePosTbl = (HuSndSePos *) HuSndAlloc(HuSndSeVoiceNum * sizeof(HuSndSePos));
    if (HuSndSePosTbl == NULL) {
        return 1;
    }
    HuSndSeDistNear = 50.0f;
    HuSndSeDistRange = 500.0f;
    HuSndSePanDistNear = 0.0f;
    HuSndSePanDistRange = 0.0f;
    HuSndSePosAngle = 0;
    HuSndSeDopplerDelay = 10;
    HuSndSeSoundSpeed = 1224.0f;
    HuSndSeDopplerScale = 1.0f;
    return 0;
}

void HuSndSeEchoKillAll(void);

// Memory for the echoes. They stay off until HuSndSeEchoSet. Returns 0 if all is well.
s32 HuSndSeEchoInit(void) {
    HuSndSeEchoTbl = (HuSndSeEchoWork *) HuSndAlloc(HuSndSeVoiceNum * sizeof(HuSndSeEchoWork));
    if (HuSndSeEchoTbl == NULL) {
        return 1;
    }
    HuSndSeEchoNum = HuSndSeVoiceNum;
    HuSndSeEchoKillAll();
    HuSndSeEchoCount = 0;
    HuSndSeEchoDelay = 0;
    HuSndSeEchoDecay = HuSndSeEchoFirstVol = 0.0f;
    HuSndSeEchoNum = 0;
    return 0;
}

// Ends the echoes of a voice.
void HuSndSeEchoVoiceKill(s16 voiceNo) {
    s32 i;

    if (HuSndSeEchoNum != 0) {
        for (i = 0; i < HuSndSeEchoNum; i++) {
            HuSndSeEchoWork *echo = &HuSndSeEchoTbl[i];

            if (echo->seNo == HuSndSeVoiceTbl[voiceNo].seNo && echo->voiceNo == voiceNo) {
                echo->seNo = -1;
                break;
            }
        }
    }
}

// Ends all echoes.
void HuSndSeEchoKillAll(void) {
    s32 i;

    if (HuSndSeEchoNum != 0) {
        for (i = 0; i < HuSndSeEchoNum; i++) {
            HuSndSeEchoTbl[i].seNo = -1;
        }
        HuSndSeEchoNext = 0;
    }
}

// Prepares the echoes of a voice.
void HuSndSeEchoCreate(s16 voiceNo, s8 echoVol) {
    HuSndSeVoice *voice;
    HuSndSeEchoWork *echo;
    s32 slot = 0;
    s32 i;

    if (HuSndSeEchoNum == 0 || (HuSndSeVoiceTbl[voiceNo].flags & 0x20) || HuSndSeEchoDelay <= 0 || HuSndSeEchoCount < 2 || HuSndSeEchoDecay == 0.0f || HuSndSeEchoFirstVol == 0.0f) {
        return;
    }
    if (voiceNo != 0 || HuSndSettings.seAutoVoiceNum < 2) {
        for (i = 0; i < HuSndSeEchoNum; i++) {
            echo = &HuSndSeEchoTbl[i];
            if (echo->seNo >= 0 && echo->voiceNo == voiceNo) {
                slot = i;
                break;
            }
        }
        if (echoVol == 0) {
            if (i < HuSndSeEchoNum) {
                HuSndSeEchoTbl[slot].seNo = -1;
            }
            return;
        }
        if (i == HuSndSeEchoNum) {
            slot = HuSndSeEchoNext++;
        }
    } else {
        if (echoVol == 0) {
            return;
        }
        slot = HuSndSeEchoNext++;
    }
    if (HuSndSeEchoNext >= HuSndSeEchoNum) {
        HuSndSeEchoNext = 0;
    }
    voice = &HuSndSeVoiceTbl[voiceNo];
    echo = &HuSndSeEchoTbl[slot];
    echo->seNo = voice->seNo;
    echo->voiceNo = voiceNo;
    echo->vol = voice->vol;
    echo->posVol = voice->posVol;
    echo->pan = voice->pan;
    echo->echoVol = echoVol;
    echo->wait = HuSndSeEchoDelay;
    echo->count = HuSndSeEchoCount;
}

void HuSndSeVolSet(s16 voiceNo, s8 vol);

// Plays echoes that are due, as new sound effects.
void HuSndSeEchoMain(void) {
    HuSndSeEchoWork *echo;
    s32 i;
    s32 isMusic;
    s16 source;
    s16 channel;

    if (HuSndSeEchoNum != 0) {
        for (i = 0; i < HuSndSeEchoNum; i++) {
            echo = &HuSndSeEchoTbl[i];
            if (echo->seNo >= 0) {
                echo->wait--;
                if (echo->wait == 0) {
                    echo->count--;
                    if (echo->count != 0) {
                        source = echo->voiceNo;
                        isMusic = 0;
                        if (HuSndSettings.seAutoVoiceNum >= 2 && source < HuSndSettings.seAutoVoiceNum) {
                            isMusic = 1;
                        }
                        if (isMusic != 0 || !(HuSndSeVoiceTbl[source].flags & 0x1000)) {
                            if (echo->count == HuSndSeEchoCount - 1) {
                                echo->vol = echo->vol * HuSndSeEchoFirstVol * echo->echoVol / 127.0f;
                            } else {
                                echo->vol = echo->vol * HuSndSeEchoDecay;
                            }
                            if (echo->vol >= 6) {
                                if (isMusic != 0) {
                                    HuSndSeVoiceTbl[source].priority++;
                                    channel = HuSndSePlay(echo->seNo);
                                    HuSndSeVoiceTbl[source].priority--;
                                } else {
                                    channel = HuSndSePlay(echo->seNo);
                                }
                                if (channel < 0) {
                                    echo->seNo = -1;
                                } else {
                                    HuSndSeVolSet(channel, echo->vol);
                                    HuSndSePanSet(channel, echo->pan);
                                    HuSndSeVoiceTbl[channel].posVol = echo->posVol;
                                    echo->wait = HuSndSeEchoDelay;
                                    HuSndSeVoiceTbl[channel].flags |= 0x20;
                                }
                            } else {
                                echo->seNo = -1;
                            }
                        } else {
                            echo->seNo = -1;
                        }
                    } else {
                        echo->seNo = -1;
                    }
                }
            }
        }
    }
}

// Starts the script of a sound effect.
void HuSndSeScriptStart(s16 scriptNo, s16 voiceNo, s8 voiceType) {
    HuSndSeScript *work;

    if (HuSndSeScriptHead != NULL) {
        work = &HuSndSeScriptTbl[voiceNo];
        if (voiceType != 3) {
            work->parent = -1;
        }
        work->flags = 0;
        work->scriptNo = scriptNo;
        if (scriptNo >= 0) {
            work->cmd = (u8 *) HuSndSeScriptHead + HuSndSeScriptHead->scriptTbl[scriptNo];
            work->wait = 0;
            work->childNum = 0;
            work->repeat = 0;
            work->waveScale = 1.0f;
            work->slide = 0;
            work->tableScale = 1.0f;
            work->pitch = 0;
            work->vol = 0x7F;
            work->pan = 0x40;
            work->skipCnt = 0;
        }
    }
}

// HuSndSeVoice, as HuSndSeScriptVol reads it.
typedef struct HuSndSeVoiceVol {
    /* 0x00 */ char pad_00[0x8];
    /* 0x08 */ s32 flags;
    /* 0x0C */ char pad_0C[0x14];
    /* 0x20 */ s16 baseVol;
} HuSndSeVoiceVol;

void HuSndSeScriptPitch(HuSndSeVoiceWave *voice, HuSndSeScriptWave *work);
void HuSndSeScriptPan(HuSndSeVoice *voice, HuSndSeScript *work);
void HuSndSeScriptVol(HuSndSeVoiceVol *voice, u8 *work);

// Runs the script of a voice up to the next wait.
void HuSndSeScriptMain(s16 voiceNo) {
    HuSndSeScript *work;
    HuSndSeVoice *voice;
    u8 *cmd;
    s16 seNo;
    s16 childNo;
    s16 other;
    u8 *repeat;
    s16 value;
    u16 *table;

    if (HuSndSeScriptHead == NULL) {
        return;
    }
    work = &HuSndSeScriptTbl[voiceNo];
    if (work->scriptNo < 0) {
        return;
    }
    if (HuSndSeScriptSkip != 0) {
        if (work->skipCnt != 0) {
            work->skipCnt--;
            return;
        }
        work->skipCnt = HuSndSeScriptSkip;
    }
    voice = &HuSndSeVoiceTbl[voiceNo];
    cmd = work->cmd;
    if (work->wait == 0) {
        do {
            u8 op = *cmd++;

            work->wait = (cmd[0] << 8) + cmd[1];
            cmd += 2;
            switch (op) {
                case 0x83: // play another sound effect with this one
                    seNo = (cmd[0] << 8) + cmd[1];
                    cmd += 2;
                    if (seNo != voice->seNo && work->parent < 0 && work->childNum < 3) {
                        other = HuSndSeVoiceNoGet(seNo);
                        if ((other < 0) | (other == voiceNo)) {
                            break;
                        } else {
                            other = HuSndSePlayPlayer(seNo, HuSndSeVoiceTbl[voiceNo].playerNo);
                            work->child[work->childNum++] = other;
                            HuSndSeVoiceTbl[other].type = 3;
                            HuSndSeScriptTbl[other].parent = voiceNo;
                            HuSndSeVoiceTbl[other].vol = voice->vol;
                            HuSndSeVoiceTbl[other].posVol = voice->posVol;
                            HuSndSeVoiceTbl[other].pan = voice->pan;
                            HuSndSeVoiceTbl[other].pitch = voice->pitch;
                            HuSndSeVoiceTbl[other].fxMix = voice->fxMix;
                        }
                    }
                    break;
                case 0x84: // repeat: number, way back
                    repeat = &work->repeat;
                    if (work->repeat == 1) {
                        work->repeat = 0;
                        cmd += 3;
                    } else {
                        if (*repeat != 0) {
                            *repeat = *repeat - 1;
                        } else {
                            if (cmd[0] == 0) {
                                cmd += 3;
                                break;
                            }
                            *repeat = cmd[0];
                        }
                        cmd += (s16) ((cmd[1] << 8) + cmd[2]) - 3;
                    }
                    break;
                case 0x85: // jump
                    cmd += (s16) ((cmd[0] << 8) + cmd[1]) - 3;
                    break;
                case 0x88: // vibrato: type, speed, strength
                    work->waveType = *cmd++;
                    work->waveRate = *cmd++;
                    work->waveDepthNo = *cmd++;
                    break;
                case 0x89: // vibrato: factor in percent
                    value = cmd[0] << 8;
                    value += cmd[1];
                    work->waveScale = value / 100.0f;
                    cmd += 2;
                    break;
                case 0x90: // volume
                    work->vol = *cmd++;
                    break;
                case 0x91: // change of the volume
                    work->vol += (s8) *cmd++;
                    break;
                case 0x98: // position
                    work->pan = *cmd++;
                    break;
                case 0x99: // change of the position
                    work->pan += (s8) *cmd++;
                    break;
                case 0x9A: // fade of the position: direction, time
                    if (*cmd++ & 1) {
                        work->flags |= 8;
                    } else {
                        work->flags |= 0x10;
                    }
                    work->panFadeLength = (cmd[0] << 8) + cmd[1];
                    work->panFadePos = work->panFadeLength * work->pan / 127;
                    cmd += 2;
                    break;
                case 0xA0: // pitch
                    work->pitch = (cmd[0] << 8) + cmd[1];
                    cmd += 2;
                    break;
                case 0xA1: // change of the pitch
                    work->pitch += (cmd[0] << 8) + cmd[1];
                    cmd += 2;
                    break;
                case 0xA2: // vibrato on or off
                    if (*cmd++ != 0) {
                        work->wavePhase = 0;
                        work->waveValue = -200.0f;
                        work->wavePeriod = 0x105 - work->waveRate;
                        work->waveDepth = HuSndOscDepthCents(work->waveDepthNo);
                        work->waveTime = 0;
                        work->flags |= 2;
                    } else {
                        work->flags &= ~2;
                    }
                    break;
                case 0xA3: // slide to another pitch: type, change, time
                    work->slide = *cmd++;
                    work->slidePitch = (cmd[0] << 8) + cmd[1];
                    work->slideLength = (cmd[2] << 8) + cmd[3];
                    work->slideTime = 0;
                    cmd += 4;
                    break;
                case 0xA4: // start of a pitch table: number, delay, pitch
                    table = HuSndSeScriptHead->pitchTbl;
                    work->table = table[cmd[0]] + (s32) table;
                    work->tableStart = work->table;
                    work->tableDelay = (cmd[1] << 8) + cmd[2];
                    work->tableBase = (cmd[3] << 8) + cmd[4];
                    work->tableValue = work->tableCount = 0;
                    work->flags |= 0x20;
                    cmd += 5;
                    break;
                case 0xA5: // pitch table: factor in percent
                    value = cmd[0] << 8;
                    value += cmd[1];
                    work->tableScale = value / 100.0f;
                    cmd += 2;
                    break;
                case 0xA6: // end of the pitch table
                    work->flags &= ~0x20;
                    break;
                case 0xA8: // strength of the effect
                    voice->fxMix = *cmd++;
                    voice->flags |= 8;
                    break;
                case 0x80: // end of the script, and stop the sound
                    work->flags |= 0x100;
                    /* fallthrough */
                case 0x81: // end of the script, the sound goes on
                    work->flags |= 0x200;
                    work->scriptNo = -1;
                    work->wait = 1;
                    break;
                default:
                    work->flags |= 0x300;
                    work->scriptNo = -1;
                    work->wait = 1;
                    break;
                case 0x82: // only wait
                    break;
            }
        } while (work->wait == 0);
    }
    work->wait--;
    work->cmd = cmd;
    HuSndSeScriptPitch((HuSndSeVoiceWave *) voice, (HuSndSeScriptWave *) work);
    HuSndSeScriptPan(voice, work);
    HuSndSeScriptVol((HuSndSeVoiceVol *) voice, (u8 *) work);
    if (work->flags & 0x100) {
        while (work->childNum > 0) {
            work->childNum--;
            childNo = work->child[work->childNum];
            if (HuSndSeScriptTbl[childNo].parent == voiceNo) {
                voice = &HuSndSeVoiceTbl[childNo];
                if (voice->state == 1) {
                    if (voice->flags & 0x1000) {
                        voice->flags &= ~0x1000;
                        voice->state = voice->soundState;
                    } else if (voice->soundId >= 0) {
                        alSndpSetSound(HuSndSePlayer, voice->soundId);
                        alSndpStop(HuSndSePlayer);
                        voice->flags |= 0x2000;
                    }
                    voice->type = 0;
                    HuSndSeScriptKill(childNo);
                }
            }
        }
        voice = &HuSndSeVoiceTbl[voiceNo];
        if (voice->soundId >= 0) {
            alSndpSetSound(HuSndSePlayer, voice->soundId);
            alSndpStop(HuSndSePlayer);
            voice->flags |= 0x2000;
        }
        voice->type = 0;
    }
}

// Voice that a sound effect would get now, -1 if none.
s16 HuSndSeVoiceNoGet(s16 seNo) {
    HuSndSeInfo info;
    s16 voiceNo;
    s32 type;
    s32 high;

    if (seNo >= HuSndSeHead->num || seNo < 0) {
        return -1;
    }
    HuSndSeInfoGet(seNo, &info);
    voiceNo = HuSndSeVoiceFind(&info, 1);
    if (voiceNo < 0) {
        return -1;
    }
    type = info.playerVoice;
    if (type & 0xF) {
        high = type & 0xF0;
        if (high != 0) {
            if (HuSndSeVoiceTbl[voiceNo].playerNo != -1) {
                voiceNo += (high >> 4) * HuSndSeVoiceTbl[voiceNo].playerNo;
            }
        }
    }
    return voiceNo;
}

// Ends the script of a voice.
void HuSndSeScriptKill(s16 voiceNo) {
    HuSndSeScript *work = &HuSndSeScriptTbl[voiceNo];

    work->scriptNo = -1;
    work->flags = 0;
}

// Pitch of a script: vibrato, slide and pitch table.
void HuSndSeScriptPitch(HuSndSeVoiceWave *voice, HuSndSeScriptWave *work) {
    f32 pitch = 0.0f;
    f32 half;
    f32 wave;

    if (work->flags & 2) {
        switch (work->waveType) {
            case 1: // sine
                work->waveTime += 2;
                if (work->waveTime >= work->wavePeriod) {
                    work->waveTime = 0;
                } else {
                    wave = (f32) work->waveTime / work->wavePeriod;
                    pitch = sinf(wave * 6.2831853) * work->waveDepth * work->waveScale;
                }
                break;
            case 2: // triangle
                if (work->waveTime >= work->wavePeriod / 4) {
                    work->wavePhase++;
                    if (work->wavePhase >= 4) {
                        work->wavePhase = 0;
                    }
                    work->waveTime = 0;
                }
                wave = (f32) work->waveTime / (work->wavePeriod / 4);
                switch (work->wavePhase) {
                    case 1:
                        wave = 1.0f - wave;
                        break;
                    case 2:
                        wave = -wave;
                        break;
                    case 3: // saw
                        wave = -(1.0f - wave);
                        break;
                }
                pitch = work->waveDepth * wave * work->waveScale;
                work->waveTime += 2;
                break;
            case 3:
                if (work->waveTime >= work->wavePeriod) {
                    work->waveTime = 0;
                }
                half = work->wavePeriod / 2.0f;
                wave = work->waveTime - half;
                pitch = work->waveDepth * (wave / half) * work->waveScale;
                work->waveTime += 2;
                break;
            case 4: // square
                if (work->waveTime >= work->wavePeriod) {
                    work->waveTime = 0;
                    work->wavePhase = ~work->wavePhase;
                }
                if (work->wavePhase == 0) {
                    pitch = work->waveDepth * work->waveScale;
                } else {
                    pitch = work->waveDepth * -work->waveScale;
                }
                work->waveTime += 2;
                break;
            case 5: // random
                if (work->waveTime >= work->wavePeriod / 2 || work->waveValue == -200.0f) {
                    work->waveTime = 0;
                    work->waveValue = (100 - guRandom() % 200) / 100.0f;
                }
                pitch = work->waveDepth * work->waveValue * work->waveScale;
                work->waveTime += 2;
                break;
        }
    }
    if (work->slide == 1) {
        work->slideTime++;
        if (work->slideTime >= work->slideLength) {
            work->slide = 0;
            work->pitch += work->slidePitch;
            pitch = 0.1f;
        } else {
            wave = (f32) work->slideTime / work->slideLength;
            pitch += wave * work->slidePitch;
        }
    }
    if (work->flags & 0x20) {
        if (work->tableDelay != 0) {
            work->tableDelay--;
        } else {
            if (work->tableCount == 0) {
                work->tableCount = (s8) work->table[0];
                if (work->tableCount == 0) {
                    work->table = work->tableStart;
                    work->tableCount = (s8) work->table[0];
                }
                work->tableStep = (work->table[1] << 8) + work->table[2];
                work->tableStep *= work->tableScale;
                work->table += 3;
            }
            if (work->tableCount == -128) {
                pitch += work->tableBase + work->tableValue;
            } else if (work->tableCount > 0) {
                work->tableCount--;
                pitch += work->tableBase + work->tableStep;
                work->tableValue = work->tableStep;
            } else {
                work->tableCount++;
                work->tableValue += work->tableStep;
                pitch += work->tableBase + work->tableValue;
            }
        }
    }
    pitch += work->pitch;
    if (pitch > 1200.0f) {
        pitch = 1200.0f;
    }
    if (voice->pitch != (s16) pitch) {
        voice->pitch = pitch;
        voice->changed |= 1;
    }
}

// Position of a script, with its fade to the middle or away.
void HuSndSeScriptPan(HuSndSeVoice *voice, HuSndSeScript *work) {
    s16 volume;

    HuSndClamp(&work->pan, 0x7F);
    if (work->flags & 0x18) {
        if (work->flags & 8) {
            work->panFadePos++;
            if (work->panFadePos >= work->panFadeLength) {
                work->panFadePos = work->panFadeLength;
                work->flags &= ~8;
            }
        } else {
            work->panFadePos--;
            if (work->panFadePos <= 0) {
                work->panFadePos = 0;
                work->flags &= ~0x10;
            }
        }
        volume = work->panFadePos * 127.0f / work->panFadeLength;
        HuSndClamp(&volume, 0x7F);
        work->pan = (u8) volume;
    }
    if (voice->basePan != work->pan) {
        voice->basePan = work->pan;
        voice->flags |= 4;
    }
}

// Volume of a script.
void HuSndSeScriptVol(HuSndSeVoiceVol *voice, u8 *work) {
    s32 vol;

    HuSndClamp((s16 *) (work + 0x10), 0x7F);
    vol = HuSndVolConv(work[0x11]);
    if (voice->baseVol != (s16) vol) {
        voice->baseVol = vol;
        voice->flags |= 2;
    }
}

// Volume of the voices that a script has started.
void HuSndSeChildVolSet(s16 voiceNo, s8 vol) {
    HuSndSeScript *work = &HuSndSeScriptTbl[voiceNo];
    s16 i = work->childNum;

    while (i > 0) {
        i--;
        if (HuSndSeScriptTbl[work->child[i]].parent == voiceNo) {
            HuSndSeVolSet(work->child[i], vol);
        }
    }
}

// Position of the voices that a script has started.
void HuSndSeChildPanSet(s16 voiceNo, u8 pan) {
    HuSndSeScript* work;
    s16 i;
    s16 childNo;

    work = &HuSndSeScriptTbl[voiceNo];
    i = work->childNum;

    while (i > 0) {
        i--;
        childNo = work->child[i];
        if (HuSndSeScriptTbl[childNo].parent == voiceNo) {
            HuSndSePanSet(childNo, pan);
        }
    }
}

// Pitch of the voices that a script has started.
void HuSndSeChildPitchSet(s16 voiceNo, s16 pitch) {
    HuSndSeScript *work = &HuSndSeScriptTbl[voiceNo];
    s16 i = work->childNum;

    while (i > 0) {
        i--;
        if (HuSndSeScriptTbl[work->child[i]].parent == voiceNo) {
            HuSndSePitchSet(work->child[i], pitch);
        }
    }
}

// Effect of the voices that a script has started.
void HuSndSeChildFxMixSet(s16 voiceNo, s8 fxMix) {
    HuSndSeScript *work = &HuSndSeScriptTbl[voiceNo];
    s16 i = work->childNum;

    while (i > 0) {
        i--;
        if (HuSndSeScriptTbl[work->child[i]].parent == voiceNo) {
            HuSndSeFxMixSet(work->child[i], fxMix);
        }
    }
}

// Ends the sound effect player.
void HuSndSeKill(void) {
    HuSndSeStopAll();
    alSndpDelete(HuSndSePlayer);
}

// Where the sound effects are in the ROM. The new formats need only the first address.
void HuSndSeRomSet(u8 (*seStart)[], s32 bankStart, s32 bankEnd, s32 waveStart) {
    HuSndSettings.seStart = seStart;
    HuSndSettings.seBankStart = bankStart;
    HuSndSettings.seBankEnd = bankEnd;
    HuSndSettings.seWaveStart = waveStart;
}

// Plays a sound effect. Returns its voice, or -1.
s16 HuSndSePlay(s16 seNo) {
    return HuSndSePlayEx(seNo, 0);
}

void HuSndSeVoiceKill(s16 voiceNo);

// Plays a sound effect. With lock it waits until the caller clears 0x10 in HuSndSeF.
s16 HuSndSePlayEx(s16 seNo, s32 lock) {
    HuSndSeInfo info;
    HuSndSeVoice *voice;
    HuSndSePos *pan;
    s16 voiceNo;
    s32 index;

    if (!(HuSndSeF & 0x8000)) {
        return -1;
    }
    if (seNo >= HuSndSeHead->num || seNo < 0) {
        return -1;
    }
    HuSndSeInfoGet(seNo, &info);
    switch (HuSndSeHead->magic) {
        case 0x5431: // "T1"
        case 0x5432: // "T2"
        case 0x5433: // "T3"
            voiceNo = HuSndSeVoiceFind(&info, 0);
            if (voiceNo < 0) {
                return -1;
            }
            break;
        default:
            voiceNo = info.priorityVoice & 0xF;
            break;
    }
    index = voiceNo;
    voice = &HuSndSeVoiceTbl[index];
    if (voice->state != 1) {
        voice->flags = 0;
    } else if (!(voice->flags & 0x1000)) {
        HuSndSeVoiceKill(index);
    } else {
        voice->flags = 0;
    }
    HuSndSeF |= 0x10;
    voice->seNo = seNo;
    voice->vol = HuSndSeVolDef;
    voice->baseVol = HuSndVolConv(info.vol);
    voice->posVol = 0x7F;
    voice->pan = HuSndSePanDef;
    voice->basePan = info.pan;
    voice->pitch = HuSndSePitchDef;
    voice->scriptPitch = 0;
    voice->posPitch = 1.0f;
    voice->basePitch = info.pitch;
    voice->state = 1;
    voice->priority = info.priorityVoice >> 4;
    voice->playerNo = -1;
    if (info.fxMix != 0) {
        voice->fxMix = info.fxMix;
    } else {
        voice->fxMix = HuSndSeFxMixDef;
    }
    pan = &HuSndSePosTbl[voiceNo];
    pan->listenerSpeed = pan->sourceSpeed = 0.0f;
    pan->minVol = info.minVol;
    pan->distLast = -1.0f;
    if (info.scriptNo < 0) {
        voice->type = 1;
    } else {
        voice->type = 2;
    }
    voice->flags = voice->flags | (info.flags | 0x1000);
    if (lock == 0) {
        HuSndSeF &= ~0x10;
    }
    return voiceNo;
}

// Plays a sound effect of a player. Some sound effects have voices of their own for each player.
s16 HuSndSePlayPlayer(s32 seNo, s32 playerNo) {
    HuSndSeInfo info;
    HuSndSeVoice *voice;
    HuSndSePos *pan;
    s16 voiceNo;
    s32 step;
    s32 index;

    if (!(HuSndSeF & 0x8000)) {
        return -1;
    }
    if (((s16) seNo >= HuSndSeHead->num) | ((s16) seNo < 0)) {
        return -1;
    }
    HuSndSeInfoGet(seNo, &info);
    switch (HuSndSeHead->magic) {
        case 0x5431: // "T1"
        case 0x5432: // "T2"
        case 0x5433: // "T3"
            voiceNo = HuSndSeVoiceFind(&info, 0);
            if (voiceNo < 0) {
                return -1;
            }
            break;
        default:
            voiceNo = info.priorityVoice & 0xF;
            break;
    }
    if (info.playerVoice & 0xF) {
        step = info.playerVoice & 0xF0;
        if ((step != 0) & ((s16) playerNo != -1)) {
            voiceNo += (step >> 4) * playerNo;
        }
    }
    index = voiceNo;
    voice = &HuSndSeVoiceTbl[index];
    if (voice->state != 1) {
        voice->flags = 0;
    } else if (!(voice->flags & 0x1000)) {
        HuSndSeVoiceKill(index);
    } else {
        voice->flags = 0;
    }
    HuSndSeF |= 0x10;
    voice->seNo = seNo;
    voice->vol = HuSndSeVolDef;
    voice->baseVol = HuSndVolConv(info.vol);
    voice->posVol = 0x7F;
    voice->pan = HuSndSePanDef;
    voice->basePan = info.pan;
    voice->pitch = HuSndSePitchDef;
    voice->scriptPitch = 0;
    voice->posPitch = 1.0f;
    voice->basePitch = info.pitch;
    voice->state = 1;
    voice->priority = info.priorityVoice >> 4;
    voice->playerNo = playerNo;
    if (info.fxMix != 0) {
        voice->fxMix = info.fxMix;
    } else {
        voice->fxMix = HuSndSeFxMixDef;
    }
    pan = &HuSndSePosTbl[voiceNo];
    pan->listenerSpeed = pan->sourceSpeed = 0.0f;
    pan->minVol = info.minVol;
    pan->distLast = -1.0f;
    if (info.scriptNo < 0) {
        voice->type = 1;
    } else {
        voice->type = 2;
    }
    voice->flags = voice->flags | (info.flags | 0x1000);
    HuSndSeF &= ~0x10;
    return voiceNo;
}

// Stops a voice, because another sound effect needs it.
void HuSndSeVoiceKill(s16 voiceNo) {
    HuSndSeVoice *voice = &HuSndSeVoiceTbl[voiceNo];
    HuSndSeVoice *child;
    HuSndSeScript *work;
    s16 childNo;

    if (voice->soundId < 0) {
        return;
    }
    alSndpSetSound(HuSndSePlayer, voice->soundId);
    alSndpStop(HuSndSePlayer);
    voice->flags = 0x2000;
    if (voice->type == 2) {
        work = &HuSndSeScriptTbl[voiceNo];
        while (work->childNum > 0) {
            work->childNum--;
            childNo = work->child[work->childNum];
            if (HuSndSeScriptTbl[childNo].parent == voiceNo) {
                child = &HuSndSeVoiceTbl[childNo];
                if (child->state == 1) {
                    if (child->flags & 0x1000) {
                        child->flags &= ~0x1000;
                        child->state = child->soundState;
                    } else if (child->soundId >= 0) {
                        alSndpSetSound(HuSndSePlayer, child->soundId);
                        alSndpStop(HuSndSePlayer);
                        child->flags |= 0x2000;
                    }
                    child->type = 0;
                    HuSndSeScriptKill(childNo);
                }
            }
        }
    }
    HuSndSeVoiceTbl[voiceNo].type = 0;
    if (HuSndSeScriptHead != NULL) {
        HuSndSeScriptKill(voiceNo);
    }
}

// Settings for the pitch of moving sound effects. Values below 0 change nothing. Unused in the game.
void HuSndSeDopplerSet(f32 soundSpeed, s32 scale, s16 delay) {
    if (soundSpeed >= 0.0f) {
        HuSndSeSoundSpeed = soundSpeed;
    }
    if (!(delay < 0)) {
        HuSndSeDopplerDelay = delay;
    }
    if (scale >= 0) {
        HuSndSeDopplerScale = scale;
    }
}

// Settings for sound effects with a position. Values below 0 change nothing. Unused in the game.
void HuSndSePosParamSet(s16 angle, f32 distNear, f32 distFar, f32 panDistNear, f32 panDistFar) {
    f32 range;

    if (angle >= 0) {
        HuSndSePosAngle = angle;
        if (angle >= 0x168) {
            HuSndSePosAngle = 0;
        }
    }
    if (distNear >= 0.0f) {
        HuSndSeDistNear = distNear;
    }
    if (distFar >= 0.0f) {
        HuSndSeDistRange = distFar - distNear;
    }
    if (panDistNear >= 0.0f) {
        HuSndSePanDistNear = panDistNear;
    }
    if (panDistFar >= 0.0f) {
        range = panDistFar - HuSndSePanDistNear;
        HuSndSePanDistRange = range;
        if (range < 0.0f) {
            HuSndSePanDistRange = 0.0f;
        }
    }
}

// Plays a sound effect with a position. Unused in the game.
s16 HuSndSePlayPos(s16 seNo, s16 angle, f32 dist) {
    s32 voiceNo = HuSndSePlayEx(seNo, 1);

    if (voiceNo < 0) {
        HuSndSeF &= ~0x10;
        return -1;
    }
    HuSndSePosSet(voiceNo, angle, dist);
    return voiceNo;
}

// First voice that plays a sound effect, or -1.
s32 HuSndSeVoiceSearch(s16 seNo) {
    s16 i;

    for (i = 0; i < HuSndSeVoiceNum; i++) {
        if (HuSndSeVoiceTbl[i].state != 0 && HuSndSeVoiceTbl[i].seNo == seNo) {
            return i;
        }
    }
    return -1;
}

// Number of voices in use. Unused in the game.
s32 HuSndSePlayNumGet(void) {
    return HuSndSePlayNum;
}

// 0: free, 1: playing, 2: stopping, 0x100: paused, 0x200: about to start.
s32 HuSndSeStateGet(s16 voiceNo) {
    HuSndSeVoice *voice;

    voice = &HuSndSeVoiceTbl[voiceNo];
    if ((HuSndSeF & 1) && (voice->state != 0)) {
        return 0x100;
    }
    if (voice->flags & 0x1000) {
        return 0x200;
    }
    return voice->state;
}

// Number of sound effects. Unused in the game.
s16 HuSndSeNumGet(void) {
    s32 num;

    if (HuSndSeF & 0x8000) {
        num = HuSndSeHead->num;
    } else {
        num = 0;
    }
    return num;
}

// Stops all sound effects.
void HuSndSeStopAll(void) {
    HuSndSeVoice *voice;
    s16 i;

    if (HuSndSeF & 0x8000) {
        HuSndSeF |= 0x10;
        for (i = 0; i < HuSndSeVoiceNum; i++) {
            voice = &HuSndSeVoiceTbl[i];
            if (voice->state == 1) {
                if (voice->flags & 0x1000) {
                    voice->flags &= ~0x1000;
                    voice->state = voice->soundState;
                } else if (voice->soundId >= 0) {
                    alSndpSetSound(HuSndSePlayer, voice->soundId);
                    alSndpStop(HuSndSePlayer);
                    voice->flags |= 0x2000;
                }
                if (HuSndSeScriptHead != NULL) {
                    HuSndSeScriptKill(i);
                }
                voice->type = 0;
            }
        }
        HuSndSeEchoKillAll();
        HuSndSeF &= ~0x10;
    }
}

// Stops a sound effect and what its script has started.
void HuSndSeStop(s16 voiceNo) {
    HuSndSeVoice *voice;
    HuSndSeVoice *child;
    HuSndSeScript *work;
    s16 childNo;

    if (HuSndSeF & 0x8000) {
        voice = &HuSndSeVoiceTbl[voiceNo];
        if (voice->state == 1) {
            HuSndSeF |= 0x10;
            if (voice->flags & 0x1000) {
                voice->flags &= ~0x1000;
                voice->state = voice->soundState;
            } else {
                if (voice->soundId >= 0) {
                    alSndpSetSound(HuSndSePlayer, voice->soundId);
                    alSndpStop(HuSndSePlayer);
                    voice->flags |= 0x2000;
                }
                if (voice->type == 2) {
                    work = &HuSndSeScriptTbl[voiceNo];
                    while (work->childNum > 0) {
                        work->childNum--;
                        childNo = work->child[work->childNum];
                        if (HuSndSeScriptTbl[childNo].parent == voiceNo) {
                            child = &HuSndSeVoiceTbl[childNo];
                            if (child->state == 1) {
                                if (child->flags & 0x1000) {
                                    child->flags &= ~0x1000;
                                    child->state = child->soundState;
                                } else if (child->soundId >= 0) {
                                    alSndpSetSound(HuSndSePlayer, child->soundId);
                                    alSndpStop(HuSndSePlayer);
                                    child->flags |= 0x2000;
                                }
                                child->type = 0;
                                HuSndSeScriptKill(childNo);
                            }
                        }
                    }
                }
            }
            HuSndSeVoiceTbl[voiceNo].type = 0;
            if (HuSndSeScriptHead != NULL) {
                HuSndSeScriptKill(voiceNo);
            }
            HuSndSeEchoVoiceKill(voiceNo);
            HuSndSeF &= ~0x10;
        }
    }
}

// Fades all sound effects out in time frames.
void HuSndSeFadeOut(s16 time) {
    s16 frames;

    frames = time;
    if (time < 0) {
        frames = 1;
    }
    HuSndSeFadePos = 0.0f;
    HuSndSeFadeSpeed = HuSndSeMasterVol / (f32) frames;
}

// Frames that a fade still takes, below 0 for a fade in. Unused in the game.
s16 HuSndSeFadeTimeGet(void) {
    f32 speed;
    s32 result;
    s16 frames;
    s16 signedTime;

    if (HuSndSeFadeSpeed == 0.0f) {
        result = 0;
    } else {
        if (HuSndSeFadeSpeed < 0.0f) {
            speed = -HuSndSeFadeSpeed;
        } else {
            speed = HuSndSeFadeSpeed;
        }
        frames = (HuSndSeMasterVol / speed) - (HuSndSeFadePos / speed);
        signedTime = frames;
        if (HuSndSeFadeSpeed < 0.0f) {
            signedTime = -frames;
        }
        result = signedTime;
    }
    return result;
}

// Pauses the sound effects: they get quiet, and those marked for it stop. Unused in the game.
void HuSndSePause(void) {
    s32 i;

    if (!(HuSndSeF & 1)) {
        HuSndSeF |= 0x11;
        for (i = 0; i < HuSndSeVoiceNum; i++) {
            HuSndSeVoice *voice = &HuSndSeVoiceTbl[i];

            if (voice->state == 1 && (voice->flags & 0x40)) {
                HuSndSeStop(i);
            }
        }
        HuSndSePauseVol = 0x40;
        HuSndSeF &= ~0x10;
    }
}

// Goes on after a pause, with a fade in of time frames. Unused in the game.
void HuSndSeResume(s16 time) {
    s32 i;

    if (HuSndSeF & 1) {
        HuSndSeF |= 0x10;
        for (i = 0; i < HuSndSeVoiceNum; i++) {
            if (HuSndSeVoiceTbl[i].state == 1) {
                HuSndSeVoiceTbl[i].flags |= 2;
            }
        }
        HuSndSeF &= ~1;
        if (time == 0 || HuSndSeFadeSpeed > 0.0f) {
            HuSndSeF &= ~0x10;
            return;
        }
        HuSndSeFadePos = 0.0f;
        HuSndSeMasterVolCur = 0;
        HuSndSeVolUpdateAll();
        HuSndSeFadeSpeed = -((f32) HuSndSeMasterVol / time);
        HuSndSeF &= ~0x10;
    }
}

// Position of a sound effect: volume, left/right and pitch from its direction and distance.
void HuSndSePosSet(s16 voiceNo, s16 angle, f32 dist) {
    HuSndSePos *pos = &HuSndSePosTbl[voiceNo];
    HuSndSeVoice *voice;
    f32 rest;
    f32 speed2;
    s16 volume;
    s8 minVolume;
    s16 sum;
    u8 pan;

    voice = &HuSndSeVoiceTbl[voiceNo];
    if (voice->state == 1) {
        HuSndSeF |= 0x10;
        if (dist < 0.0f) {
            dist = -dist;
        }
        rest = dist - HuSndSeDistNear;
        if (rest < 0.0f) {
            rest = 0.0f;
        }
        if (rest <= HuSndSeDistRange) {
            volume = (HuSndSeDistRange - rest) * 128.0f / HuSndSeDistRange;
            if (volume >= 128) {
                volume = 127;
            }
            minVolume = pos->minVol & 0x7F;
            if (volume < minVolume) {
                if (pos->minVol & 0x80) {
                    volume = minVolume;
                } else {
                    volume = 0;
                }
            }
        } else {
            volume = 0;
        }
        HuSndSePosVolSet(voiceNo, volume);
        sum = angle + HuSndSePosAngle;
        angle = (sum >= 360) ? sum - 360 : sum;
        if (angle > 180) {
            angle = 360 - angle;
        }
        pan = angle * 128 / 180;
        if (pan >= 128) {
            pan = 127;
        }
        if (HuSndSePanDistRange != 0.0f) {
            rest = dist - HuSndSePanDistNear;
            if (rest < 0.0f) {
                rest = 0.0f;
            }
            if (rest < HuSndSePanDistRange) {
                pan = 64.0f - (64 - pan) * (rest / HuSndSePanDistRange);
            }
        }
        HuSndSePanSet(voiceNo, pan);
        if (pos->listenerSpeed + pos->sourceSpeed != 0.0f) {
            rest = pos->listenerSpeed * HuSndSeDopplerScale;
            speed2 = pos->sourceSpeed * HuSndSeDopplerScale;
            if (pos->distLast >= 0.0f && pos->distLast < dist) {
                rest = -rest;
                speed2 = -speed2;
                if (pos->dopplerCnt < HuSndSeDopplerDelay) {
                    pos->dopplerCnt += dist - pos->distLast;
                    speed2 += 2.0f * -speed2 * ((f32) (HuSndSeDopplerDelay - pos->dopplerCnt) / HuSndSeDopplerDelay);
                }
            } else {
                pos->dopplerCnt = 0;
            }
            rest = HuSndSeSoundSpeed - rest;
            rest /= HuSndSeSoundSpeed - speed2;
            HuSndSePosPitchSet(voiceNo, rest);
        }
        pos->distLast = dist;
        HuSndSeF &= ~0x10;
    }
}

// Volume from the position of a sound effect.
void HuSndSePosVolSet(s16 voiceNo, s8 vol) {
    HuSndSeVoice *voice = &HuSndSeVoiceTbl[voiceNo];
    HuSndSeScript *work;
    s16 i;
    s16 childNo;

    if (!(voice->flags & 0x1000)) {
        voice->flags |= 2;
        if (voice->type == 2) {
            work = &HuSndSeScriptTbl[voiceNo];
            i = work->childNum;
            while (i > 0) {
                i--;
                childNo = work->child[i];
                if (HuSndSeScriptTbl[childNo].parent == voiceNo) {
                    HuSndSeVoiceTbl[childNo].posVol = vol;
                    HuSndSeVoiceTbl[childNo].flags |= 2;
                }
            }
        }
    }
    voice->posVol = vol;
}

// Pitch from the movement of a sound effect.
void HuSndSePosPitchSet(s16 voiceNo, f32 pitch) {
    HuSndSeVoice *voice;
    HuSndSeScript *work;
    s16 i;
    s16 childNo;

    if (pitch < 0.0f) {
        return;
    }
    voice = &HuSndSeVoiceTbl[voiceNo];
    if (!(voice->flags & 0x1000)) {
        voice->flags |= 1;
        if (voice->type == 2) {
            work = &HuSndSeScriptTbl[voiceNo];
            i = work->childNum;
            while (i > 0) {
                i--;
                childNo = work->child[i];
                if (HuSndSeScriptTbl[childNo].parent == voiceNo) {
                    HuSndSeVoiceTbl[childNo].posPitch = pitch;
                    HuSndSeVoiceTbl[childNo].flags |= 1;
                }
            }
        }
    }
    voice->posPitch = pitch;
}

// Speeds of the listener and of a sound effect. Unused in the game.
void HuSndSeSpeedSet(s16 voiceNo, s32 listenerSpeed, f32 sourceSpeed) {

    (&((HuSndSePosSpeed *) HuSndSePosTbl)[voiceNo])->listenerSpeed = listenerSpeed;
    (&((HuSndSePosSpeed *) HuSndSePosTbl)[voiceNo])->sourceSpeed = sourceSpeed;
    if (sourceSpeed < 0.0f) {
        (&((HuSndSePosSpeed *) HuSndSePosTbl)[voiceNo])->sourceSpeed = -sourceSpeed;
    }
}

// Volume of a sound effect.
void HuSndSeVolSet(s16 voiceNo, s8 vol) {
    HuSndSeVoice *voice = &HuSndSeVoiceTbl[voiceNo];

    if (voice->state == 1) {
        HuSndSeF |= 0x10;
        if (!(voice->flags & 0x1000)) {
            voice->flags |= 2;
            if (voice->type == 2) {
                HuSndSeChildVolSet(voiceNo, vol);
            }
        }
        voice->vol = vol;
        HuSndSeF &= ~0x10;
    }
}

// Position of a sound effect: 0 left, 64 middle, 127 right.
void HuSndSePanSet(s16 voiceNo, u8 pan) {
    HuSndSeVoice* voice = &HuSndSeVoiceTbl[voiceNo];
    u8 value = pan;

    if (voice->state != 1) {
        return;
    }

    HuSndSeF |= 0x10;

    if (value > 127) {
        value = 127;
    }

    if (!(voice->flags & 0x1000)) {
        voice->flags |= 4;
        if (voice->type == 2) {
            HuSndSeChildPanSet(voiceNo, value);
        }
    }

    voice->pan = value;
    HuSndSeF &= ~0x10;
}

// Pitch of a sound effect in cents, 0 is unchanged.
void HuSndSePitchSet(s16 voiceNo, s16 pitch) {
    HuSndSeVoice *voice = &HuSndSeVoiceTbl[voiceNo];

    if (voice->state == 1) {
        HuSndSeF |= 0x10;
        if (pitch > 1200) {
            pitch = 1200;
        }
        if (!(voice->flags & 0x1000)) {
            voice->flags |= 1;
            if (voice->type == 2) {
                HuSndSeChildPitchSet(voiceNo, pitch);
            }
        }
        voice->pitch = pitch;
        HuSndSeF &= ~0x10;
    }
}

// Strength of the effect (reverb) of a sound effect.
void HuSndSeFxMixSet(s16 voiceNo, s8 fxMix) {
    HuSndSeVoice *voice = &HuSndSeVoiceTbl[voiceNo];

    if (voice->state == 1 && !(voice->flags & 0x10)) {
        HuSndSeF |= 0x10;
        if (fxMix < 0) {
            fxMix = 0;
        }
        if (!(voice->flags & 0x1000)) {
            voice->flags |= 8;
            if (voice->type == 2) {
                HuSndSeChildFxMixSet(voiceNo, fxMix);
            }
        }
        voice->fxMix = fxMix;
        HuSndSeF &= ~0x10;
    }
}

// Volume of all sound effects. Ends a fade.
void HuSndSeMasterVolSet(s8 vol) {
    s16 value;

    HuSndSeF |= 0x10;
    value = HuSndVolConv(vol);
    HuSndSeMasterVolCur = value;
    HuSndSeMasterVol = value;
    HuSndSeVolUpdateAll();
    HuSndSeFadeSpeed = 0;
    HuSndSeF &= ~0x10;
}

// Volume of all voices, also for later sound effects. Unused in the game.
void HuSndSeVolSetAll(s8 vol) {
    s32 i;

    HuSndSeF |= 0x10;
    HuSndSeVolDef = vol;
    for (i = 0; i < HuSndSeVoiceNum; i++) {
        HuSndSeVoice *voice = &HuSndSeVoiceTbl[i];

        if (voice->state == 1) {
            if (!(voice->flags & 0x1000) && voice->vol != HuSndSeVolDef) {
                voice->flags |= 2;
            }
            voice->vol = HuSndSeVolDef;
        }
    }
    HuSndSeF &= ~0x10;
}

// Position of all voices, also for later sound effects.
void HuSndSePanSetAll(u8 pan) {
    s32 i;

    HuSndSeF |= 0x10;
    if (pan >= 0x80) {
        pan = 0x7F;
    }
    for (i = 0; i < HuSndSeVoiceNum; i++) {
        HuSndSeVoice *voice = &HuSndSeVoiceTbl[i];

        if (voice->state == 1) {
            if (!(voice->flags & 0x1000) && voice->pan != pan) {
                voice->flags |= 4;
            }
            voice->pan = pan;
        }
    }
    HuSndSePanDef = pan;
    HuSndSeF &= ~0x10;
}

// Pitch of all voices, also for later sound effects. Unused in the game.
void HuSndSePitchSetAll(s16 pitch) {
    s32 i;

    HuSndSeF |= 0x10;
    if (pitch > 1200) {
        pitch = 1200;
    }
    for (i = 0; i < HuSndSeVoiceNum; i++) {
        HuSndSeVoice *voice = &HuSndSeVoiceTbl[i];

        if (voice->state == 1) {
            if (!(voice->flags & 0x1000) && voice->pitch != pitch) {
                voice->flags |= 1;
            }
            voice->pitch = pitch;
        }
    }
    HuSndSePitchDef = pitch;
    HuSndSeF &= ~0x10;
}

// Strength of the effect of all voices, also for later sound effects.
void HuSndSeFxMixSetAll(s8 fxMix) {
    s32 i;
    u8 value;

    HuSndSeF |= 0x10;
    value = (fxMix < 0) ? 0 : fxMix;
    for (i = 0; i < HuSndSeVoiceNum; i++) {
        HuSndSeVoice *voice = &HuSndSeVoiceTbl[i];

        if (voice->state == 1) {
            if (!(voice->flags & 0x10)) {
                if (!(voice->flags & 0x1000) && voice->fxMix != value) {
                    voice->flags |= 8;
                }
                voice->fxMix = value;
            }
        }
    }
    HuSndSeFxMixDef = value;
    HuSndSeF &= ~0x10;
}

// Unused in the game.
s8 HuSndSeVolDefGet(void) {
    return HuSndSeVolDef;
}

// Unused in the game.
s32 HuSndSePanDefGet(void) {
    return HuSndSePanDef;
}

// Unused in the game.
s16 HuSndSePitchDefGet(void) {
    return HuSndSePitchDef;
}

// Unused in the game.
s8 HuSndSeFxMixDefGet(void) {
    return HuSndSeFxMixDef;
}

// Turns echoes on: frames between two of them, number, and volumes from 0 to 127. A 0 turns them off. Unused in the game.
void HuSndSeEchoSet(s16 delay, s8 count, s8 decay, s8 firstVol) {
    if ((HuSndSeF & 0x8000) && (HuSndSeHead->magic == 0x5433)) {
        HuSndSeEchoNum = HuSndSeVoiceNum;
        HuSndSeEchoKillAll();
        if (((((delay << 0x18) == 0) | ((count << 0x18) == 0)) != 0) || ((((decay << 0x18) == 0) | ((firstVol << 0x18) == 0)) != 0)) {
            HuSndSeEchoNum = 0;
        }
        HuSndSeEchoDelay = delay;
        HuSndSeEchoCount = count;
        HuSndSeEchoDecay = decay / 127.0f;
        HuSndSeEchoFirstVol = firstVol / 127.0f;
    }
}

// Makes the scripts slower. Unused in the game.
void HuSndSeScriptSkipSet(s32 skip) {
    HuSndSeScriptSkip = skip;
}

// Group of a sound effect from the file, -1 if there is no such sound effect. PlaySound lets only one of a group play.
s32 HuSndSeGroupGet(s16 seNo) {
    HuSndSeInfo info;

    if (!(HuSndSeF & 0x8000)) {
        return -1;
    }
    if (seNo >= HuSndSeHead->num || seNo < 0) {
        return -1;
    }
    HuSndSeInfoGet(seNo, &info);
    return info.groupNo;
}
