// Shows the three logo pictures after power-on, then goes to the opening movie.
// With event 1, START skips to the overlay that starts a 64DD disk (ovl_67).

#include "common.h"
#include "2BA4F0.h"

s32 logosSequence_SkipEnableF = 0;
s32 logosSequence_SkipF = 0;

void logosSequence_LogoMain(void);
extern u8 slInitF;
extern Process *logosSequence_MainProcess;
void logosSequence_ExitWatch(omObjData *arg0);
void logosSequence_PadMain(void);
extern s8 omSysPauseEnableFlag;

void logosSequence_Init();
void espKill(u16 spriteId);
s32 HuGetPadInserted(s16);

// Sets up the camera and the objects of the scene. The skip check only runs when it is enabled for this event.
void logosSequence_Init(void) {
    InitCameras(1);
    omInitObjMan(0x10, 4);
    omSysPauseEnableFlag = 1;
    logosSequence_MainProcess = omAddPrcObj(logosSequence_LogoMain, 0xA, 0, 0);
    omAddObj(0x3E8, 0, 0, -1, &logosSequence_ExitWatch);
    if ((logosSequence_SkipEnableF != 0) && (slInitF == 0)) {
        omAddObj(0xA, 0, 0, -1, &logosSequence_PadMain);
    }
}

// Event 0: the logos cannot be skipped with START.
void logosSequence_Start(void) {
    logosSequence_SkipEnableF = 0;
    logosSequence_Init();
}

// Event 1: START skips the logos.
void logosSequence_StartSkippable(void) {
    logosSequence_SkipEnableF = 1;
    logosSequence_Init();
}

void logosSequence_ExitMain(void);

// Waits until the logos are over or skipped, then fades the picture out.
void logosSequence_ExitWatch(omObjData *arg0) {
    if ((omSysExitReq != 0 || logosSequence_SkipF != 0) && WipeStatGet() == 0) {
        WipeColorSet(0, 0, 0);
        InitFadeOut(0, 9);
        arg0->func_ptr = logosSequence_ExitMain;
    }
}

// Leaves the overlay when the fade is done.
void logosSequence_ExitMain(void) {
    if (WipeStatGet() == 0) {
        if (logosSequence_SkipF != 0) {
            omOvlGotoEx(0x67, 1, 0x91);
            return;
        }
        omOvlCallEx(0x61, 0, 0x91);
        omOvlHisChg(1, 0x81, 0, 0x91);
    }
}

// Sets the skip flag when START is pressed on the first connected controller.
void logosSequence_PadMain(void) {
    s32 padNo;
    s32 inserted;

    if (WipeStatGet() == 0) {
        for (padNo = 0; padNo < 4; padNo++) {
            inserted = HuGetPadInserted(padNo);
            if (inserted == 1) {
                if (ContBtnTrg[padNo] & 0x1000) {
                    logosSequence_SkipF = inserted;
                }
                break;
            }
        }
    }
}

// Shows the three logos one after another, each for 45 frames between two fades.
void logosSequence_LogoMain(void) {
    s32 anim;
    u16 espNo;

    anim = InitSprite(0x9006D);
    espNo = InitEspriteSlot((s16)anim, 0, 1);
    SetBasicSpritePos(espNo, 0xA0, 0x78);
    ShowBasicSprite(espNo);
    espPriSet(espNo, 0xFFFF);
    SetFadeInTypeAndTime(0, 0x1E);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(45);
    InitFadeOut(0, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    espKill(espNo);
    SprAnimKill(anim);
    HuPrcSleep(9);
    anim = InitSprite(0x9006E);
    espNo = InitEspriteSlot((s16)anim, 0, 1);
    SetBasicSpritePos(espNo, 0xA0, 0x78);
    ShowBasicSprite(espNo);
    espPriSet(espNo, 0xFFFF);
    SetFadeInTypeAndTime(0, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(45);
    InitFadeOut(0, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    espKill(espNo);
    SprAnimKill(anim);
    HuPrcSleep(9);
    espNo = InitEspriteSlot((s16)InitSprite(0x9006F), 0, 1);
    SetBasicSpritePos(espNo, 0xA0, 0x78);
    ShowBasicSprite(espNo);
    espPriSet(espNo, 0xFFFF);
    SetFadeInTypeAndTime(0, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    HuPrcSleep(45);
    omSysExitReq = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}
