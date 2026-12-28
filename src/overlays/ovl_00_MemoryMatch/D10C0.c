// Memory Match: the player and the floor.
#include "common.h"
#include "MemoryMatch.h"
#include "PR/os.h"
#include "PR/gu.h"

extern s16 memoryMatch_PlayerMotionNo;

// Loads the player.
void memoryMatch_PlayerInit(omObjData *obj) {
    s16 winFiles[2];
    u16 winLoops[2];
    s16 loseFiles[2];
    u16 loseLoops[2];
    PlayerPanel *work;
    s32 file;
    s32 face;
    s32 playerNo;
    s32 character;
    u16 kind;
    u16 i;

    winFiles[0] = 15;
    winFiles[1] = 56;
    winLoops[0] = 120;
    winLoops[1] = 120;
    loseFiles[0] = 16;
    loseFiles[1] = 60;
    loseLoops[0] = 120;
    loseLoops[1] = 120;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
    case 0:
        playerNo = 0;
        break;
    case 1:
        playerNo = 1;
        break;
    case 2:
        playerNo = 2;
        break;
    case 3:
        playerNo = 3;
        break;
    default:
        playerNo = 0;
        break;
    }
    memoryMatch_PlayerNo = playerNo;
    memoryMatch_PadNo = GwPlayer[playerNo].port;
    if (GwPlayer[(u16) playerNo].flags & 1) {
        memoryMatch_IsCom = 1;
    } else {
        memoryMatch_IsCom = 0;
    }
    character = GwPlayer[(u16) playerNo].character;
    memoryMatch_Character = character;
    file = CharFileNoTbl[(u16) character].motionDir;
    face = file | 0x1C;
    MgPhysicsInit();
    MgPlayerCreate(obj, file, 0x9E, playerNo, 0x699, 0x689);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[1]].mtx[0], 0.0f, 15.0f, 0.0f);
    obj->func_ptr = memoryMatch_PlayerMain;
    ((PlayerWork *) obj->data)->hitFunc = 0;
    Hu3DModelAttrChange(obj->model[1], 0x60, 0x20);
    Hu3DModelAttrChange(obj->model[1], 0x180, 0);
    obj->model[3] = LoadFormFile(0x19, 0x2BD);
    obj->model[4] = LoadFormFile(0x1A, 0x2BD);
    obj->model[6] = LoadFormFile(0x1B, 0x2BD);
    obj->model[5] = LoadFormFile(0x1C, 0x2BD);
    obj->model[7] = LoadFormFile(0x1E, 0x2BD);
    obj->model[8] = LoadFormFile(0x1D, 0x2BD);
    MgPlayerMotionRegisterData(obj, 0, file, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, file | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, file | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, file | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 8, file | 9, 1, 0x1B);
    MgPlayerMotionRegisterData(obj, 0x11, file | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, face, 0, 0);
    MgPlayerMotionRegister(obj, 0x15, file | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 0x14, file | 0x5F, 0, 0);
    MgPlayerMotionRegister(obj, 4, file | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x20, file | 0x67, 0, 0);
    MgPlayerMotionRegister(obj, 0x21, file | 0x68, 2, 0);
    MgPlayerMotionRegister(obj, 0x22, file | 0x69, 2, 0);
    MgPlayerMotionRegister(obj, 0x23, file | 0x2F, 1, 4);
    kind = memoryMatch_RandGet(2);
    MgPlayerMotionRegister(obj, 0x24, file | winFiles[kind], 1, winLoops[kind]);
    MgPlayerMotionRegister(obj, 0x25, face, 2, 0);
    kind = memoryMatch_RandGet(2);
    MgPlayerMotionRegister(obj, 0x26, file | loseFiles[kind], 1, loseLoops[kind]);
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = 144.0f;
    memoryMatch_PlayerWorkInit(obj->work[0]);
    work = &(&memoryMatch_PlayerWorks)[obj->work[0]];
    switch (GwPlayer[memoryMatch_PlayerNo].cpu_difficulty) {
    case 0:
        work->comMiss = 5;
        break;
    case 1:
        work->comMiss = 3;
        break;
    case 2:
        work->comMiss = 1;
        break;
    case 3:
        work->comMiss = 0;
        break;
    default:
        work->comMiss = 3;
        break;
    }
    MgPlayerHitFlagSet(obj, 0, 2);
    memoryMatch_DizzyTimer = 0;
    memoryMatch_LookTimer = 0;
    memoryMatch_LandTimer = 0;
    MgPlayerMotionSet(obj, 0);
}

// Runs the player every frame.
void memoryMatch_PlayerMain(omObjData *obj) {
    PlayerPanel *work;

    work = &(&memoryMatch_PlayerWorks)[obj->work[0]];
    if (memoryMatch_IsTimeUp != 0) {
        *(&ContBtnTrg[memoryMatch_PadNo]) &= 0x2000;
    }
    if (memoryMatch_GameState == 1) {
        if (memoryMatch_IsCom != 0) {
            memoryMatch_ComMain(obj);
        }
        if ((memoryMatch_DizzyTimer == 0) && (memoryMatch_LookTimer == 0)) {
            MgPlayerMain(obj);
        } else {
            memoryMatch_PlayerPanelMain(obj);
        }
        memoryMatch_PlayerHipDropCheck(obj);
        memoryMatch_PlayerTurn(obj);
    } else {
        memoryMatch_PlayerDemoMain(obj);
    }
    memoryMatch_PillarPushOut(obj);
    ((void (*)()) memoryMatch_PanelCloseCheck)(obj);
    memoryMatch_FloorHeightSet(obj);
    Hu3DModelRotSet(obj->model[1], work->tiltX, 0.0f, work->tiltZ);
    if ((work->tiltX != 0.0) || (work->tiltZ != 0.0)) {
        Hu3DModelPosSet(obj->model[1], obj->trans.x, work->height * 1.1, obj->trans.z);
    }
    if (work->tiltX >= 0.0) {
        HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[1]].mtx[0], 0.0f, 15.0f, 0.0f);
    } else {
        HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[1]].mtx[0], 0.0f, 0.0f, 0.0f);
    }
}

// Computer: goes to a panel, does a Hip Drop and remembers some of the pictures.
void memoryMatch_ComMain(omObjData *playerObj) {
    PlayerPanel *work;
    omObjData *obj;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 stickX;
    f32 angle;
    f32 stickY;
    s16 i;

    work = &(&memoryMatch_PlayerWorks)[playerObj->work[0]];
    ContBtnTrg[memoryMatch_PadNo] = 0;
    ContBtn[memoryMatch_PadNo] = 0;
    ContStkX[memoryMatch_PadNo] = 0;
    ContStkY[memoryMatch_PadNo] = 0;
    if (memoryMatch_ComPanel == 9) {
        for (i = 0; i < 9; i++) {
            if (memoryMatch_PanelObjs[i]->work[2] == 5) {
                memoryMatch_ComMemory[i] = -1;
            }
        }
        for (i = 0; i < 9; i++) {
            if (memoryMatch_ComPicture == memoryMatch_ComMemory[i] && memoryMatch_PanelObjs[i]->work[2] == 0) {
                break;
            }
        }
        if (i == 9 || memoryMatch_ComPicture == 0) {
            memoryMatch_ComPanel = memoryMatch_RandGet(9);
            for (i = 0; i < 9; i++) {
                if (memoryMatch_PanelObjs[memoryMatch_ComPanel]->work[2] == 0 && ((memoryMatch_ComMemory[memoryMatch_ComPanel] == 9) & (memoryMatch_ComMemory[memoryMatch_ComPanel] != 5))) {
                    break;
                }
                if (++memoryMatch_ComPanel >= 9) {
                    memoryMatch_ComPanel = 0;
                }
            }
            if (i == 9) {
                for (i = 0; i < 9; i++) {
                    if (memoryMatch_PanelObjs[i]->work[2] == 0 && ((memoryMatch_ComMemory[memoryMatch_ComPanel] != -1) & (memoryMatch_ComMemory[memoryMatch_ComPanel] != 5))) {
                        break;
                    }
                }
                if (i == 9) {
                    memoryMatch_ComPanel = 9;
                }
                return;
            }
        } else {
            memoryMatch_ComPanel = i;
        }
        memoryMatch_ComJumpDist = memoryMatch_RandGet(60) + 80.0;
        memoryMatch_ComJumpTime = memoryMatch_RandGet(3) + 3;
    } else {
        if ((memoryMatch_PanelObjs[memoryMatch_ComPanel]->work[2] == 1) | (memoryMatch_PanelObjs[memoryMatch_ComPanel]->work[2] == 5)) {
            memoryMatch_ComPanel = 9;
            return;
        }
        obj = memoryMatch_PanelObjs[memoryMatch_ComPanel];
        dx = obj->trans.x - playerObj->trans.x;
        dz = obj->trans.z - playerObj->trans.z;
        dist = sqrtf(dx * dx + dz * dz);
        angle = memoryMatch_AngleGet(dx, dz);
        stickX = sindf(angle) * 64.0f;
        stickY = -(cosdf(angle) * 64.0f);
        ContStkX[memoryMatch_PadNo] = stickX;
        ContStkY[memoryMatch_PadNo] = stickY;
        if (dist < memoryMatch_ComJumpDist) {
            if (memoryMatch_ComJumpTimer == 0) {
                if (memoryMatch_RandGet(20) + 1 < work->comMiss) {
                    memoryMatch_ComPanel = 9;
                    memoryMatch_ComPicture = 0;
                    return;
                }
                ContBtnTrg[memoryMatch_PadNo] |= 0x8000;
                ContBtn[memoryMatch_PadNo] |= 0x8000;
                memoryMatch_ComJumpTimer++;
            } else if (memoryMatch_ComJumpTimer < memoryMatch_ComJumpTime) {
                ContBtn[memoryMatch_PadNo] |= 0x8000;
                memoryMatch_ComJumpTimer++;
            } else if (memoryMatch_ComJumpTimer == memoryMatch_ComJumpTime) {
                ContBtnTrg[memoryMatch_PadNo] |= 0x2000;
                ContBtn[memoryMatch_PadNo] |= 0x2000;
                memoryMatch_ComJumpTimer++;
            } else if (memoryMatch_ComJumpTimer < memoryMatch_ComJumpTime + 3) {
                memoryMatch_ComJumpTimer++;
            } else {
                for (i = 0; i < 9; i++) {
                    if (memoryMatch_PanelObjs[i]->work[2] == 1) {
                        break;
                    }
                }
                if (i != 9 || obj->work[1] == 5) {
                    memoryMatch_ComMemory[memoryMatch_ComPanel] = obj->work[1];
                    memoryMatch_ComPicture = 0;
                } else if (memoryMatch_RandGet(100) > work->comMiss * 10) {
                    memoryMatch_ComMemory[memoryMatch_ComPanel] = memoryMatch_ComPicture = obj->work[1];
                }
                memoryMatch_ComPanel = 9;
                memoryMatch_ComJumpTimer = 0;
            }
        }
    }
}

// Moves the player while nobody controls them.
void memoryMatch_PlayerDemoMain(omObjData* obj) {
    if (((unkGlobalStruct_00*) obj->data)->unk_5C & 0x6324) {
        MgPlayerMain(obj);
        return;
    }
    memoryMatch_PlayerFrontTurn(obj);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    if (memoryMatch_GameState == 5) {
        if (memoryMatch_PanelsLeft < 8) {
            memoryMatch_PlayerMotionStart(obj, 0x24);
        } else {
            memoryMatch_PlayerMotionStart(obj, 0x26);
        }
    } else {
        MgPlayerMotionSet(obj, 0);
    }
    MgPlayerMotionUpdate(obj);
}

// The player looks at the panel: shakes the head, or is dizzy after Bowser.
void memoryMatch_PlayerPanelMain(omObjData *obj) {
    PlayerWork *work;
    s32 ofs;

    if (memoryMatch_LandTimer != 0) {
        ((void (*)(void)) MgPlayerMain)();
        memoryMatch_LandTimer--;
        return;
    }
    ofs = obj->work[0] * 0x1C;
    work = obj->data;
    obj->trans.y = *(f32 *) ((s32) &memoryMatch_PlayerWorkPanels[0].height + ofs);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    if (memoryMatch_DizzyTimer != 0) {
        if (memoryMatch_DizzyTimer == 0x2D) {
            memoryMatch_StarStart(obj->trans.x, obj->trans.y + 160.0, obj->trans.z);
            HuAudFXPlayPlayerChecked(0x15E, 0);
            omVibrate(work->playerNo, 2, 2, 0x14);
        } else if (memoryMatch_DizzyTimer < 2) {
            memoryMatch_LookTimer = 9;
            memoryMatch_PlayerMotionStart(obj, 0x25);
        } else {
            memoryMatch_PlayerMotionStart(obj, 0x23);
        }
        memoryMatch_DizzyTimer--;
    } else if (memoryMatch_LookTimer != 0) {
        if (memoryMatch_LookTimer < 2) {
            memoryMatch_PlayerMotionStart(obj, 0);
        } else {
            memoryMatch_PlayerMotionStart(obj, 0x25);
        }
        HuAudFXStopId(0x15E);
        memoryMatch_LookTimer--;
    }
    MgPlayerMotionUpdate(obj);
}

// Clears the data of the player.
void memoryMatch_PlayerWorkInit(u16 no) {
    if (!no) {
        s16 *work = (s16 *) &memoryMatch_PlayerWorks;

        memset(work, 0, 0x1C);
        *work = 0;
        D_800FE2CA_MemoryMatch = 0;
        memoryMatch_PlayerWorkPanels->panelNo = -1;
        memoryMatch_PlayerWorkPanels->height = 0.0f;
        memoryMatch_PlayerWorkPanels->tiltX = 0.0f;
        memoryMatch_PlayerWorkPanels->tiltZ = 0.0f;
        memoryMatch_PlayerWorkPanels->tiltHeight = 0.0f;
        memoryMatch_PlayerWorkPanels->comMiss = 0;
    }
}

// Starts a motion if it is not on already.
void memoryMatch_PlayerMotionStart(omObjData* obj, s16 motionNo) {
    if (memoryMatch_PlayerMotionNo != motionNo) {
        MgPlayerMotionSet(obj, motionNo);
    }
    memoryMatch_PlayerMotionNo = motionNo;
}

// Turns the player to the front.
void memoryMatch_PlayerFrontTurn(omObjData *obj) {
    PlayerWork *work;

    work = obj->data;
    work->angle += memoryMatch_AngleStep(0.0f, work->angle, 25.0f);
    if (work->angle > 360.0) {
        work->angle -= 360.0;
    } else if (work->angle < 0.0) {
        work->angle += 360.0;
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
}

// Turns the model of the player step by step to the direction of the player.
void memoryMatch_PlayerTurn(omObjData *obj) {
    memoryMatch_PlayerAngle += memoryMatch_AngleStep(((PlayerWork *) obj->data)->angle, memoryMatch_PlayerAngle, 25.0f);
    if (memoryMatch_PlayerAngle > 360.0) {
        memoryMatch_PlayerAngle -= 360.0;
    } else if (memoryMatch_PlayerAngle < 0.0) {
        memoryMatch_PlayerAngle += 360.0;
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, memoryMatch_PlayerAngle, 0.0f);
}

// Opens the panel when a Hip Drop lands on it.
void memoryMatch_PlayerHipDropCheck(omObjData *obj) {
    PlayerWork *work_p = obj->data;
    PlayerPanel *work;
    f32 frame;

    work = &(&memoryMatch_PlayerWorks)[obj->work[0]];
    if (work_p->actionFlags == 0x200) {
        frame = Hu3DMotionShiftTimeGet(obj->model[0]);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(obj->model[0]);
        }
        if ((frame >= 27.0f) && (obj->trans.y == work->height)) {
            if ((s16) memoryMatch_PanelOpen(work->panelNo) == 5) {
                memoryMatch_DizzyTimer = 0x2D;
            } else {
                memoryMatch_LookTimer = 0xA;
            }
            memoryMatch_LandTimer = 7;
        }
    }
}

// Loads the floor.
void memoryMatch_FloorInit(omObjData *obj) {
    FloorWork *work;

    obj->func_ptr = memoryMatch_FloorMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.z = 5.0f;
    obj->scale.y = 5.0f;
    obj->scale.x = 5.0f;
    obj->model[0] = ModelRead(0x12000E, 0xDD);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgObjBoxSet(*MgFloorObjs, 0.0f, -550.0f, -500.0f, 550.0f, 500.0f);
}

// The floor does not change.
void memoryMatch_FloorMain(void) {
}

// Sets the height of the floor under the player: the ground or the top of a panel.
void memoryMatch_FloorHeightSet(omObjData *obj) {
    PlayerPanel *work;

    memoryMatch_PlayerPanelCheck(obj);
    work = &(&memoryMatch_PlayerWorks)[obj->work[0]];
    if (work->height > 100.0) {
        work->height = 100.0f;
    } else if (work->height < 0.0) {
        work->height = 0.0f;
    }
    if (work->tiltX < -60.0) {
        work->tiltX = -60.0f;
    } else if (work->tiltX > 60.0) {
        work->tiltX = 60.0f;
    }
    if (work->tiltZ < -60.0) {
        work->tiltZ = -60.0f;
    } else if (work->tiltZ > 60.0) {
        work->tiltZ = 60.0f;
    }
    MgObjBoxSet(*MgFloorObjs, work->height, -550.0f, -500.0f, 550.0f, 500.0f);
}
