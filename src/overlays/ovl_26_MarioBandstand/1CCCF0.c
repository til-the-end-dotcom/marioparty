// Mario Bandstand: the start and the steps of the game.
// One player is the conductor and the other three play an instrument. Everybody presses at the right moment of the music, and those with the fewest
// mistakes get ten coins. The game is not in Mario Party 2.
#include "common.h"
#include "1CCCF0.h"
#include "MarioBandstand.h"

u16 marioBandstand_IsExitReady = 0;

// Starts the minigame and adds its objects.
void marioBandstand_OvlEntry(void) {
    s32 i;

    Hu3DAnimInit(4);
    HmfSprInit(0x48);
    omInitObjMan(0x10, 0);
    marioBandstand_SavedFlags = omovlstat;
    omovlstat &= ~0x10;
    omSysObjInit();
    marioBandstand_CameraSet(1150.0f, -10.0f, 0, 0, 0, 50.0f, 445.0f);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 25.0f, 80.0f, 8000.0f);
    Hu3DBGColorSet(0, 0, 0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omAddObj(0, 0, 0, -1, &marioBandstand_GameInit);
    omSetStatBit(omAddObj(6, 0, 0, -1, &marioBandstand_SongMain), 0xA0);

    for (i = 0; i < 16; i++) {
        marioBandstand_SprModels[i] = -1;
    }

    marioBandstand_ShadowModel = -1;
    marioBandstand_StageCreate();
    marioBandstand_PlayerCreate();
    marioBandstand_ScoreCreate();
    omAddObj(0x2710, 0, 0, -1, &marioBandstand_ExitCheck);
    SetFadeInTypeAndTime(0, 0x10);
    marioBandstand_StartStep = 1;
}

// Clears the state of the game.
void marioBandstand_GameInit(omObjData* obj) {
    marioBandstand_GameStep = 0;
    mgPlayStat = 0;
    obj->func_ptr = &marioBandstand_GameMain;
}

// The parts of the game: start, song and end.
void marioBandstand_GameMain(void) {
    if (omOvlChangeF != 1) {
        switch (marioBandstand_GameStep) {
        case 0:
            marioBandstand_StartMain();
            return;
        case 1:
            if (marioBandstand_SongFlagGet(0x4000) != 0) {
                marioBandstand_GameStep = 2;
                marioBandstand_EndStep = 1;
                mgPlayStat = 2;
                return;
            }
            break;
        case 2:
            marioBandstand_EndMain();
            break;
        }
    }
}

// The start: the curtain opens and the camera comes closer.
void marioBandstand_StartMain(void) {
    switch ((u16) marioBandstand_StartStep) {
    case 1:
        marioBandstand_StageSet(0x6A);
        marioBandstand_Timer = 0x2D;
        marioBandstand_StartStep = 2;
        return;
    case 2:
        marioBandstand_Timer--;
        if (marioBandstand_Timer == 0) {
            marioBandstand_Timer = 0x1E;
            marioBandstand_StartStep = 3;
            return;
        }
    default:
        return;
    case 3:
        marioBandstand_Timer--;
        if (marioBandstand_Timer == 0) {
            marioBandstand_Timer = 0x1E;
            PlaySound(0x1B1);
            PlaySound(0x1B2);
            marioBandstand_StartStep = 4;
            return;
        }
        break;
    case 4:
        marioBandstand_Timer--;
        if (marioBandstand_Timer == 0) {
            marioBandstand_StartStep = 5;
            marioBandstand_StageSet(1);
            marioBandstand_StageSet(0x69);
            marioBandstand_Timer = 0x6E;
            return;
        }
        break;
    case 5:
        marioBandstand_Timer--;
        if (marioBandstand_Timer == 0) {
            marioBandstand_SongStart();
            Hu3DBackClearSet(0);
            marioBandstand_StartStep = 6;
            GMesCreate(0);
            marioBandstand_StageSet(2);
            return;
        }
        CZoom -= 1.5f;
        if (CZoom < 1000.0f) {
            CZoom = 1000.0f;
        }
        Center.y += 1.7f;
        if (Center.y > 220.0f) {
            Center.y = 220.0f;
            return;
        }
        break;
    case 6:
        if (GMesStatAllGet() == 0) {
            marioBandstand_GameStep = 1;
            mgPlayStat = 1;
        }
        break;
    }
}

// The end: the camera goes back and the winners are shown.
void marioBandstand_EndMain(void) {
    s32 isIsland;
    s32 result;

    isIsland = _CheckFlag(FLAG_ISLAND);
    switch ((u16) marioBandstand_EndStep) {
    case 1:
        marioBandstand_ResultStep = 0;
        marioBandstand_MusicTimer = 0xFFFF;
        marioBandstand_StageSet(3);
        marioBandstand_Timer = 0;
        marioBandstand_EndTimer = 0;
        result = marioBandstand_ResultSet();
        if (result < 0x10) {
            marioBandstand_StageSet(0x65);
            PlaySound(0x1B1);
            PlaySound(0x1B2);
        } else if (result < 0x28) {
            PlaySound(0x1B1);
        }
        Hu3DBackClearSet(1);
        marioBandstand_EndStep = 2;
        return;
    case 2:
        marioBandstand_EndTimer++;
        if (marioBandstand_EndTimer == 0x2D) {
            GMesCreate(2);
            marioBandstand_ResultStep = 1;
        } else if (marioBandstand_ResultStep == 1) {
            result = GMesStatAllGet();
            if ((result == 0) || (result & 2)) {
                marioBandstand_ResultStep = 2;
                marioBandstand_MusicTimer = 0x19;
                result = marioBandstand_WinnerShow(2);
                if (isIsland == 0) {
                    switch (result) {
                    case 0:
                        PlayMusic(0x35);
                        break;
                    case 1:
                        PlayMusic(0x32);
                        break;
                    case 4:
                        PlayMusic(0x37);
                        break;
                    case 2:
                    case 3:
                        PlayMusic(0x36);
                        break;
                    }
                }
            }
        } else if (marioBandstand_ResultStep == 2) {
            if (marioBandstand_MusicTimer != 0) {
                marioBandstand_MusicTimer--;
            } else {
                marioBandstand_ResultStep = 3;
                if (marioBandstand_WinnerShow(2) == 1) {
                    marioBandstand_WinnerShow(1);
                }
            }
        }
        if (marioBandstand_EndTimer == 60.0f) {
            marioBandstand_WinnerShow(0);
            marioBandstand_Timer = marioBandstand_EndTimer;
        }
        CZoom += 11.2375f;
        if (CZoom > 1899.0f) {
            CZoom = 1899.0f;
            if (marioBandstand_ResultStep >= 3) {
                marioBandstand_Timer = 0x5A - (marioBandstand_EndTimer - marioBandstand_Timer);
                if (marioBandstand_Timer < 0) {
                    marioBandstand_Timer = 0;
                }
                if (isIsland != 0) {
                    marioBandstand_EndStep = 6;
                    return;
                }
                marioBandstand_EndStep = 4;
                return;
            }
        }
    default:
        return;
    case 4:
        if (marioBandstand_Timer != 0) {
            marioBandstand_Timer--;
            return;
        }
        marioBandstand_StageSet(0);
        marioBandstand_EndStep = 6;
        marioBandstand_Timer = 0x23;
        return;
    case 5:
        result = GMesStatAllGet();
        if ((result == 0) || (result & 2)) {
            marioBandstand_EndStep = 6;
            marioBandstand_Timer = 0x3C;
            return;
        }
        break;
    case 6:
        if (isIsland != 0) {
            if (GMesWait() == 0) {
                marioBandstand_EndStep = 7;
                InitFadeOut(0, 0x14);
                return;
            }
        } else {
            marioBandstand_Timer--;
            if (marioBandstand_Timer == 0) {
                marioBandstand_EndStep = 7;
                InitFadeOut(0, 0x23);
                return;
            }
        }
        break;
    case 7:
        if (WipeStatGet() == 0) {
            marioBandstand_IsExitReady = 1;
        }
        break;
    }
}

// Leaves when the game is over or asked to stop.
void marioBandstand_ExitCheck(void) {
    if ((omSysExitReq != 0) || (marioBandstand_IsExitReady != 0)) {
        omovlstat = marioBandstand_SavedFlags;
        HuAudSeqFadeOut(0xA);
        omOvlReturnEx(1);
    }
}
