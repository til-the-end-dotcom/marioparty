#include "hu_aud.h"

// Instruments of a piece of music.
typedef struct HuSndMusEntry {
    /* 0x00 */ u8 bankNo;
    /* 0x01 */ u8 vol;
    /* 0x02 */ char pad_02[0x2];
    /* 0x04 */ s32 bankAddr;
    /* 0x08 */ s32 bankSize;
    /* 0x0C */ s32 waveAddr;
} HuSndMusEntry;

// A bank file, or in the newer formats a list of ALSound.
typedef struct HuSndSeBankData {
    /* 0x00 */ s16 magic; // "B1" for a bank file
    /* 0x02 */ char pad_02[0x6];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char pad_0C[0x2];
    /* 0x0E */ u8 unk_0E;
} HuSndSeBankData;

// Additional settings of a sound effect in format T3.
typedef struct HuSndSeExtra {
    /* 0x00 */ u8 fxMix;
    /* 0x01 */ u8 echoVol;
    /* 0x02 */ u8 playerVoice; // lower half: on, upper half: voices from one player to the next
    /* 0x03 */ u8 groupNo;
    /* 0x04 */ char pad_04[0x4];
} HuSndSeExtra; // size 0x8

// Start of the scripts.
typedef struct HuSndSeScriptFile {
    /* 0x00 */ u16 *scriptTbl;
    /* 0x04 */ u16 *pitchTbl;
} HuSndSeScriptFile;

// Position of a sound effect.
typedef struct HuSndSePos {
    /* 0x00 */ f32 listenerSpeed;
    /* 0x04 */ f32 sourceSpeed;
    /* 0x08 */ f32 distLast; // below 0: none yet
    /* 0x0C */ s16 dopplerCnt;
    /* 0x0E */ u8 minVol; // with 0x80 the sound effect never gets quieter than this
    /* 0x0F */ char pad_0F[0x1];
} HuSndSePos; // size 0x10

// Echoes of a sound effect.
typedef struct HuSndSeEchoWork {
    /* 0x00 */ s16 seNo; // -1: none
    /* 0x02 */ s16 voiceNo;
    /* 0x04 */ s8 vol;
    /* 0x05 */ u8 posVol;
    /* 0x06 */ u8 pan;
    /* 0x07 */ s8 echoVol;
    /* 0x08 */ s8 wait;
    /* 0x09 */ s8 count;
    /* 0x0A */ char pad_0A[0x2];
} HuSndSeEchoWork; // size 0xC

s16 HuSndSePlay(s16 seNo);

extern f64 D_800CA5E0;
extern f64 D_800CA5E8;
extern f64 D_800CA5F0;
extern f64 D_800CA5F8;
extern f64 D_800CA600;
extern f64 D_800CA6C8;
extern s32 HuSndMusBankRest; // bytes of the instruments that still have to be loaded
extern s32 HuSndMusBank; // instruments of the music (ALBankFile)
extern ALSeqPlayer *HuSndMusPlayer;
extern s32 HuSndMusSeqBuf; // notes of the music, as in the ROM
extern s32 HuSndMusSeq; // notes of the music (ALCSeq)
extern HuSndMusEntry *HuSndMusTbl; // instruments and volume of each piece
extern s32 HuSndMusBankAddr; // ROM address of the instruments that are loaded
extern s32 HuSndMusState; // 0: stopped, 1: playing, 2: stopping
extern s32 HuSndMusF; // 1: start, 2: paused, 4: resume, 8: fade in, 0x10: locked, 0x100: instruments are loading, 0x200: notes are loaded, 0x8000: ready
extern f32 HuSndMusFadeSpeed; // above 0: fade out, below 0: fade in
extern f32 HuSndMusFadePos;
extern s16 HuSndMusNo;
extern s16 HuSndMusVolLast;
extern s16 HuSndMusVol; // volume of the piece
extern s16 HuSndMusMasterVol;
extern HuSndSeBankData *HuSndSeBank;
extern ALSndPlayer *HuSndSePlayer;
extern HuSndSeExtra *HuSndSeExtraTbl;
extern s32 HuSndSeVoiceNum;
extern s32 HuSndSePlayNum; // voices in use
extern s32 HuSndSeF; // 1: paused, 0x10: locked, 0x8000: ready
extern f32 HuSndSeFadeSpeed; // above 0: fade out, below 0: fade in
extern f32 HuSndSeFadePos;
extern s16 HuSndSeMasterVol;
extern s16 HuSndSeMasterVolCur; // with the fade
extern u16 HuSndSePitchDef;
extern s16 HuSndSePauseVol; // falls to 0 during a pause
extern s8 HuSndSeVolDef;
extern u8 HuSndSePanDef;
extern u8 HuSndSeFxMixDef;
extern s8 HuSndSeScriptSkip; // frames that the scripts wait between two steps
extern HuSndSeScriptFile *HuSndSeScriptHead;
extern HuSndSePos *HuSndSePosTbl;
extern f32 HuSndSeDistNear; // up to here a sound effect has the full volume
extern f32 HuSndSeDistRange; // after this distance more it is silent
extern f32 HuSndSePanDistNear;
extern f32 HuSndSePanDistRange;
extern u16 HuSndSePosAngle; // is added to every direction
extern s16 HuSndSeDopplerDelay;
extern f32 HuSndSeSoundSpeed;
extern f32 HuSndSeDopplerScale;
extern HuSndSeEchoWork *HuSndSeEchoTbl;
extern f32 HuSndSeEchoDecay; // factor from one echo to the next
extern f32 HuSndSeEchoFirstVol;
extern s32 HuSndSeEchoNum;
extern s8 HuSndSeEchoDelay; // frames between two echoes
extern s8 HuSndSeEchoCount;
extern s8 HuSndSeEchoNext;
extern u8 HuSndMonoF; // 1: mono

// Addresses in the sound effect file, after the list of the sound effects.
typedef struct HuSndSeFileHead {
    /* 0x00 */ s32 soundNum;
    /* 0x04 */ s32 bankAddr;
    /* 0x08 */ s32 bankSize;
    /* 0x0C */ s32 waveAddr;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 scriptAddr;
    /* 0x18 */ s32 scriptSize;
    /* 0x1C */ u32 extraAddr;
    /* 0x20 */ s32 extraSize;
} HuSndSeFileHead; // sizeof 0x24

// Settings of a sound effect, from any format of the file.
typedef struct HuSndSeInfo {
    /* 0x00 */ ALSound *sound;
    /* 0x04 */ f32 pitch;
    /* 0x08 */ s32 flags; // as in HuSndSeVoice
    /* 0x0C */ s16 seNo;
    /* 0x0E */ s16 scriptNo; // -1: none
    /* 0x10 */ s16 vol;
    /* 0x12 */ u8 pan;
    /* 0x13 */ u8 priorityVoice;
    /* 0x14 */ u8 minVol;
    /* 0x15 */ s8 fxMix;
    /* 0x16 */ s8 echoVol;
    /* 0x17 */ u8 playerVoice;
    /* 0x18 */ u8 groupNo;
    /* 0x19 */ char unk_19[7];
} HuSndSeInfo; // sizeof 0x20

// HuSndSeScript, as HuSndSeScriptPitch reads it.
typedef struct HuSndSeScriptWave {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s32 flags;
    /* 0x08 */ char pad_08[6];
    /* 0x0E */ s16 pitch;
    /* 0x10 */ char pad_10[13];
    /* 0x1D */ u8 waveType;
    /* 0x1E */ char pad_1E[2];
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
    /* 0x38 */ u8 *table;
    /* 0x3C */ u8 *tableStart;
    /* 0x40 */ f32 tableScale;
    /* 0x44 */ s16 tableDelay;
    /* 0x46 */ s16 tableBase;
    /* 0x48 */ s16 tableStep;
    /* 0x4A */ s16 tableValue;
    /* 0x4C */ s16 tableCount;
} HuSndSeScriptWave;

// HuSndSeVoice, as HuSndSeScriptPitch reads it.
typedef struct HuSndSeVoiceWave {
    /* 0x00 */ char pad_00[8];
    /* 0x08 */ s32 changed;
    /* 0x0C */ char pad_0C[12];
    /* 0x18 */ s16 pitch;
} HuSndSeVoiceWave;
