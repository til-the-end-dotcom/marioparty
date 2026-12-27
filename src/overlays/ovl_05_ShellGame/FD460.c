// Shell Game: the player, who gets dizzy before the choice, and the floor.
#include "common.h"
#include "ShellGame.h"

// Loads the player.
void shellGame_PlayerInit(omObjData *obj) {
    s16 winFiles[2];
    u16 winLoops[2];
    s16 loseFiles[2];
    u16 loseLoops[2];
    s32 file;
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
    shellGame_HitObj = NULL;
    shellGame_BounceSpeed = shellGame_BounceAngle = 0.0f;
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
    shellGame_PlayerNo = playerNo;
    shellGame_PadNo = GwPlayer[playerNo].port;
    shellGame_IsChosen = 0;
    if (GwPlayer[(u16) playerNo].flags & 1) {
        shellGame_IsCom = 1;
    } else {
        shellGame_IsCom = 0;
    }
    character = GwPlayer[(u16) playerNo].character;
    shellGame_Character = character;
    file = CharFileNoTbl[(u16) character].motionDir;
    MgShadowTypeSet(1);
    MgPlayerCreate(obj, file, 0x9E, playerNo, 0x699, 0x699);
    MgPhysicsInit();
    obj->func_ptr = shellGame_PlayerMain;
    ((PlayerWork *) obj->data)->hitFunc = (s32) shellGame_PlayerTouch;
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    obj->model[6] = LoadFormFile(0x1B, 0x68D);
    obj->model[5] = LoadFormFile(0x1C, 0x68D);
    obj->model[7] = LoadFormFile(0x1E, 0x68D);
    obj->model[8] = LoadFormFile(0x1D, 0x68D);
    MgPlayerMotionRegisterData(obj, 0, file, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, file | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, file | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, file | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, file | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 7, file | 6, 1, 0x22);
    MgPlayerMotionRegisterData(obj, 8, file | 9, 1, 0x1B);
    MgPlayerMotionRegisterData(obj, 0x11, file | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, file | 0x1C, 2, 0);
    MgPlayerMotionRegister(obj, 0x15, file | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 0x14, file | 0x5F, 0, 0);
    MgPlayerMotionRegister(obj, 4, file | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x20, file | 0x67, 0, 0);
    MgPlayerMotionRegister(obj, 0x21, file | 0x68, 2, 0);
    MgPlayerMotionRegister(obj, 0x22, file | 0x69, 2, 0);
    MgPlayerMotionRegister(obj, 0x23, file | 0x2F, 1, 4);
    kind = shellGame_RandGet(2);
    MgPlayerMotionRegister(obj, 0x24, file | winFiles[kind], 1, winLoops[kind]);
    kind = shellGame_RandGet(2);
    MgPlayerMotionRegister(obj, 0x25, file | loseFiles[kind], 1, loseLoops[kind]);
    MgObjTransSet((s32) obj, 0.0f, 0.0f, 200.0f);
    ((void (*)(omObjData *, f32, f32, f32)) MgObjRotSet)(obj, 0.0f, 180.0f, 0.0f);
    shellGame_PlayerWorkInit(obj->work[0]);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    mgPlayStat = 0;
}

// Runs the player every frame.
void shellGame_PlayerMain(omObjData *obj) {
    switch (shellGame_PlayerState) {
    case 3:
        if (shellGame_IsCom != 0) {
            ((void (*)()) shellGame_ComMain)(obj);
        }
        MgPlayerMain(obj);
        shellGame_PlayerHitCheck(obj);
        shellGame_PlayerTurn(obj);
        break;
    case 4:
    case 2:
        shellGame_PlayerFrontTurn(obj);
        shellGame_PlayerDemoMain(obj);
        MgPlayerMotionUpdate(obj);
        break;
    default:
        MgPlayerMain(obj);
        shellGame_PlayerTurn(obj);
        break;
    }
    if (shellGame_HitObj != NULL) {
        shellGame_PlayerBounce(obj);
    }
    shellGame_PlayerPullIn(obj);
    shellGame_PlayerLimit(obj);
    shellGame_PlayerPushOut(obj);
}

// Computer: goes to a shell and jumps. A better player chooses the right one more often.
void shellGame_ComMain(s32 playerObj) {
    omObjData *obj;
    f32 x;
    f32 z;
    f32 stickY;
    f32 angle;
    f32 dist;

    ContStkX[shellGame_PadNo] = 0;
    ContStkY[shellGame_PadNo] = 0;
    ContBtnTrg[shellGame_PadNo] = 0;
    ContBtn[shellGame_PadNo] = 0;
    if (shellGame_IsComChoiceNew != 0) {
        switch (shellGame_Rule.comLevel) {
        case 1:
            if (shellGame_RandGet(0x64) < 0x19) {
                shellGame_ComChoice = shellGame_RuleAnswer.answer;
            } else {
                shellGame_ComChoice = shellGame_RandGet(shellGame_Rule.koopaNum);
            }
            break;
        case 2:
            if (shellGame_RandGet(0x64) < 0x32) {
                shellGame_ComChoice = shellGame_RuleAnswer.answer;
            } else {
                shellGame_ComChoice = shellGame_RandGet(shellGame_Rule.koopaNum);
            }
            break;
        case 3:
            if (shellGame_RandGet(0x64) < 0x4B) {
                shellGame_ComChoice = shellGame_RuleAnswer.answer;
            } else {
                shellGame_ComChoice = shellGame_RandGet(shellGame_Rule.koopaNum);
            }
            break;
        case 4:
            if (shellGame_RandGet(0x64) < 0x63) {
                shellGame_ComChoice = shellGame_RuleAnswer.answer;
            } else {
                shellGame_ComChoice = shellGame_RandGet(shellGame_Rule.koopaNum);
            }
            break;
        default:
            if (shellGame_RandGet(0x64) < 0x32) {
                shellGame_ComChoice = shellGame_RuleAnswer.answer;
            } else {
                shellGame_ComChoice = shellGame_RandGet(shellGame_Rule.koopaNum);
            }
            break;
        }
        shellGame_IsComChoiceNew = 0;
        return;
    }
    obj = shellGame_KoopaObjs[shellGame_ComChoice];
    x = obj->trans.x;
    x -= ((omObjData *) playerObj)->trans.x;
    z = obj->trans.z;
    z -= ((omObjData *) playerObj)->trans.z;
    angle = shellGame_AngleGet(x, z);
    dist = sqrtf((x * x) + (z * z));
    x = sindf(angle) * 64.0f;
    stickY = -(cosdf(angle) * 64.0f);
    ContStkX[shellGame_PadNo] = x;
    ContStkY[shellGame_PadNo] = stickY;
    if (dist < 200.0) {
        ContBtnTrg[shellGame_PadNo] |= 0x8000;
        ContBtn[shellGame_PadNo] |= 0x8000;
    }
}

// Moves the player while nobody controls them: walks around, is turned until dizzy, shows the result.
void shellGame_PlayerDemoMain(omObjData *obj) {
    s32 *work;
    f32 angle;
    f32 speed;

    work = (s32 *) ((s32) &shellGame_PlayerWorks + obj->work[0] * 0x2C);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.0f, obj->trans.z);
    if (shellGame_RuleTurn.timer != 0) {
        obj->rot.y += shellGame_RuleTurn.speed;
        if (obj->rot.y > 360.0) {
            obj->rot.y -= 360.0;
        } else if (obj->rot.y < 0.0) {
            obj->rot.y += 360.0;
        }
        if (shellGame_RuleTurn.timer < 5) {
            shellGame_RuleTurn.speed *= 0.7;
        }
        ((f32 *) work)[3] = obj->rot.y;
        ((f32 *) work)[2] = obj->rot.y;
        work[6] = 0;
        angle = shellGame_AngleGet(obj->trans.x, obj->trans.z) + 180.0;
        if (angle > 360.0) {
            angle -= 360.0;
        }
        speed = sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z) / 5.0;
        obj->trans.x += sindf(angle) * speed;
        obj->trans.z += cosdf(angle) * speed;
        shellGame_RuleTurn.timer--;
        shellGame_PlayerMotionStart(obj, 0);
    } else if (shellGame_PlayerState == 2) {
        if (shellGame_WalkTimer++ >= 4) {
            shellGame_WalkAngle = shellGame_RandGet(360);
            shellGame_WalkAngle = shellGame_AngleGet(sindf(shellGame_WalkAngle) * 40.0 - obj->trans.x, cosdf(shellGame_WalkAngle) * 40.0 - obj->trans.z);
            shellGame_WalkSpeed = (f32) shellGame_RandGet(100) / 100.0;
            shellGame_WalkSpeed *= MgSpeedRun;
            shellGame_WalkTimer = 0;
        }
        obj->trans.x += sindf(shellGame_WalkAngle) * shellGame_WalkSpeed;
        obj->trans.z += cosdf(shellGame_WalkAngle) * shellGame_WalkSpeed;
        obj->rot.y += shellGame_AngleStepGet(shellGame_WalkAngle, obj->rot.y, 25.0f);
        shellGame_PlayerMotionStart(obj, 1);
    } else if (shellGame_PlayerState == 4) {
        if (shellGame_PlayerDemoKind == 0x29A) {
            obj->rot.y += shellGame_AngleStepGet(0.0f, obj->rot.y, 25.0f);
            if (obj->rot.y > 360.0) {
                obj->rot.y -= 360.0;
            } else if (obj->rot.y < 0.0) {
                obj->rot.y += 360.0;
            }
            ((f32 *) work)[2] = ((f32 *) work)[3] = obj->rot.y;
            shellGame_PlayerMotionStart(obj, 0x23);
            shellGame_DizzyMain(obj, 1);
        } else if (shellGame_PlayerDemoKind == 0x14D) {
            obj->rot.y += shellGame_AngleStepGet(0.0f, obj->rot.y, 25.0f);
            if (obj->rot.y > 360.0) {
                obj->rot.y -= 360.0;
            } else if (obj->rot.y < 0.0) {
                obj->rot.y += 360.0;
            }
            shellGame_PlayerMotionStart(obj, 0x25);
            shellGame_DizzyMain(obj, 0);
        } else if (shellGame_PlayerDemoKind == 0x309) {
            obj->rot.y += shellGame_AngleStepGet(0.0f, obj->rot.y, 25.0f);
            if (obj->rot.y > 360.0) {
                obj->rot.y -= 360.0;
            } else if (obj->rot.y < 0.0) {
                obj->rot.y += 360.0;
            }
            shellGame_PlayerMotionStart(obj, 0x24);
            shellGame_DizzyMain(obj, 0);
        } else {
            shellGame_PlayerMotionStart(obj, 0);
            shellGame_DizzyMain(obj, 0);
        }
    }
}

// Clears the data of the player.
void shellGame_PlayerWorkInit(u16 no) {
    if (!no) {
        *(s16 *) &shellGame_PlayerWorks = 0;
        D_800FFA12_ShellGame = 0;
        D_800FFA14_ShellGame = -1;
        shellGame_PlayerAngles->angle1 = 180.0f;
        shellGame_PlayerAngles->angle2 = 180.0f;
        shellGame_PlayerAngles->angle3 = 180.0f;
        shellGame_PlayerAngles->unk_0C = 0;
        shellGame_PlayerAngles->unk_10 = 0;
        shellGame_PlayerAngles->unk_14 = 0;
        shellGame_PlayerAngles->unk_18 = 0;
        shellGame_PlayerAngles->unk_20 = 0;
    }
}

// Starts a motion if it is not on already.
void shellGame_PlayerMotionStart(omObjData *obj, s16 motionNo) {
    if (shellGame_PlayerMotionNo != motionNo) {
        MgPlayerMotionSet(obj, motionNo);
    }
    shellGame_PlayerMotionNo = motionNo;
}

// Turns the player to the front.
void shellGame_PlayerFrontTurn(omObjData *obj) {
    PlayerWork *work;

    work = obj->data;
    work->angle += shellGame_AngleStepGet(0.0f, work->angle, 25.0f);
    if (work->angle > 360.0) {
        work->angle -= 360.0;
    } else if (work->angle < 0.0) {
        work->angle += 360.0;
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
}

// Turns the model of the player step by step to the direction of the player.
void shellGame_PlayerTurn(omObjData *obj) {
    shellGame_PlayerAngle = shellGame_AngleStepGet(((PlayerWork *) obj->data)->angle, shellGame_PlayerAngle, 25.0f) + shellGame_PlayerAngle;
    if (shellGame_PlayerAngle > 360.0) {
        shellGame_PlayerAngle -= 360.0;
    } else if (shellGame_PlayerAngle < 0.0) {
        shellGame_PlayerAngle += 360.0;
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, shellGame_PlayerAngle, 0.0f);
}

// The player has chosen a Koopa.
void shellGame_KoopaChoose(omObjData *obj) {
    u16 no;

    no = obj->work[0];
    if (no < shellGame_Rule.koopaNum) {
        shellGame_IsChoosing = 0;
        shellGame_Koopas[no].isOpen = 1;
        shellGame_Koopas[no].timer = 0;
        shellGame_IsChosen = 1;
        GMesTimerEnd();
        mgPlayStat = 0;
    }
}

// Checks if a punch, a kick or a ground pound reaches a Koopa.
void shellGame_PlayerHitCheck(omObjData *playerObj) {
    PlayerWork *work;
    f32 *other;
    omObjData *obj;
    f32 frame;
    f32 reach;
    f32 x;
    f32 z;
    f32 dist;
    f32 angle;
    f32 hitX;
    f32 hitZ;
    f64 diff;
    u16 i;

    work = playerObj->data;
    if ((work->actionFlags == 0x40) | (work->actionFlags == 0x100)) {
        frame = Hu3DMotionShiftTimeGet(playerObj->model[0]);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(playerObj->model[0]);
        }
        if ((frame >= 16.0f) & (frame <= 20.0f)) {
            reach = work->punchReach + work->radius;
            for (i = 0; i < MgObjNum; i++) {
                obj = MgObjs[i];
                other = obj->data;
                x = obj->trans.x - playerObj->trans.x;
                z = obj->trans.z - playerObj->trans.z;
                dist = sqrtf((x * x) + (z * z));
                angle = shellGame_AngleGet(x, z);
                if (dist < reach + other[0x12]) {
                    diff = shellGame_AngleStepGet(angle, work->angle, 31.0f);
                    if (diff >= -30.0) {
                        if (diff <= 30.0) {
                        if ((work->actionFlags == 0x100) && ((other[0xD] * 3.0f) < playerObj->trans.y)) {
                            return;
                        }
                        work->angle = work->angle;
                        work->speed = 0;
                        hitX = (sindf(angle) * dist) + playerObj->trans.x;
                        hitZ = (cosdf(angle) * dist) + playerObj->trans.z;
                        MgPlayerEffectPlay((s32) playerObj, 7, hitX, playerObj->trans.y + other[0xD], hitZ, cosdf(work->angle) * 60.0, sindf(work->angle) * 60.0);
                        PlaySound(0x1E6);
                        omVibrate(work->playerNo, 2, 3, 0xA);
                        shellGame_KoopaChoose(obj);
                        shellGame_HitObj = obj;
                        shellGame_BounceAngle = work->angle;
                        }
                    }
                }
            }
        }
    } else if (work->actionFlags == 0x200) {
        frame = Hu3DMotionShiftTimeGet(playerObj->model[0]);
        if (frame == -1.0f) {
            frame = Hu3DMotionTimeGet(playerObj->model[0]);
        }
        if ((frame >= 27.0f) && (playerObj->trans.y == 0.0f)) {
            shellGame_IsKoopaJumping = 1;
            shellGame_KoopaVelY = 40.0f;
        }
    }
}

// Pulls the player to the middle when the game ends during a jump.
void shellGame_PlayerPullIn(omObjData *obj) {
    f32 shellGame_AngleGet(f32, f32);
    f32 x;
    f32 angle;
    f32 dist;
    f32 z;

    if ((shellGame_IsChoosing == 0) && (mgPlayStat != 1) && (obj->trans.y != 0.0f)) {
        angle = shellGame_AngleGet(obj->trans.x, obj->trans.z);
        x = obj->trans.x;
        dist = sqrtf((x * x) + (obj->trans.z * obj->trans.z));
        if (dist >= 20.0) {
            obj->trans.x -= sindf(angle) * 20.0;
            z = obj->trans.z - (cosdf(angle) * 20.0);
        } else {
            obj->trans.x -= sindf(angle) * dist;
            z = obj->trans.z - (cosdf(angle) * dist);
        }
        obj->trans.z = z;
    }
}

// The player slides back from the Koopa that was hit.
void shellGame_PlayerBounce(omObjData *obj) {
    switch (shellGame_BounceStep) {
    case 0:
        shellGame_BounceStep++;
        shellGame_BounceSpeed = 20.0f;
        return;
    case 1:
        obj->trans.x -= sindf(shellGame_BounceAngle) * shellGame_BounceSpeed;
        obj->trans.z -= cosdf(shellGame_BounceAngle) * shellGame_BounceSpeed;
        shellGame_BounceSpeed -= 2.0;
        if (shellGame_BounceSpeed <= 0.0) {
            shellGame_BounceStep++;
        }
        return;
    }
}

// Loads the floor.
void shellGame_FloorInit(omObjData *obj) {
    FloorWork *work;

    obj->func_ptr = shellGame_FloorMain;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.z = 5.0f;
    obj->scale.y = 5.0f;
    obj->scale.x = 5.0f;
    obj->model[0] = ModelRead(0x170004, 0xDD);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 0;
    MgObjBoxSet(obj, 0.0f, -720.0f, -720.0f, 720.0f, 720.0f);
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
}

// The floor does not change.
void shellGame_FloorMain(void) {
}

// Keeps the player on the floor.
void shellGame_PlayerLimit(omObjData *obj) {
    f32 angle;
    f32 x;
    f32 shellGame_AngleGet(f32, f32);

    x = obj->trans.x;
    if (((x * x) + (obj->trans.z * obj->trans.z)) > 129600.0) {
        angle = shellGame_AngleGet(x, obj->trans.z);
        obj->trans.x = sindf(angle) * 360.0;
        obj->trans.z = cosdf(angle) * 360.0;
    }
    shellGame_PlayerAngles[obj->work[0]].unk_18 = 0;
}

// Called when the player touches a Koopa: jumping on the shell also chooses it.
s32 shellGame_PlayerTouch(omObjData *obj, omObjData *koopaObj) {
    PlayerWork *work;
    KoopaItem *koopaWork;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 angle;
    f32 x;
    f32 z;

    work = obj->data;
    if ((work->actionFlags & 0x200) || ((work->actionFlags & 0x20) && (((f32 *) work)[0xE] >= 0.0)) || ((work->actionFlags & 0x100) && (((f32 *) work)[0xE] >= 0.0))) {
        MgPlayerMotionSet(obj, 6);
        ((f32 *) work)[0xE] = -1.2f;
        work->angle = atan2df(obj->trans.x, obj->trans.z);
        work->speed = 0;
        MgPlayerEffectPlay((s32) obj, 7, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
        PlaySound(0x1E6);
        omVibrate(work->playerNo, 0xA, 0, 0xA);
        shellGame_KoopaChoose(koopaObj);
        shellGame_HitObj = koopaObj;
        shellGame_BounceAngle = work->angle;
        return 1;
    }
    if (shellGame_IsChosen != 0) {
        shellGame_TouchObj = koopaObj;
        return 1;
    }
    koopaWork = koopaObj->data;
    dx = koopaObj->trans.x - obj->trans.x;
    dz = koopaObj->trans.z - obj->trans.z;
    dist = sqrtf((dx * dx) + (dz * dz));
    angle = shellGame_AngleGet(dx, dz);
    work->angle = work->angle;
    work->speed = 0;
    x = (sindf(angle) * dist) + obj->trans.x;
    z = (cosdf(angle) * dist) + obj->trans.z;
    MgPlayerEffectPlay((s32) obj, 7, x, obj->trans.y + koopaWork->height, z, cosdf(work->angle) * 60.0, sindf(work->angle) * 60.0);
    PlaySound(0x1E6);
    omVibrate(work->playerNo, 2, 3, 0xA);
    shellGame_KoopaChoose(koopaObj);
    shellGame_HitObj = koopaObj;
    shellGame_BounceAngle = work->angle;
    shellGame_PlayerMotionStart(obj, 0x21);
    return 1;
}

typedef struct KoopaRadius {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 radius;
} KoopaRadius;

// Pushes the player out of a Koopa.
void shellGame_PlayerPushOut(omObjData *obj) {
    PlayerWork *work;
    f32 angle;
    f32 shellGame_AngleGet(f32, f32);
    KoopaRadius *work2;

    if (shellGame_TouchObj != NULL) {
        work = obj->data;
        work2 = shellGame_TouchObj->data;
        angle = shellGame_AngleGet(obj->trans.x - shellGame_TouchObj->trans.x, obj->trans.z - shellGame_TouchObj->trans.z);
        obj->trans.x = shellGame_TouchObj->trans.x + (sindf(angle) * (work->radius + work2->radius));
        obj->trans.z = shellGame_TouchObj->trans.z + (cosdf(angle) * (work->radius + work2->radius));
        shellGame_TouchObj = NULL;
    }
}
