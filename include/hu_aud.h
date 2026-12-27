#ifndef _HU_AUD_H_
#define _HU_AUD_H_

// Settings of the sound driver (B980.c) and of the audio manager (138F0.c).
typedef struct HuAudSettings {
    /* 0x00 */ s32 musStart; // ROM address of the music file
    /* 0x04 */ s32 musEnd;
    /* 0x08 */ s32 bankStart; // ROM address of the instruments, only for old formats of the music file
    /* 0x0C */ s32 bankEnd;
    /* 0x10 */ s32 waveStart; // ROM address of the samples of the instruments
    /* 0x14 */ s32 seStart; // ROM address of the sound effect file
    /* 0x18 */ s32 seBankStart; // the next three only for old formats of the sound effect file
    /* 0x1C */ s32 seBankEnd;
    /* 0x20 */ s32 seWaveStart;
    /* 0x24 */ s32 fxdStart; // ROM address of the file with effect settings
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 heapStart;
    /* 0x30 */ s32 heapSize;
    /* 0x34 */ s32 outputFrequency; // samples for each second
    /* 0x38 */ s32 maxVoices;
    /* 0x3C */ s32 maxUpdates;
    /* 0x40 */ s32 fxType; // up to 5: effect of the sound library, 6: fxParams, from 20: setting of the file
    /* 0x44 */ s32 fxParams;
    /* 0x48 */ s32 maxCommands;
    /* 0x4C */ s32 numDmaBuffers;
    /* 0x50 */ s32 dmaBufferSize;
    /* 0x54 */ s32 bufferLifetime; // frames that a buffer of samples stays after its last use
    /* 0x58 */ s32 frequencyFactor; // length of a frame of sound in seconds: factor / divisor
    /* 0x5C */ s32 frequencyDivisor;
    /* 0x60 */ s32 musVoiceNum;
    /* 0x64 */ s32 musEventNum;
    /* 0x68 */ s32 seAutoVoiceNum; // voices that the driver picks itself
    /* 0x6C */ s32 seFixedVoiceNum; // voices that sound effects ask for by number
    /* 0x70 */ s32 seEventNum;
    /* 0x74 */ s32 threadPriority;
    /* 0x78 */ s32 threadId;
    /* 0x7C */ s32 schedClient;
} HuAudSettings; // sizeof 0x80

#endif
