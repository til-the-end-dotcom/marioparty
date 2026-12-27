// Option House: the player can erase the saved data, listen to the music on the juke box, choose stereo or mono and
// let the parrot repeat voices.

#include "OptionsHouse.h"

typedef struct { u8 cursorNo; u8 cameraNo; s32 mes; } OptionMenu;
typedef struct { s16 musicNo; char pad_02[2]; s32 nameMes; s8 setNo; s8 voiceNum; char pad_0A[2]; } JukeBoxSong;

Vec3f optionsHouse_CameraPosTbl[] = {
    { 0.0f, 190.0f, 0.0f },
    { 0.0f, 190.0f, 0.0f },
    { 0.0f, 190.0f, 0.0f },
    { 0.0f, 190.0f, 0.0f },
    { 0.0f, 190.0f, 0.0f },
    { 0.0f, 160.0f, -140.0f },
    { 140.0f, 175.0f, 0.0f },
    { 312.0f, 233.0f, -5.0f },
    { -215.0f, 265.0f, 145.0f },
    { -280.0f, 320.0f, 125.0f },
    { 167.0f, 285.0f, 217.0f }
};

Vec3f optionsHouse_CameraRotTbl[] = {
    { 12.0f, 180.0f, 0.0f },
    { 6.0f, 90.0f, 0.0f },
    { 4.0f, 0.0f, 0.0f },
    { 0.0f, 295.0f, 0.0f },
    { 348.0f, 257.0f, 0.0f },
    { 12.0f, 180.0f, 0.0f },
    { 6.0f, 90.0f, 0.0f },
    { 30.0f, 89.5f, 0.0f },
    { 0.0f, 290.0f, 0.0f },
    { 9.0f, 215.0f, 0.0f },
    { 6.0f, 68.5f, 0.0f }
};

Vec optionsHouse_CursorPosTbl[] = {
    { 0.0f, 120.0f, -323.0f },
    { 470.0f, 150.0f, 0.0f },
    { 0.0f, 150.0f, 520.0f },
    { -400.0f, 280.0f, 210.0f },
    { -420.0f, 250.0f, -100.0f }
};

OptionMenu optionsHouse_MenuTbl[] = {
    { 0, 0, 1098 },
    { 1, 1, 1102 },
    { 2, 2, 1100 },
    { 3, 3, 1099 },
    { 4, 4, 1103 }
};

// The saved data is erased when the overlay ends.
s32 optionsHouse_EraseF = 0;
// Song in JukeBoxTbl that the juke box plays, -1 = none.
s16 optionsHouse_PlayNo = -1;
// Which of the two sound banks is loaded.
s16 optionsHouse_SongSet = 0;

// Places of the pointer beside the six lines of the juke box.
Vec optionsHouse_PointerPosTbl[] = {
    { 426.0f, 199.0f, -42.5f },
    { 421.0f, 189.79999f, -42.5f },
    { 415.0f, 180.65001f, -42.5f },
    { 409.4f, 171.04999f, -42.5f },
    { 404.0f, 160.8f, -42.5f },
    { 397.59998f, 150.9f, -42.5f }
};

JukeBoxSong optionsHouse_JukeBoxTbl[] = {
    { 6, { 0, 0 }, 1159, 1, 0, { 0, 0 } },
    { 1, { 0, 0 }, 1116, 1, 0, { 0, 0 } },
    { 42, { 0, 0 }, 1157, 0, 0, { 0, 0 } },
    { 2, { 0, 0 }, 1117, 0, 0, { 0, 0 } },
    { 4, { 0, 0 }, 1119, 0, 0, { 0, 0 } },
    { 5, { 0, 0 }, 1120, 0, 0, { 0, 0 } },
    { 6, { 0, 0 }, 1121, 0, 0, { 0, 0 } },
    { 7, { 0, 0 }, 1122, 0, 0, { 0, 0 } },
    { 3, { 0, 0 }, 1118, 0, 0, { 0, 0 } },
    { 17, { 0, 0 }, 1132, 0, 0, { 0, 0 } },
    { 43, { 0, 0 }, 1158, 0, 0, { 0, 0 } },
    { 8, { 0, 0 }, 1123, 0, 0, { 0, 0 } },
    { 9, { 0, 0 }, 1124, 0, 0, { 0, 0 } },
    { 10, { 0, 0 }, 1125, 0, 0, { 0, 0 } },
    { 11, { 0, 0 }, 1126, 0, 0, { 0, 0 } },
    { 12, { 0, 0 }, 1127, 0, 1, { 0, 0 } },
    { 13, { 0, 0 }, 1128, 0, 0, { 0, 0 } },
    { 21, { 0, 0 }, 1136, 0, 0, { 0, 0 } },
    { 26, { 0, 0 }, 1141, 0, 0, { 0, 0 } },
    { 27, { 0, 0 }, 1142, 0, 0, { 0, 0 } },
    { 28, { 0, 0 }, 1143, 0, 0, { 0, 0 } },
    { 25, { 0, 0 }, 1140, 0, 0, { 0, 0 } },
    { 29, { 0, 0 }, 1144, 0, 0, { 0, 0 } },
    { 30, { 0, 0 }, 1145, 0, 0, { 0, 0 } },
    { 35, { 0, 0 }, 1150, 0, 0, { 0, 0 } },
    { 38, { 0, 0 }, 1153, 0, 0, { 0, 0 } },
    { 31, { 0, 0 }, 1146, 0, 0, { 0, 0 } },
    { 32, { 0, 0 }, 1147, 0, 0, { 0, 0 } },
    { 37, { 0, 0 }, 1152, 0, 0, { 0, 0 } },
    { 33, { 0, 0 }, 1148, 0, 0, { 0, 0 } },
    { 39, { 0, 0 }, 1154, 0, 0, { 0, 0 } },
    { 34, { 0, 0 }, 1149, 0, 0, { 0, 0 } },
    { 36, { 0, 0 }, 1151, 0, 0, { 0, 0 } },
    { 19, { 0, 0 }, 1134, 0, 0, { 0, 0 } },
    { 18, { 0, 0 }, 1133, 0, 0, { 0, 0 } },
    { 16, { 0, 0 }, 1131, 0, 0, { 0, 0 } },
    { 14, { 0, 0 }, 1129, 0, 1, { 0, 0 } },
    { 2, { 0, 0 }, 1155, 1, 0, { 0, 0 } },
    { 3, { 0, 0 }, 1156, 1, 0, { 0, 0 } },
    { 49, { 0, 0 }, 1164, 0, 0, { 0, 0 } },
    { 65, { 0, 0 }, 1165, 0, 0, { 0, 0 } },
    { 47, { 0, 0 }, 1162, 0, 0, { 0, 0 } },
    { 48, { 0, 0 }, 1163, 0, 0, { 0, 0 } },
    { 15, { 0, 0 }, 1130, 0, 1, { 0, 0 } },
    { 5, { 0, 0 }, 1135, 1, 0, { 0, 0 } }
};

s16 optionsHouse_ParrotSeTbl[] = {
    1050, 1051, 1052, 1053, 1054, 1056, 1057, 1058, 1059, 1061, 1082, 1083, 1125, 1126, 1127, 1128,
    1129, 1130, 1131, 1098, 1099, 1100, 1101, 1102, 1103, 1105, 1106, 1107, 1108, 1109, 1110, 1119,
    1120, 1121, 1122, 1123, 1124, 1091, 1092, 1093, 1094, 1095, 1096, 1112, 1113, 1114, 1115, 1116,
    1117
};

void optionsHouse_ParrotMain(void);
void optionsHouse_JukeBoxMain(void);
s32 TownWinChoiceExec(void *arg0, s16 arg1);

// Sets up the Option House.
void optionsHouse_OvlEntry(void) {
    InitCameras(1);
    omInitObjMan(0x20, 4);
    omSetStatBit(omAddObj(0x7FDA, 0U, 0U, -1, TownCameraMain), 0xA0);
    townCameraPad = 0;
    HuWinInit();
    HmfLightColorSet(0U, 0U, 0U, 0U);
    HmfLightColorSet(1U, 0U, 0U, 0U);
    optionsHouse_RoomInit();
    optionsHouse_ObjInit();
    optionsHouse_MainProcess = omAddPrcObj(optionsHouse_MenuMain, 0xAU, 0, 0);
    SetFadeInTypeAndTime(0xFF, 8);
    TownInit();
    optionsHouse_MesWin = TownWinCreate();
    PlayMusic(5);
}

// Moves the camera to one of the views.
void optionsHouse_CameraSet(s32 no) {
    townCameraPos = &optionsHouse_CameraPosTbl[no];
    townCameraRot = &optionsHouse_CameraRotTbl[no];
}

// Shows a message in the message window.
void optionsHouse_MesSet(void* mes) {
    HuWinMesClear(optionsHouse_MesWin);
    HuWinMesColSet(optionsHouse_MesWin, 7);
    LoadStringIntoWindow(optionsHouse_MesWin, mes, -1, -1);
}

void optionsHouse_EraseMain(void);
void optionsHouse_SoundLeverMain(void);

// Process of the menu.
void optionsHouse_MenuMain(void) {
    Vec2f screen;
    s32 lastMes = -1;
    s32 choice = 0;
    u16 cursor;
    s32 button;
    s32 choiceMax;

    cursor = InitEspriteSlot((s16) InitSprite(0x85), 1, 1);
    ShowBasicSprite(cursor);
    espPriSet(cursor, 0xFFFF);
    while (1) {
        button = MBSavePadGet();
        HuWinPauseF = 1;
        if (button & 0x8000) {
            townCameraPad = 0;
            HuWinPauseF = 0;
            PlaySound(0xF6);
            espDispOff(cursor);
            switch (choice) {
            case 0:
                optionsHouse_EraseMain();
                break;
            case 1:
                optionsHouse_JukeBoxMain();
                break;
            case 4:
                optionsHouse_ParrotMain();
                break;
            case 3:
                optionsHouse_SoundLeverMain();
                break;
            case 2:
                if (TownWinChoiceExec(0x44D, optionsHouse_MesWin) != 0) {
                    omSysExitReq = 1;
                    while (1) {
                        HuPrcVSleep();
                    }
                }
                break;
            }
            if (omSysExitReq != 1) {
                lastMes = -1;
                ShowBasicSprite(cursor);
            }
        }
        if ((button & 0x4000) && choice != 2) {
            PlaySound(0xF8);
            choice = 2;
        }
        if ((s16) HuWinStatGet(optionsHouse_MesWin) == 0) {
            // The parrot (flag 0x23) and the juke box (flag 0x22) have to be bought in the shop first.
            choiceMax = _CheckFlag(0x23) != 0 ? 4 : 3;
            if (button & 0x100) {
                PlaySound(0xF5);
                choice++;
                if (choice == 1 && _CheckFlag(0x22) == 0) {
                    choice++;
                }
                if (choice > choiceMax) {
                    choice = 0;
                }
            }
            if (button & 0x200) {
                choice--;
                if (choice == 1 && _CheckFlag(0x22) == 0) {
                    choice--;
                }
                if (choice < 0) {
                    choice = choiceMax;
                }
            }
        }
        if (lastMes != optionsHouse_MenuTbl[choice].mes) {
            townCameraPad = button;
            if (lastMes != -1) {
                PlaySound(0xF5);
            }
            optionsHouse_MesSet(optionsHouse_MenuTbl[choice].mes);
        }
        lastMes = optionsHouse_MenuTbl[choice].mes;
        optionsHouse_CameraSet(optionsHouse_MenuTbl[choice].cameraNo);
        Convert3DTo2D(0, &optionsHouse_CursorPosTbl[optionsHouse_MenuTbl[choice].cursorNo], &screen);
        SetBasicSpritePos(cursor, screen.x - 24.0f, screen.y);
        HuPrcVSleep();
    }
}

// Waits until the player leaves or erases the data, then fades out.
void optionsHouse_ExitWatch(omObjData* obj) {
    if ((omSysExitReq != 0) || (optionsHouse_EraseF != 0)) {
        WipeColorSet(0xFF, 0xFF, 0xFF);
        HuAudSeqFadeOut(0x1E);
        if (optionsHouse_EraseF != 0) {
            InitFadeOut(0, 0x28);
        } else {
            InitFadeOut(0, 4);
        }
        obj->func_ptr = &optionsHouse_ExitMain;
    }
}

// Leaves the overlay when the fade is done. After erasing the data it goes back two overlays.
void optionsHouse_ExitMain(void) {
    s16 backNum;

    if (WipeStatGet() == 0) {
        HuWinAllKill();
        if (optionsHouse_EraseF != 0) {
            MBSaveInitData();
            backNum = 2;
        } else {
            MBSaveGwCommonWrite();
            backNum = 1;
        }
        omOvlReturnEx(backNum);
    }
}

void optionsHouse_RoomObjInit(omObjData* obj) {
    obj->model[0] = ModelRead(0x90056, 0x2B9);
    obj->model[1] = ModelRead(0x90057, 0x2B9);
    obj->model[2] = ModelRead(0x90058, 0x2B9);

    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet((s16) obj->model[0], 0.0f, obj->trans.y, obj->trans.z);
    obj->func_ptr = &optionsHouse_ExitWatch;
}

void optionsHouse_RoomInit(void) {
    CRot.x = 0.0f;
    CRot.y = 180.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 180.0f;
    Center.z = 650.0f;

    optionsHouse_CameraSet(0);
    HmfLightDirSet(1, -10.0f, 69.0f, 69.0f);
    omAddObj(1, 4U, 0U, -1, optionsHouse_RoomObjInit);
}

// Creates the characters, the sound lever and the button for erasing.
void optionsHouse_ObjInit(void) {
    omObjData* obj;

    obj = omAddObj(1, 1U, 3U, -1, NULL);
    optionsHouse_EraserObj = obj;
    *obj->model = LoadFormFile(0x9005E, 0x2B9);
    Hu3DMotionAttrChange(*obj->model, 2, 2);
    obj->motion[0] = Hu3DModelMotionGet(*obj->model);
    obj->motion[1] = TownMotionRead(0x9005F);
    obj->motion[2] = TownMotionRead(0x90060);
    obj->trans.x = 0.0f;
    obj->trans.y = 80.0f;
    obj->trans.z = -323.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;

    obj = omAddObj(1, 1U, 2U, -1, NULL);
    optionsHouse_ParrotObj = obj;
    *obj->model = LoadFormFile(0x90061, 0x2B9);
    Hu3DMotionAttrChange(*obj->model, 2, 2);
    obj->motion[0] = Hu3DModelMotionGet(*obj->model);
    obj->motion[1] = TownMotionRead(0x90062);
    if (_CheckFlag(0x23) == 0) {
        Hu3DModelAttrChange(*obj->model, 4, 4);
    }
    obj->trans.x = -430.0f;
    obj->trans.y = 240.0f;
    obj->trans.z = -100.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;

    obj = omAddObj(1, 1U, 2U, -1, NULL);
    optionsHouse_SoundLeverObj = obj;
    *obj->model = LoadFormFile(0x9005C, 0x2B9);
    obj->motion[0] = Hu3DModelMotionGet(*obj->model);
    obj->motion[1] = TownMotionRead(0x9005D);
    if (_CheckFlag(FLAG_STEREO) != 0) {
        Hu3DMotionSet(*obj->model, obj->motion[0]);
    } else {
        Hu3DMotionSet(*obj->model, obj->motion[1]);
    }
    Hu3DMotionAttrChange(*obj->model, 0, 0);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;

    obj = omAddObj(1, 1U, 2U, -1, NULL);
    optionsHouse_EraseButtonObj = obj;
    *obj->model = LoadFormFile(0x9005A, 0x2B9);
    obj->motion[0] = Hu3DModelMotionGet(*obj->model);
    obj->motion[1] = TownMotionRead(0x9005B);
    Hu3DMotionSet(*obj->model, obj->motion[1]);
    Hu3DMotionAttrChange(*obj->model, 0, 0);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
}

// Erasing the saved data: two questions, then START erases and B cancels.
void optionsHouse_EraseMain(void) {
    TextWindow* win;
    s16 window;
    s32 button;

    optionsHouse_CameraSet(5);
    Hu3DMotionShiftSet(*optionsHouse_EraserObj->model, optionsHouse_EraserObj->motion[1], 0, 0xA, 0);
    optionsHouse_MesSet(0x450);
    HuPrcSleep(0x1E);
    Hu3DMotionShiftSet(*optionsHouse_EraserObj->model, *optionsHouse_EraserObj->motion, 0, 0xA, 2);

    while (HuWinStatGet(optionsHouse_MesWin) != 0) {
        HuPrcVSleep();
    }

    if (HuWinChoiceWait(optionsHouse_MesWin, 0, 0) != 1) {
        Hu3DMotionShiftSet(*optionsHouse_EraserObj->model, optionsHouse_EraserObj->motion[1], 0, 0xA, 0);
        optionsHouse_MesSet(0x451);
        HuPrcSleep(0x1E);
        Hu3DMotionShiftSet(*optionsHouse_EraserObj->model, *optionsHouse_EraserObj->motion, 0, 0xA, 2);

        while (HuWinStatGet(optionsHouse_MesWin) != 0) {
            HuPrcVSleep();
        }

    } else {
        Hu3DMotionShiftSet(*optionsHouse_EraserObj->model, optionsHouse_EraserObj->motion[2], 0, 0xA, 1);
        HuPrcSleep(5);
        Hu3DMotionSet(*optionsHouse_EraserObj->model, optionsHouse_EraserObj->motion[2]);
        TownMotionWait(*optionsHouse_EraserObj->model);
        HuPrcSleep(5);
        optionsHouse_CameraSet(0xA);
        HuPrcSleep(0x28);
        Hu3DMotionSet(*optionsHouse_EraseButtonObj->model, *optionsHouse_EraseButtonObj->motion);
        PlaySound(0x1E);
        omVibrate(0, 5, 0, 5);
        TownMotionWait(*optionsHouse_EraseButtonObj->model);
        window = HuWinCreate(0x39, 0x38, 0xCE, 0x5A, 0, 0);
        win = HuWinPtrGet(window);
        win->charTime = 0;
        win->speed = 0;
        LoadStringIntoWindow(window, 0x452, -1, -1);
        optionsHouse_MesSet(0x453);

        while (HuWinStatGet(optionsHouse_MesWin) != 0) {
            HuPrcVSleep();
        }

        if (HuWinChoiceWait(optionsHouse_MesWin, 0, 0) == 1) {
            HuWinKill(window);
            optionsHouse_MesSet(0x454);

            while (HuWinStatGet(optionsHouse_MesWin) != 0) {
                HuPrcVSleep();
            }

            while (!((button = MBSavePadGet()) & 0x4000)) {
                if (button & 0x1000) {
                    PlaySound(0x20);
                    optionsHouse_EraseF = 1;
                    while (TRUE) {
                        HuPrcVSleep();
                    }
                }
                HuPrcVSleep();
            }
            Hu3DMotionSet(*optionsHouse_EraseButtonObj->model, optionsHouse_EraseButtonObj->motion[1]);
            Hu3DMotionShiftSet(*optionsHouse_EraserObj->model, *optionsHouse_EraserObj->motion, 0, 0xA, 2);
        } else {
            HuWinKill(window);
            Hu3DMotionSet(*optionsHouse_EraseButtonObj->model, optionsHouse_EraseButtonObj->motion[1]);
            Hu3DMotionShiftSet(*optionsHouse_EraserObj->model, *optionsHouse_EraserObj->motion, 0, 0xA, 2);
        }
    }
}

typedef struct { char pad_00[0x40]; s32 unk_40; } Work_800F73B0;
extern u8 D_15396A0[];
extern u8 D_1778BC0[];
extern u8 D_1832AE0[];
extern u8 D_1BB8460[];
void HuSndSeRomSet(u8 (*arg0)[], s32 arg1, s32 arg2, s32 arg3);
void HuAudFXStopAll(void);

// Loads the sound bank a song needs. The game's own music is in bank 0.
void optionsHouse_SongSetLoad(s16 setNo, s16 voiceNum) {
    optionsHouse_SongSet = setNo;
    HuAudSeqStop();
    HuAudFXStopAll();
    HuPrcSleep(5);
    while (HuSndClose() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(1);
    ((Work_800F73B0 *) HuSndSettingsGet())->unk_40 = voiceNum + 20;
    if (optionsHouse_SongSet == 0) {
        HuSndSeRomSet(D_1832AE0, 0, 0, 0);
        HuSndMusRomSet((s32) D_15396A0, (s32) D_1778BC0, 0, 0, 0);
    } else {
        HuSndSeRomSet(D_1BB8460, 0, 0, 0);
        HuSndMusRomSet((s32) D_1778BC0, (s32) D_1832AE0, 0, 0, 0);
    }
    HuSndStart();
    if (_CheckFlag(FLAG_STEREO) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
}

// Stops the song with the sound of the juke box.
void optionsHouse_SongStop(void) {
    s32 se;

    optionsHouse_PlayNo = -1;
    HuAudSeqStop();

    if (optionsHouse_SongSet == 0) {
        se = PlaySound(0x23);
    } else {
        se = PlaySound(0xA3);
    }

    while (HuSndSeStateGet(se) != 0) {
        HuPrcVSleep();
    }
}

// Stops the song and plays another one.
void optionsHouse_SongPlay(s32 songNo) {
    s16 se;

    optionsHouse_SongStop();
    if (optionsHouse_SongSet == 0) {
        se = PlaySound(0x24);
    } else {
        se = PlaySound(0xA4);
    }
    while (HuSndSeStateGet(se) != 0) {
        HuPrcVSleep();
    }
    optionsHouse_SongSetLoad(optionsHouse_JukeBoxTbl[songNo].setNo, optionsHouse_JukeBoxTbl[songNo].voiceNum);
    PlayMusic(optionsHouse_JukeBoxTbl[songNo].musicNo);
    optionsHouse_PlayNo = songNo;
}

// The normal cursor sound is only in bank 0.
void optionsHouse_CursorSePlay(void) {
    if (optionsHouse_SongSet == 0) {
        PlaySound(0xF5);
    } else {
        PlaySound(0x21);
    }
}

s32 HuSndMusStateGet(void);
void TownMusVolFade(s8 arg0, u16 arg1);
u16 GWPlayNumGet(s16 index);

// Juke box: a list of songs, six on each page.
void optionsHouse_JukeBoxMain(void) {
    char text[20];
    s16 window;
    s32 lastColumn;
    TextWindow *win;
    omObjData *pointer;
    s32 i;
    s32 count;
    s32 row;
    s32 lastRow;
    s32 column;
    s32 maxRow;
    s32 button;

    lastRow = -1;
    for (i = 0; i < 6; i++) {
        if (GWPlayNumGet(i) != 0) {
            break;
        }
    }
    // The number of songs grows with the boards that have been played.
    count = 8;
    if (i != 6) {
        count = 37;
    }
    if (_CheckFlag(FLAG_MAGMA_CLEAR) != 0) {
        count = 41;
    }
    if (_CheckFlag(FLAG_ETERNAL_CLEAR) != 0) {
        count = 45;
    }
    maxRow = (count + 5) / 6 - 1;
    optionsHouse_CameraSet(6);
    row = 0;
    column = 0;
    lastColumn = 0;
    if (TownWinChoiceExec(0x459, optionsHouse_MesWin) == 0) {
        return;
    }
    TownMusVolFade(0x5A, 0x12);
    optionsHouse_CameraSet(7);
    HuWinKill(optionsHouse_MesWin);
    HuPrcSleep(40);
    window = HuWinCreate(0x70, 0x28, 0xB8, 0xA2, 0, 0);
    win = HuWinPtrGet(window);
    win->charTime = 0;
    win->speed = 0;
    win->spaceY = 0x10;
    SprAttrSet(win->sprGrp, 0, 0x8000);
    pointer = omAddObj(1, 1, 0, -1, NULL);
    pointer->model[0] = LoadFormFile(0x90059, 0x2B9);
    pointer->scale.x = pointer->scale.y = pointer->scale.z = 0.2f;
    pointer->rot.x = 0.0f;
    pointer->rot.y = 178.923f;
    pointer->rot.z = 60.3816f;
    while (1) {
        button = MBSavePadGet();
        if (button & 0x8000) {
            lastRow = -1;
            if (row * 6 + column < count) {
                optionsHouse_SongPlay(row * 6 + column);
            }
        }
        if (button & 0x4000) {
            break;
        }
        if (button & 0x400) {
            column++;
            if (column >= 6) {
                row++;
                column = 5;
                if (maxRow < row) {
                    row = maxRow;
                } else {
                    column = 0;
                }
            }
        }
        if (button & 0x800) {
            column--;
            if (column < 0) {
                row--;
                column = 5;
                if (row < 0) {
                    row = 0;
                    column = 0;
                }
            }
        }
        if (button & 0x100) {
            row++;
            if (maxRow < row) {
                row = maxRow;
            }
        }
        if (button & 0x200) {
            row--;
            if (row < 0) {
                row = 0;
            }
        }
        if (lastColumn != column) {
            optionsHouse_CursorSePlay();
        }
        lastColumn = column;
        if (lastRow != row) {
            if (lastRow != -1) {
                optionsHouse_CursorSePlay();
            }
            HuWinMesClear(window);
            sprintf(text, "\x08\x11\n\x08\x12\n\x08\x13\n\x08\x14\n\x08\x15\n\x08\x16");
            for (i = 0; i < 6; i++) {
                if (row * 6 + i < count) {
                    HuWinInsertMesSet(window, optionsHouse_JukeBoxTbl[row * 6 + i].nameMes, i);
                } else {
                    HuWinInsertMesSet(window, "", i);
                }
                if (row * 6 + i == optionsHouse_PlayNo) {
                    text[i * 3] = 7;
                }
            }
            LoadStringIntoWindow(window, text, -1, -1);
        }
        lastRow = row;
        pointer->trans.x = optionsHouse_PointerPosTbl[column].x;
        pointer->trans.y = optionsHouse_PointerPosTbl[column].y;
        pointer->trans.z = optionsHouse_PointerPosTbl[column].z;
        // The song is over: back to the music of the house.
        if (optionsHouse_PlayNo >= 0 && HuSndMusStateGet() == 0) {
            optionsHouse_SongStop();
            optionsHouse_SongSetLoad(0, 0);
            PlayMusic(5);
            HuAudSeqVolSet(0x5A);
        }
        HuPrcVSleep();
    }
    if (optionsHouse_PlayNo != -1) {
        optionsHouse_SongStop();
        optionsHouse_SongSetLoad(0, 0);
        PlayMusic(5);
    } else {
        TownMusVolFade(0x7F, 0x12);
    }
    HuWinKill(window);
    optionsHouse_MesWin = TownWinCreate();
    Hu3DModelKill(pointer->model[0]);
    omDelObj(pointer);
}

// Sound lever: A changes between stereo and mono.
void optionsHouse_SoundLeverMain(void) {
    s16 window;
    TextWindow *win;
    s32 lastMode = -1;
    s32 monoF;
    s32 button;

    optionsHouse_CameraSet(8);
    optionsHouse_MesSet((void *) 0x458);
    while (HuWinStatGet(optionsHouse_MesWin) != 0) {
        HuPrcVSleep();
    }
    window = HuWinCreate(79, 44, 162, 20, 0, 0);
    HuWinColorTblSet(window);
    win = HuWinPtrGet(window);
    win->charTime = 0;
    win->speed = 0;
    while (1) {
        button = MBSavePadGet();
        monoF = _CheckFlag(FLAG_STEREO) == 0;
        if (lastMode != monoF) {
            HuWinMesClear(window);
            HuWinInsertMesSet(window, (void *) (monoF + 0x456), 0);
            LoadStringIntoWindow(window, (void *) 0x455, -1, -1);
        }
        lastMode = monoF;
        if (button & 0x4000) {
            break;
        }
        if (button & 0x8000) {
            Hu3DMotionShiftSet(optionsHouse_SoundLeverObj->model[0], *(monoF ? &optionsHouse_SoundLeverObj->motion[0] : &optionsHouse_SoundLeverObj->motion[1]), 0, 40, 1);
            HuPrcSleep(20);
            Hu3DMotionSet(optionsHouse_SoundLeverObj->model[0], *(monoF ? &optionsHouse_SoundLeverObj->motion[0] : &optionsHouse_SoundLeverObj->motion[1]));
            HuPrcSleep(20);
            omVibrate(0, 5, 0, 5);
            TownMotionWait(optionsHouse_SoundLeverObj->model[0]);
            if (_CheckFlag(FLAG_STEREO) != 0) {
                ClearBoardFeatureFlag(FLAG_STEREO);
                HuSndMonoSet(1);
            } else {
                SetBoardFeatureFlag(FLAG_STEREO);
                HuSndMonoSet(0);
            }
            PlaySound(0x1B);
        }
        HuPrcVSleep();
    }
    PlaySound(0xF8);
    HuWinKill(window);
}

// Talking parrot: A plays a random voice.
void optionsHouse_ParrotMain(void) {
    s32 se;
    s32 button;

    optionsHouse_CameraSet(9);
    TownMusVolFade(0x5A, 0x12);
    optionsHouse_MesSet((void *) 0x45A);
    while (HuWinStatGet(optionsHouse_MesWin) != 0) {
        HuPrcVSleep();
    }
    while (1) {
        button = MBSavePadGet();
        if (button & 0x4000) {
            break;
        }
        if (button & 0x8000) {
            se = PlaySound(optionsHouse_ParrotSeTbl[(u8) (rand8() % 49)]);
            if ((s16) se != -1) {
                Hu3DMotionShiftSet(optionsHouse_ParrotObj->model[0], optionsHouse_ParrotObj->motion[1], 0, 10, 2);
                while (1) {
                    button = MBSavePadGet();
                    if (HuSndSeStateGet(se) == 0) {
                        break;
                    }
                    if (button & 0x4000) {
                        HuAudFXStopAll();
                        break;
                    }
                    HuPrcVSleep();
                }
                Hu3DMotionShiftSet(optionsHouse_ParrotObj->model[0], optionsHouse_ParrotObj->motion[0], 0, 10, 2);
            }
        }
        HuPrcVSleep();
    }
    HuAudFXStopAll();
    PlaySound(0xF8);
    TownMusVolFade(0x7F, 0x12);
}
