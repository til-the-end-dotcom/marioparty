extern u16 omovlstat;
extern u8 omOvlChangeF;
extern s16 HuAudBankNext;
extern s16 omobjlast;
extern s16 ommaxobjs;
extern s16 omnumobjs;
extern s8 HmfPauseF;
extern u8 pauseInfoDispF;
extern s16 omobjfirst;
extern u8 omAllPauseF;
extern s16 omnextidx;

// Fades of the 13 voices for sound effects.
typedef struct HuSndFadeWork {
    /* 0x00 */ f32 fadeVol[13]; // fade out that stops the voice
    /* 0x34 */ f32 fadeStep[13];
    /* 0x68 */ f32 holdVol[13]; // fade out that keeps the voice, see HuAudFXPauseAll
    /* 0x9C */ f32 holdStep[13];
    /* 0xD0 */ u8 flags[13]; // 1: fade out, 2: held, 4: held and still fading
} HuSndFadeWork; // sizeof 0xE0

extern u8 audio_sbf0_ROM_START[];
extern u8 audio_mbf0_ROM_START[];
extern u8 audio_mbf1_ROM_START[];
extern u8 audio_sbf1_ROM_START[];
