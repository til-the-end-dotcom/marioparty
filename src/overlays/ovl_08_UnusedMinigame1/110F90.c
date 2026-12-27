// An unused minigame for four players: the start, the camera and the course of the game. Each player rides on a Yoshi whose tongue grows,
// with a baby at its end, and stops it with A as near as possible to the partner on the other side. Within 40 units is a win.
#include "common.h"
#include "UnusedMinigame1.h"

u16 unusedMinigame1_IsExit = 0;

// Starts the minigame and adds its objects.
void unusedMinigame1_OvlEntry(void) {
    omInitObjMan(0x20, 0);
    omSysObjInit();
    Hu3DAnimInit(0x18);
    HmfSprInit(0x60);
    unusedMinigame1_CameraSet(4100.0f, 318.0f, 0.0f, 0.0f, -140.0f, 308.0f, 170.0f);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 10.0f, 80.0f, 8000.0f);
    Hu3DBackClearSet(0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omAddObj(0, 0, 0, -1, unusedMinigame1_GameInit);
    unusedMinigame1_TearsAnim = -1;
    unusedMinigame1_NoTearsAnim = -1;
    unusedMinigame1_ColorShuffle();
    unusedMinigame1_StageCreate();
    unusedMinigame1_PlayerCreate();
    omAddObj(0x2710, 0, 0, -1, unusedMinigame1_ExitCheck);
    SetFadeInTypeAndTime(0, 0x10);
    unusedMinigame1_StartStep = 1;
    PlaySound(0x1AC);
    PlaySound(0x1AE);
}

// Puts the colors of the Yoshis in a random order.
void unusedMinigame1_ColorShuffle(void) {
    s32 r;
    s32 a;
    s32 b;
    s32 i;
    u8 color;

    for (i = 0; i < 4; i++) {
        unusedMinigame1_ColorOrder[i] = i;
    }
    i = 0x10;
    do {
        i--;
        r = rand8();
        a = (r >> 4) & 3;
        b = r & 3;
        color = unusedMinigame1_ColorOrder[b];
        unusedMinigame1_ColorOrder[b] = unusedMinigame1_ColorOrder[a];
        unusedMinigame1_ColorOrder[a] = color;
    } while (i != 0);
}

// Sets up the game.
void unusedMinigame1_GameInit(omObjData *obj) {
    unusedMinigame1_GameStep = 0;
    unusedMinigame1_UnusedTimer = 0x1E;
    mgPlayStat = 0;
    unusedMinigame1_TongueScale = 1.0f;
    unusedMinigame1_TongueSpeed = 0.0f;
    obj->func_ptr = unusedMinigame1_GameMain;
}

// Runs the parts of the game: start, growing tongues, end.
void unusedMinigame1_GameMain(omObjData *obj) {
    if (omOvlChangeF != 1) {
        switch (unusedMinigame1_GameStep) {
        case 0:
            unusedMinigame1_StartMain();
            return;
        case 1:
            unusedMinigame1_TongueSpeed += 0.005f;
            if (unusedMinigame1_TongueSpeed > 1.0f) {
                unusedMinigame1_TongueSpeed = 1.0f;
            }
            unusedMinigame1_TongueScale += unusedMinigame1_TongueSpeed;
            if (unusedMinigame1_TongueScale > 15.0f) {
                unusedMinigame1_TongueScale = 15.0f;
                unusedMinigame1_GameStep = 2;
                unusedMinigame1_EndStep = 1;
            }
            Center.x += 8.0f;
            if (Center.x > 165.0f) {
                Center.x = 165.0f;
            }
            unusedMinigame1_UnusedTimer--;
            if (unusedMinigame1_UnusedTimer == 0) {
                unusedMinigame1_UnusedTimer = 0x1E;
                return;
            }
            break;
        case 2:
            unusedMinigame1_EndMain();
            break;
        }
    }
}

// Shows the partners and then the players. Returns the step, 0 at the end.
s32 unusedMinigame1_CameraIntroMain(void) {
    switch (unusedMinigame1_CameraStep) {
    case 1:
        unusedMinigame1_CameraTimer--;
        if (unusedMinigame1_CameraTimer == 0) {
            unusedMinigame1_CameraSpeed = 8.0f;
            unusedMinigame1_CameraAccel = -0.1f;
            unusedMinigame1_CameraStep++;
        }
        break;
    case 2:
        Center.x += unusedMinigame1_CameraSpeed;
        unusedMinigame1_CameraSpeed += unusedMinigame1_CameraAccel;
        if (Center.x > 165.0f) {
            unusedMinigame1_CameraStep++;
            unusedMinigame1_CameraTimer = 0xA;
        }
        break;
    case 3:
        unusedMinigame1_CameraTimer--;
        if (unusedMinigame1_CameraTimer == 0) {
            unusedMinigame1_CameraStep++;
            unusedMinigame1_CameraSpeed = 0.0f;
            unusedMinigame1_CameraAccel = -2.5f;
            unusedMinigame1_CameraTimer = 5;
        }
        break;
    case 4:
        Center.x += unusedMinigame1_CameraSpeed;
        unusedMinigame1_CameraSpeed += unusedMinigame1_CameraAccel;
        if (Center.x < -140.0f) {
            unusedMinigame1_CameraSpeed = 0.0f - (unusedMinigame1_CameraSpeed / 2.0f);
            unusedMinigame1_CameraTimer--;
            if (unusedMinigame1_CameraTimer == 0) {
                unusedMinigame1_CameraStep = 0;
            }
        }
        break;
    }
    if (Center.x > 165.0f) {
        Center.x = 165.0f;
    } else if (Center.x < -140.0f) {
        Center.x = -140.0f;
    }
    return unusedMinigame1_CameraStep;
}

// The start of the game: fade in, camera, start message.
void unusedMinigame1_StartMain(void) {
    s32 mesStat;

    switch (unusedMinigame1_StartStep) {
    case 1:
        if (WipeStatGet() == 0) {
            unusedMinigame1_CameraTimer = 4;
            unusedMinigame1_CameraStep = 1;
            unusedMinigame1_StartStep = 2;
            return;
        }
    default:
        return;
    case 2:
        if (!(unusedMinigame1_CameraIntroMain() & 0xFFFF)) {
            unusedMinigame1_StartStep = 4;
            return;
        }
        break;
    case 4:
        unusedMinigame1_StartStep = 5;
        GMesCreate(0xD);
        return;
    case 5:
        mesStat = GMesStatAllGet();
        if ((mesStat == 0) || (mesStat & 2)) {
            unusedMinigame1_StartStep = 6;
            mgPlayStat = 1;
            PlaySound(0x102);
            return;
        }
        break;
    case 6:
        if (unusedMinigame1_RiderMotionCheck() != 0) {
            unusedMinigame1_GameStep = 1;
        }
        break;
    }
}

// The end of the game: result, message, fade out.
void unusedMinigame1_EndMain(void) {
    s32 mesStat;

    switch (unusedMinigame1_EndStep) {
    case 1:
    case 2:
        mgPlayStat = 2;
        unusedMinigame1_EndStep = 3;
        unusedMinigame1_CameraTimer = 0x78;
        unusedMinigame1_ResultExec();
        HuAudSeqFadeOut(0x28);
        return;
    case 3:
        mesStat = GMesStatAllGet();
        if ((mesStat == 0) || (mesStat & 2)) {
            mgPlayStat = 3;
            unusedMinigame1_EndStep = 4;
            return;
        }
    default:
        return;
    case 4:
        if (GMesWait() == 0) {
            unusedMinigame1_EndStep = 5;
            InitFadeOut(0, 0x14);
            return;
        }
        break;
    case 5:
        if (WipeStatGet() == 0) {
            unusedMinigame1_IsExit = 1;
        }
        break;
    }
}

// Leaves the overlay at the end of the game.
void unusedMinigame1_ExitCheck(void) {
    if ((omSysExitReq != 0) || (unusedMinigame1_IsExit != 0)) {
        MgAccelDiv = 15.0f;
        HuAudSeqFadeOut(0xA);
        omOvlReturnEx(1);
    }
}

// Unused in the game: does nothing.
void unusedMinigame1_EmptyFunc(void) {
}
