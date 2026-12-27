// Turns the music of the board down and up again.
// Mario Party 2: the MBMusicFade functions.

#include "common.h"

void MBMusicFadeUp(void);
static void sMBMusicFadeUpProc(void);

static void sMBMusicFadeDownProc(void);

// Volume from 96 to 127 in 16 frames.
static void sMBMusicFadeUpProc(void) {
    f32 volume = 96.0f;

    HuAudSeqVolSet(96);

    while (volume < 127.0f) {
        HuPrcVSleep();
        volume += 1.9375f;
        if (volume >= 127.0f) {
            volume = 127.0f;
        }
        HuAudSeqVolSet((s8)volume);
    }
    EndProcess(NULL);
}

// Volume from 127 to 96 in 16 frames.
static void sMBMusicFadeDownProc(void) {
    f32 volume = 127.0f;
    
    HuAudSeqVolSet(127);
    while (volume > 96.0f) {
        HuPrcVSleep();
        volume -= 1.9375f;
        if (volume <= 96.0f) {
            volume = 96.0f;
        }
        HuAudSeqVolSet((s8)volume);
    }
    EndProcess(NULL);
}

// Make the music quieter.
void MBMusicFadeDown(void) {
    omAddPrcObj(sMBMusicFadeDownProc, 0xEFFF, 0, 0);
}

// Bring the music back to full volume.
void MBMusicFadeUp(void) {
    omAddPrcObj(sMBMusicFadeUpProc, 0xEFFF, 0, 0);
}
