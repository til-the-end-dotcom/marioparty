// Windows on the board and their answers, moves and jumps, stars, sprite and effect slots, and the background of each board.

#include "common.h"
#include "game/board.h"
#include "game/sprite.h"
#include "game/effect.h"
#include "4E530.h"

extern omObjData* mbTweenObj[32];

void sMBOvlEventCall(s32 arg0);

extern MBMotionShift mbMotionEndShiftObjs[16];

void sMBMotionEndShiftMain(omObjData *obj);
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

typedef struct MBSprSlot {
    s16 group;
    s16 sprite;
} MBSprSlot;

void MBSprSlotInit(void);
extern MBSprSlot mbSprSlot[16];

void MBSprSlotKill(s32 slot);

s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);

void MBSprSlotPosSet(s32 index, s32 x, s16 y);

void MBSprSlotTPLvlSet(s32 index, u8 alpha);

void MBSprSlotScaleSet(s32 index, f32 x, f32 y);

void MBSprSlotAnmSpeedSet(s32 index, f32 speed);
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);

void MBSprSlotColorSet(s32 index, u8 r, u8 g, u8 b);

typedef struct MBTexAnimSlot {
    /* 0x00 */ void *data;
    /* 0x04 */ s16 motion;
} MBTexAnimSlot;

void MBTexAnimSlotInit(void);
extern MBTexAnimSlot mbTexAnimSlot[16];

void MBTexAnimSlotKill(s32 index);
void HmfAnimKill2(s16 player);

s32 MBTexAnimSlotCreate(s32 dataNum, s32 model, char *name);

void sMBCameraPosMoveMain(omObjData *obj);

s32 MBCameraPosMoveStart(Vec *from, Vec *to, f32 speed);

u32 MBMotionEndShiftSet(Object *model, s16 motion, s16 attr);

void MBWipeSprKill(void);

typedef struct MBEffSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ HuEffPool *work;
} MBEffSlot;

extern MBEffSlot mbEffSlot[16];

void sMBEffSlotMain(omObjData *obj);
void HuEffPoolUpdate(HuEffPool *pool);

s32 MBEffSlotCreate(s32 dataNum, s16 count);
HuEffPool *HuEffPoolCreate(s32 dataNum, s16 count);

void MBEffSlotStart(s32 index, f32 x, f32 y, f32 z, s16 mode);
s16 HuEffPoolStart(HuEffPool *pool, s16 camera, f32 x, f32 y, f32 z, s16 mode);

void MBEffSlotStartCamera(s32 index, s16 camera, f32 x, f32 y, f32 z, s16 mode);

void HuEffPoolScaleSet(HuEffPool *pool, f32 x, f32 y, f32 z);

void MBEffSlotKill(s32 index);
void HuEffPoolKill(HuEffPool *pool);

omObjData *MBTweenArcCreate(s32 target, Vec *pos, s32 time, Vec *rot);

void sMBTweenTurnMain(omObjData *obj);

void HuWinComKeyReset(void);
s8 HuSndMusVolGet(void);

extern f32 mbMusicPauseVol;
extern f32 mbMusicPauseVolStep;
extern s8 mbMusicPauseVolMax;

s16 MBWipeSprCreate(void);

void sMBTweenArcMain(omObjData *obj);

void MBTweenStoppedKill(void);

void omVibrate(s16 player, s16 duration, s16 off, s16 on);

f32 fsin(f32);

s32 mbWinComWait = 25;
s32 mbWinComWaitSetting = 25;

char *mbCharNameMesTbl[] = {
    "Mario",
    "Luigi",
    "Peach",
    "Yoshi",
    "Wario",
    "DK"
};

char *mbCharNameMes2Tbl[] = {
    "Mario ",
    "Luigi ",
    "Peach ",
    "Yoshi ",
    "Wario ",
    "DK    "
};

omObjData *mbFlagObj = NULL;
s32 mbFlagModel = -1;
s32 mbMovieSprFileTbl[] = { 0xA017C, 0xA017D, 0xA017E, 0xA017F, 0xA0180, 0xA0181, 0xA0182 };
s32 mbMovieSprSlot = -1;
s32 mbBoardBackTbl[] = { 2, 9, 20, 29, 41, 49, 58, 71, 71, 104, 71 };
s32 mbIslandBackTbl[] = { 90, 90, 91, 92, 93, 94, 95, 96, 97, 98, 89 };

// Opens an empty window that is w characters wide and h lines high.
// Mario Party 2: MBWinBlankCharCreate
s32 CreateTextWindow(s32 x, s32 y, s32 w, s32 h) {
    s32 win;

    win = HuWinCreate(x, y, ((w * 0xB) + 8), ((h * 0xE) + 6), 0, 0);
    HuWinBGTPLvlSet(win, 0xC8);
    HuWinColorTblSet(win);
    HuWinAttrChange(win, 0x40, 0x40);
    return win;
}

// Opens a window that turns and grows out of its middle.
// Mario Party 2: MBWinSpinOpen
void ShowTextWindow(s32 win) {
    s32 i;

    PlaySound(0x36);
    HuWinInputLockSet(win, 1);
    HuWinCenterPointSet(win, 0, 0);
    HuWinZRotSet(win, 180.0f);
    HuWinScaleSet(win, 0.0f, 0.0f);
    
    for (i = 0; i < 0xB5; i += 0x14) {
        HuPrcVSleep();
        HuWinZRotSet(win, 180.0f - i);
        HuWinScaleSet(win, i / 180.0f, i / 180.0f);        
    }
    
    HuWinInputLockSet(win, 0);
}

// Lets a window turn and shrink away, then removes it.
// Mario Party 2: MBWinSpinClose
void HideTextWindow(s32 win) {
    s32 i;

    PlaySound(0x37);
    
    for (i = 0xB4; i >= 0; i -= 0x14) {
        HuPrcVSleep();
        HuWinZRotSet(win, (0xB4 - i) * 2);
        HuWinScaleSet(win, i / 180.0f, i / 180.0f);
    }
    
    HuWinKill(win);
    HuPrcVSleep();
}

// Set how long the computer player looks at a message.
void MBWinComWaitSet(s32 speed) {
    mbWinComWaitSetting = speed;
    MBWinComWaitNextSet(speed);
}

// How long the computer waits before it answers a window.
s32 MBWinComWaitGet(void) {
    return mbWinComWaitSetting;
}

// Set the wait of the computer for the next window only.
void MBWinComWaitNextSet(s32 wait) {
    mbWinComWait = wait;
}

// Let one player (or the computer) answer a window.
void sMBWinInputExec(s32 winId, s32 playerNo) {
    s16 inputs[4];
    s32 hasCom = 0;
    u8 padBits[4] = { 1, 2, 4, 8 };
    s32 i;
    u8 port;

    for (i = 0; i < 4; i++) {
        if (i == playerNo) {
            if (GwPlayer[i].flags & 1) {
                hasCom = 1;
                port = GwPlayer[i].port;
                inputs[port] = -0x8000;
            } else {
                HuWinPadMaskSet(winId, padBits[GwPlayer[i].port]);
                port = GwPlayer[i].port;
                inputs[port] = -1;
            }
        } else {
            port = GwPlayer[i].port;
            inputs[port] = 0;
        }
    }
    if (hasCom != 0) {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], mbWinComWait);
        mbWinComWait = mbWinComWaitSetting;
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }
    while (HuWinStatGet(winId) != 0) {
        HuPrcVSleep();
    }
    HuWinComKeyReset();
}

// Waits until any human player answers a window.
// Mario Party 2: sMBWinAnyInputExec
void WaitForTextConfirmation(s32 winId) {
    s16 padInput[4];
    u8 padBit[4] = {1, 2, 4, 8};
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[i].flags & 1)) {
            break;
        }
    }
    if (i == 4) {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, mbWinComWait);
        mbWinComWait = mbWinComWaitSetting;
        while (HuWinStatGet(winId) != 0) {
            HuPrcVSleep();
        }
        HuWinComKeyReset();
    } else {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].flags & 1) {
                padInput[GwPlayer[i].port] = 0;
            } else {
                mask |= padBit[GwPlayer[i].port];
                padInput[GwPlayer[i].port] = -1;
            }
        }
        HuWinPadMaskSet(winId, mask);
        HuWinComKeyGet(padInput[0], padInput[1], padInput[2], padInput[3]);
        while (HuWinStatGet(winId) != 0) {
            HuPrcVSleep();
        }
    }
}

// Wait for the choice in a window.
void MBDlgWinChoiceWait(s32 winId) {
    HuWinPadMaskSet(winId, 0xF);
    HuWinComKeyGet(-1, -1, -1, -1);
    
    while ((HuWinStatGet(winId)) != 0) {
        HuPrcVSleep();
    }
}

// Empties the list of tween objects.
void MBTweenInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbTweenObj); i++) {
        mbTweenObj[i] = 0;
    }

}

// Deletes the tween objects that have stopped.
void MBTweenStoppedKill(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        omObjData *obj = mbTweenObj[i];

        if (obj == NULL) {
            continue;
        }
        if (obj->func_ptr == sMBTweenMoveMain || obj->func_ptr == sMBTweenArcMain || obj->func_ptr == sMBTweenTurnMain) {
            if (mbTweenObj[i]->stat & 4) {
                mbTweenObj[i]->data = NULL;
                omDelObj(mbTweenObj[i]);
            }
        }
    }
}

// Moves a model, or a player when there is no model, one step toward the target.
void sMBTweenMoveMain(omObjData* obj) {
    Object* playerObj;
    unkGlobalStruct_00* target;

    target = obj->data;
    obj->work[1]--;
    
    if (target == NULL) {
        if (obj->work[1] == 0) {
            GwPlayer[obj->work[0]].player_obj->coords.x = obj->trans.x;
            GwPlayer[obj->work[0]].player_obj->coords.y = obj->trans.y;
            GwPlayer[obj->work[0]].player_obj->coords.z = obj->trans.z;
            omDelObj(obj);
            return;
        }
        playerObj = GwPlayer[obj->work[0]].player_obj;
        playerObj->coords.x = playerObj->coords.x + obj->scale.x;
        playerObj = GwPlayer[obj->work[0]].player_obj;
        playerObj->coords.y = playerObj->coords.y + obj->scale.y;
        playerObj = GwPlayer[obj->work[0]].player_obj;
        playerObj->coords.z = playerObj->coords.z + obj->scale.z;
        return;
    }
    
    if (obj->work[1] == 0) {
        target->unk_0C = obj->trans.x;
        target->unk_10 = obj->trans.y;
        target->unk_14 = obj->trans.z;
        obj->data = NULL;
        omDelObj(obj);
        return;
    }
    
    target->unk_0C += obj->scale.x;
    target->unk_10 += obj->scale.y;
    target->unk_14 += obj->scale.z;
}

// Starts a straight move to a position that takes the given number of frames.
omObjData* MBTweenMoveCreate(s32 player, Vec3f* pos, s32 time, void* target) { //fix target type later
    omObjData* obj;
    s32 i;
    target = (Object*)target;

    obj = omAddObj(0x1000, 0, 0, -1, &sMBTweenMoveMain);
    obj->work[0] = player;
    obj->work[1] = time;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    if (target == NULL) {
        obj->scale.x = (pos->x - GwPlayer[player].player_obj->coords.x) / time;
        obj->scale.y = (pos->y - GwPlayer[player].player_obj->coords.y) / time;
        obj->scale.z = (pos->z - GwPlayer[player].player_obj->coords.z) / time;
    } else {
        obj->scale.x = (pos->x - ((unkGlobalStruct_00*)target)->unk_0C) / time;
        obj->scale.y = (pos->y - ((unkGlobalStruct_00*)target)->unk_10) / time;
        obj->scale.z = (pos->z - ((unkGlobalStruct_00*)target)->unk_14) / time;
    }
    
    obj->data = (unkGlobalStruct_00* )target;

    for (i = 0; i < ARRAY_COUNT(mbTweenObj); i++) {
        if (mbTweenObj[i] == NULL) {
            mbTweenObj[i] = obj;
            return obj;
            break;
        }
    }
    return obj;
}

// Moves a model or a player one step along a curve.
void sMBTweenArcMain(omObjData* obj) { //matches, needs rodata support
    f32 arcX;
    f32 arcY;
    f32 endArcX;
    f32 endArcY;
    f32 arcZ;
    Object* target;
    Object* playerObj;
    Object *new_var;

    target = (Object*)obj->data;
    obj->work[1]--;
    
    if (target == NULL) {
        if (obj->work[1] == 0) {
            GwPlayer[obj->work[0]].player_obj->coords.x = obj->trans.x;
            GwPlayer[obj->work[0]].player_obj->coords.y = obj->trans.y;
            GwPlayer[obj->work[0]].player_obj->coords.z = obj->trans.z;
            omDelObj(obj);
            return;
        }
        
        GwPlayer[obj->work[0]].player_obj->coords.x = GwPlayer[obj->work[0]].player_obj->coords.x + obj->scale.x;
        GwPlayer[obj->work[0]].player_obj->coords.y = GwPlayer[obj->work[0]].player_obj->coords.y + obj->scale.y;
        GwPlayer[obj->work[0]].player_obj->coords.z = GwPlayer[obj->work[0]].player_obj->coords.z + obj->scale.z;   
        new_var = GwPlayer[obj->work[0]].player_obj;
        playerObj = new_var;
        arcX = fsin(obj->work[1] * 180.0f / obj->work[2] * (M_PI/180)) * obj->rot.x;
        playerObj->coords.x += arcX - (fsin((obj->work[1] + 1) * 180.0f / obj->work[2] * (M_PI/180)) * obj->rot.x);
        playerObj = GwPlayer[obj->work[0]].player_obj;
        arcY = fsin(obj->work[1] * 180.0f / obj->work[2] * (M_PI/180)) * obj->rot.y;
        playerObj->coords.y += arcY - (fsin((obj->work[1] + 1) * 180.0f / obj->work[2] * (M_PI/180)) * obj->rot.y);
        target = GwPlayer[obj->work[0]].player_obj;
        arcZ = fsin(obj->work[1] * 180.0f / obj->work[2] * (M_PI/180))* obj->rot.z;
        arcZ = arcZ - (fsin(( (((obj->work[1] + 1) * 180.0f) / obj->work[2]) * (M_PI/180))) * obj->rot.z);
        arcZ += target->coords.z;
        target->coords.z = arcZ;
    } else if (obj->work[1] == 0) {
        target->coords.x = obj->trans.x;
        target->coords.y = obj->trans.y;
        target->coords.z = obj->trans.z;
        obj->data = NULL;
        omDelObj(obj);
        return;
    } else {
        target->coords.x += obj->scale.x;
        target->coords.y += obj->scale.y;
        target->coords.z += obj->scale.z;

        endArcX = fsin(obj->work[1] * 180.0f / obj->work[2] * (M_PI/180))* obj->rot.x;
        target->coords.x += endArcX - (fsin(( (((obj->work[1] + 1) * 180.0f) / obj->work[2]) * (M_PI/180))) * obj->rot.x);
        endArcY = fsin(obj->work[1] * 180.0f / obj->work[2] * (M_PI/180))* obj->rot.y;
        target->coords.y += endArcY - (fsin(( (((obj->work[1] + 1) * 180.0f) / obj->work[2]) * (M_PI/180))) * obj->rot.y);
        arcZ = fsin(obj->work[1] * 180.0f / obj->work[2] * (M_PI/180))* obj->rot.z;
        arcZ = arcZ - (fsin(( (((obj->work[1] + 1) * 180.0f) / obj->work[2]) * (M_PI/180))) * obj->rot.z);
        arcZ += target->coords.z;
        target->coords.z = arcZ;
    }
}

// Starts a curved move of a player (number 0 or more) or a model.
omObjData *MBTweenArcCreate(s32 target, Vec *pos, s32 time, Vec *rot) {
    s32 player = -1;
    omObjData *obj = omAddObj(0x1000, 0, 0, -1, sMBTweenArcMain);
    s32 i;

    if (target >= 0) {
        player = target;
        target = 0;
        obj->work[0] = player;
    }
    obj->work[1] = time;
    obj->work[2] = time;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    if (target == 0) {
        obj->scale.x = (pos->x - GwPlayer[player].player_obj->coords.x) / time;
        obj->scale.y = (pos->y - GwPlayer[player].player_obj->coords.y) / time;
        obj->scale.z = (pos->z - GwPlayer[player].player_obj->coords.z) / time;
    } else {
        obj->scale.x = (pos->x - ((Object *)target)->coords.x) / time;
        obj->scale.y = (pos->y - ((Object *)target)->coords.y) / time;
        obj->scale.z = (pos->z - ((Object *)target)->coords.z) / time;
    }
    obj->rot.x = rot->x;
    obj->rot.y = rot->y;
    obj->rot.z = rot->z;
    obj->data = (void *)target;
    for (i = 0; i < 32; i++) {
        if (mbTweenObj[i] == NULL) {
            mbTweenObj[i] = obj;
            break;
        }
    }
    return obj;
}

// Turns a model or a player one step toward the final direction.
void sMBTweenTurnMain(omObjData *obj) {
    Object *target = obj->data;

    obj->work[1]--;
    if (target == NULL) {
        if (obj->work[1] == 0) {
            GwPlayer[obj->work[0]].player_obj->rot.x = obj->rot.x;
            GwPlayer[obj->work[0]].player_obj->rot.y = obj->rot.y;
            GwPlayer[obj->work[0]].player_obj->rot.z = obj->rot.z;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
        GwPlayer[obj->work[0]].player_obj->rot.x = sinf(obj->scale.y * (M_PI / 180.0));
        GwPlayer[obj->work[0]].player_obj->rot.y = 0.0f;
        GwPlayer[obj->work[0]].player_obj->rot.z = cosf(obj->scale.y * (M_PI / 180.0));
    } else {
        if (obj->work[1] == 0) {
            target->rot.x = obj->rot.x;
            target->rot.y = obj->rot.y;
            target->rot.z = obj->rot.z;
            obj->data = NULL;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
        target->rot.x = sinf(obj->scale.y * (M_PI / 180.0));
        target->rot.y = 0.0f;
        target->rot.z = cosf(obj->scale.y * (M_PI / 180.0));
    }
}

// Starts turning a model or a player toward a point, the shorter way round.
omObjData *MBTweenTurnCreate(s32 player, Vec *target, s32 time, Object *model) {
    Vec dir;
    omObjData *obj;
    f32 start;
    f32 end;
    s32 i;

    if (model == NULL) {
        MBVecDirGet(&GwPlayer[player].player_obj->coords, target, &dir);
    } else {
        MBVecDirGet(&model->coords, target, &dir);
    }
    obj = omAddObj(0x1000, 0, 0, -1, sMBTweenTurnMain);
    obj->work[0] = player;
    obj->work[1] = time;
    obj->rot.x = dir.x;
    obj->rot.y = dir.y;
    obj->rot.z = dir.z;
    if (model == NULL) {
        start = MBVecAngleGet(&GwPlayer[player].player_obj->rot);
        end = MBVecAngleGet(&dir);
        if (end < start) {
            if (start - end >= 180.0f) {
                end += 360.0f;
            }
        } else if (end - start >= 180.0f) {
            start += 360.0f;
        }
    } else {
        start = MBVecAngleGet(&model->rot);
        end = MBVecAngleGet(&dir);
        if (end < start) {
            if (start - end >= 180.0f) {
                end += 360.0f;
            }
        } else if (end - start >= 180.0f) {
            start += 360.0f;
        }
    }
    obj->scale.y = start;
    obj->scale.x = (end - start) / time;
    obj->data = model;
    for (i = 0; i < 32; i++) {
        if (mbTweenObj[i] == NULL) {
            mbTweenObj[i] = obj;
            break;
        }
    }
    return obj;
}

// Set the speed upwards and the gravity of a model, for a jump.
void MBModelVelYZSet(Object* object, f32 velY, f32 gravity) {
    object->velY = velY;
    object->gravity = gravity;
}

// 1 while the jump is going on.
s32 MBModelJumpCheck(Object* obj) {
    if (!(obj->gravity != 0.0f)) {
        return 0;
    } else {
        return 1;
    }
}

// Wait for the jump to end.
void MBModelJumpWait(Object* obj) {
    while (MBModelJumpCheck(obj) != 0) {
        HuPrcVSleep();
    }
}

// Lets a flag wave by blending between its two shapes.
void sMBFlagMain(omObjData* obj) {

    Hu3DModelObjVtxBlendEx(obj->mdlcnt, obj->mtncnt, (fsin((obj->trans.x * (M_PI/180))) / 2.0f) + 0.5f, (u8*)"030-hata1", (u8*)"hata2", 0);
    obj->trans.x += 20.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
}

// Let the flag of this model wave.
void MBFlagCreate(s32 modelId) {
    omObjData* obj;

    mbFlagModel = LoadFormFile(0xA0076, 0x2AD);
    Hu3DModelVtxBufferCopy(modelId);
    obj = omAddObj(0x1000, 0, 0, -1, &sMBFlagMain);
    mbFlagObj = obj;
    obj->trans.x = 0.0f;
    obj->mdlcnt = modelId;
    obj->mtncnt = mbFlagModel;
    omSetStatBit(obj, 0xA0);
}

// Stops the waving of the flag. The name is wrong: it has nothing to do with the camera.
void MBCameraProcKill(void) {
    if (mbFlagObj != NULL) {
        omDelObj(mbFlagObj);
        mbFlagObj = NULL;
    }
    if (mbFlagModel != -1) {
        Hu3DModelKill(mbFlagModel);
        mbFlagModel = -1;
    }
}

// Makes the model of a star.
s32 MBStarModelCreate(void) {
    return LoadFormFile(0xA0089, 0x2B9);
}

// Makes the star model of file 0x1F0001.
s32 MBStarModelBigCreate(void) {
    return LoadFormFile(0x1F0001, 0x2B9);
}

// Called before an event overlay ends. Does nothing.
void MBEventEnd(void) {
}

// Go back to the board from an event overlay, with this event.
void MBEventReturnCall(s32 ovlId, s16 event) {
    sMBOvlEventCall(event);
}

// Empties the list of waiting motion changes. Nothing calls it.
void MBMotionEndShiftInit(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        mbMotionEndShiftObjs[i].object = NULL;
        mbMotionEndShiftObjs[i].obj = NULL;
    }
}

// Cancels every waiting motion change. Nothing calls it.
void MBMotionEndShiftClose(void) {
    MBMotionShift *follow;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMotionEndShiftObjs); i++) {
        follow = &mbMotionEndShiftObjs[i];
        if (follow->obj != NULL) {
            omDelObj(follow->obj);
            follow->obj = NULL;
        }
    }
}

// When the current motion ends, blend to the stored next motion.
void sMBMotionEndShiftMain(omObjData *obj) {
    MBMotionShift *entry = &mbMotionEndShiftObjs[obj->work[0]];

    if (Hu3DMotionTimeGet(entry->object->omObj1->model[0]) == Hu3DModelMotionMaxTimeGet(entry->object->omObj1->model[0])) {
        MBMotionShiftSet(entry->object, entry->motionNo, 0, 10, entry->attr);
        entry->object = NULL;
        entry->obj = NULL;
        omDelObj(obj);
    }
}

// Queue a motion to blend into when the current one ends. Returns the slot, or -1.
u32 MBMotionEndShiftSet(Object *model, s16 motion, s16 attr) {
    omObjData *obj;
    MBMotionShift *follow;
    s32 i;
    s32 ret;

    for (i = 0; i < ARRAY_COUNT(mbMotionEndShiftObjs); i++) {
        follow = &mbMotionEndShiftObjs[i];
        if (follow->obj == NULL) {
            break;
        }
    }

    if (i != ARRAY_COUNT(mbMotionEndShiftObjs)) {
        obj = omAddObj(0x2000, 0, 0, -1, sMBMotionEndShiftMain);
        follow->obj = obj;
        obj->work[0] = i;
        follow->object = model;
        follow->motionNo = motion;
        follow->attr = attr;
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}

// Blends to a motion in a fixed time. Nothing calls it.
void MBMotionShiftSetQuick(Object *obj, s16 motion, s32 attr) {
    MBMotionShiftSet(obj, motion, 0, 10, attr & 0xFFFF);
}

// Wait for a model's motion to reach its end.
void MBModelMotionWait(Object *obj) {
    while (!(MBMotionCheck(obj) & 1)) {
        HuPrcVSleep();
    }
}

// Marks the sprite slots of the board as free.
void MBSprSlotInit(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        mbSprSlot[i].group = -1;
        mbSprSlot[i].sprite = -1;
    }
}

// Removes the sprite of a slot.
void MBSprSlotKill(s32 index) {
    MBSprSlot *entry = &mbSprSlot[index];

    if (entry->group != -1) {
        SprKill(entry->group);
        entry->group = -1;
    }
    if (entry->sprite != -1) {
        SprAnimKill(entry->sprite);
        entry->sprite = -1;
    }
}

// Removes the sprites of every slot.
void MBSprSlotKillAll(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        MBSprSlotKill(i);
    }
}

// Shows a picture as a sprite and returns its slot.
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y) {
    MBSprSlot *entry;
    void *data;
    s32 i;
    s32 ret;

    for (i = 0; i < 16; i++) {
        entry = &mbSprSlot[i];
        if (entry->group == -1) {
            break;
        }
    }
    if (i != 16) {
        entry->group = SprCreate(1, 5);
        data = DataRead(dataNum);
        entry->sprite = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(entry->group, 0, entry->sprite, 0);
        HuSprAnmModeSet(entry->group, 0, HUSPR_ANM_FRAMES);
        SprPrioSet(entry->group, 0, prio);
        SprAttrSet(entry->group, 0, HUSPR_ATTR_XLU);
        SprPosSet(entry->group, 0, x, y);
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}

// Moves the sprite of a slot.
void MBSprSlotPosSet(s32 index, s32 x, s16 y) {
    SprPosSet(mbSprSlot[index].group, 0, x, y);
}

// Sets how solid the sprite of a slot is.
void MBSprSlotTPLvlSet(s32 index, u8 alpha) {
    HuSprAlphaSet(mbSprSlot[index].group, 0, alpha);
}

// Sets the size of the sprite of a slot.
void MBSprSlotScaleSet(s32 index, f32 x, f32 y) {
    SprScaleSet(mbSprSlot[index].group, 0, x, y);
}

// Set attribute bits of the sprite in a slot.
void MBSprSlotAttrSet(s32 index, s32 attr) {
    SprAttrSet(mbSprSlot[index].group, 0, attr);
}

// Clear attribute bits of the sprite in a slot.
void MBSprSlotAttrReset(s32 index, s32 attr) {
    SprAttrReset(mbSprSlot[index].group, 0, attr);
}

// Sets the animation speed of the sprite of a slot.
void MBSprSlotAnmSpeedSet(s32 index, f32 speed) {
    HuSprAnmSpeedSet(mbSprSlot[index].group, 0, speed);
}

// Sets the color of the sprite of a slot.
void MBSprSlotColorSet(s32 index, u8 r, u8 g, u8 b) {
    HuSprColorSet(mbSprSlot[index].group, 0, r, g, b);
}

// Marks the effect slots of the board as free.
void MBEffSlotInit(void) {
    s32 i;

    HmfSprInit(32);
    for (i = 0; i < 16; i++) {
        mbEffSlot[i].work = NULL;
        mbEffSlot[i].obj = NULL;
    }
}

// Runs the particles of a slot.
void sMBEffSlotMain(omObjData *obj) {
    HuEffPoolUpdate(mbEffSlot[obj->work[0]].work);
}

// Creates a pool of effects and returns its slot, or -1.
s32 MBEffSlotCreate(s32 dataNum, s16 count) {
    MBEffSlot *slot;
    s32 i;

    for (i = 0; i < 16; i++) {
        slot = &mbEffSlot[i];
        if (slot->work == NULL) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
        slot->work = HuEffPoolCreate(dataNum, count);
        slot->obj = omAddObj(0x3000, 0, 0, -1, sMBEffSlotMain);
        slot->obj->work[0] = i;
    return i;
}

// Starts an effect of a slot at a position.
void MBEffSlotStart(s32 index, f32 x, f32 y, f32 z, s16 mode) {
    HuEffPoolStart(mbEffSlot[index].work, 0, x, y, z, mode);
}

// Starts an effect of a slot that only one camera shows.
void MBEffSlotStartCamera(s32 index, s16 camera, f32 x, f32 y, f32 z, s16 mode) {
    HuEffPoolStart(mbEffSlot[index].work, camera, x, y, z, mode);
}

// Sets the size of the effects of a slot.
void MBEffSlotScaleSet(s32 index, f32 x, f32 y, f32 z) {
    HuEffPoolScaleSet(mbEffSlot[index].work, x, y, z);
}

// Removes the effects of a slot.
void MBEffSlotKill(s32 index) {
    MBEffSlot *slot = &mbEffSlot[index];

    if (slot->work != NULL) {
        HuEffPoolKill(slot->work);
        slot->work = NULL;
    }
    if (slot->obj != NULL) {
        omDelObj(slot->obj);
        slot->obj = NULL;
    }
}

// Marks the slots for animated textures as free.
void MBTexAnimSlotInit(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        mbTexAnimSlot[i].data = NULL;
        mbTexAnimSlot[i].motion = -1;
    }
}

// Removes the animated texture of a slot.
void MBTexAnimSlotKill(s32 index) {
    MBTexAnimSlot *slot = &mbTexAnimSlot[index];

    if (slot->motion != -1) {
        HmfAnimKill2(slot->motion);
        slot->motion = -1;
    }
    if (slot->data != NULL) {
        DataClose(slot->data);
        slot->data = NULL;
    }
}

// Remove the texture animations of all slots.
void MBTexAnimSlotKillAll(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        MBTexAnimSlotKill(i);
    }
}

// Replaces the named texture of a model with an animated one and returns the slot, or -1.
s32 MBTexAnimSlotCreate(s32 dataNum, s32 model, char *name) {
    MBTexAnimSlot *slot;
    s32 i;

    for (i = 0; i < 16; i++) {
        slot = &mbTexAnimSlot[i];
        if (slot->data == NULL) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
    slot->data = DataRead(dataNum);
    slot->motion = HmfAnimCreate(HmfModelData[model].hmf, slot->data, 0, name);
    Hu3DModelRemakeStatic(model);
    return i;
}

// Object function: moves the view one step.
void sMBCameraPosMoveMain(omObjData *obj) {
    Vec pos;

    if (obj->mdlcnt == 0) {
        obj->trans.x = obj->rot.x;
        obj->trans.y = obj->rot.y;
        obj->trans.z = obj->rot.z;
    } else {
        obj->trans.x += obj->scale.x;
        obj->trans.y += obj->scale.y;
        obj->trans.z += obj->scale.z;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    MBCameraPos3DSet(&pos);
    if (obj->mdlcnt == 0) {
        omDelObj(obj);
    }
    obj->mdlcnt--;
}

// Starts to move the view from one point to another. Returns the number of frames.
s32 MBCameraPosMoveStart(Vec *from, Vec *to, f32 speed) {
    omObjData *obj;
    Vec dir;
    Vec step;
    f32 angle;
    f32 time;
    s32 frames;

    dir.x = to->x - from->x;
    dir.y = to->y - from->y;
    dir.z = to->z - from->z;
    angle = MBVecAngleGet(&dir) * (M_PI / 180.0);
    step.x = sinf(angle) * speed;
    step.y = 0.0f;
    step.z = cosf(angle) * speed;
    time = dir.x / step.x;
    obj = omAddObj(0x5000, 0, 0, -1, sMBCameraPosMoveMain);
    obj->trans.x = from->x;
    obj->trans.y = from->y;
    obj->trans.z = from->z;
    obj->scale.x = step.x;
    obj->scale.y = step.y;
    obj->scale.z = step.z;
    obj->rot.x = to->x;
    obj->rot.y = to->y;
    obj->rot.z = to->z;
    frames = time;
    obj->mdlcnt = frames;
    return frames;
}

// Start a camera move at speed 30. Returns how many frames it takes.
s32 MBCameraPosMoveFast(Vec *from, Vec *to) {
    return MBCameraPosMoveStart(from, to, 30.0f);
}

// Rank of a player: the number of players with more stars and coins.
s32 MBPlayerRankGet(s32 playerNo) {
    s32 score[4];
    s32 rank;
    s32 i;

    for (i = 0; i < 4; i++) {
        score[i] = GwPlayer[i].stars * 1000 + GwPlayer[i].coins;
    }
    for (i = 0, rank = 0; i < 4; i++) {
        if (i != playerNo) {
            rank += score[playerNo] < score[i];
        }
    }
    return rank;
}

// Stars and coins of a player as one number, to compare players.
s32 sMBPlayerScoreGet(s32 playerNo) {
    return GwPlayer[playerNo].stars * 1000 + GwPlayer[playerNo].coins;
}

// Waits for a human player to press A or B (30 frames if all are computers). Nothing calls it.
void MBPlayerButtonWait(void) {
    s32 i;

    HuPrcSleep(2);
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[i].flags & 1)) {
            break;
        }
    }
    if (i == 4) {
        HuPrcSleep(30);
        return;
    }
    while (1) {
        for (i = 0; i < 4; i++) {
            if (!(GwPlayer[i].flags & 1) && (ContBtnTrg[GwPlayer[i].port] & 0xC000)) {
                break;
            }
        }
        if (i != 4) {
            break;
        }
        HuPrcVSleep();
    }
}

// Lowers the music to silence and remembers its volume.
void MBMusicPauseFadeDown(void) {
    mbMusicPauseVolMax = HuSndMusVolGet();
    mbMusicPauseVol = mbMusicPauseVolMax;
    mbMusicPauseVolStep = mbMusicPauseVolMax / 15.0f;
    while (TRUE) {
        mbMusicPauseVol -= mbMusicPauseVolStep;
        if (mbMusicPauseVol <= 0.0f) {
            break;
        }
        HuAudSeqVolSet((s8)mbMusicPauseVol);
        HuPrcVSleep();
    }
    HuAudSeqVolSet(0);
}

// Raises the music back to the remembered volume.
void MBMusicPauseFadeUp(void) {
    mbMusicPauseVol = 0.0f;
    mbMusicPauseVolStep = mbMusicPauseVolMax / 75.0f;
    while (TRUE) {
        mbMusicPauseVol += mbMusicPauseVolStep;
        if (mbMusicPauseVolMax <= mbMusicPauseVol) {
            break;
        }
        HuAudSeqVolSet((s8)mbMusicPauseVol);
        HuPrcVSleep();
    }
    HuAudSeqVolSet(mbMusicPauseVolMax);
}

// Random number from 0 to one less than max.
s32 MBRand(f32 max) {
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * max;
    
    return scaledRandom;
}

// Unused in the game: shows picture wipeNo in the middle of the screen and returns its sprite group. The file number is read from behind mbMovieSprSlot: three empty words, then mbPauseBoardFileTbl.
s16 MBWipeSprCreate(void) {
    s32 index = GwCommon.unk_46;

    if (index == -1) {
        index = 6;
    }
    MBSprSlotInit();
    if (mbMovieSprSlot != -1) {
        MBWipeSprKill();
    }
    mbMovieSprSlot = MBSprSlotCreate(mbMovieSprFileTbl[index], 10, 160, 120);
    SprAttrSet(mbSprSlot[mbMovieSprSlot].group, 0, HUSPR_ATTR_BACK);
    return mbSprSlot[mbMovieSprSlot].group;
}

// Removes that picture.
void MBWipeSprKill(void) {
    MBSprSlotKill(mbMovieSprSlot);
    mbMovieSprSlot = -1;
    MBSprSlotKillAll();
}

// Hide the picture of the title movie.
void MBMovieSprDispOff(void) {
    MBSprSlotAttrSet(mbMovieSprSlot, 0x8000);
}

// Show the picture of the title movie.
void MBMovieSprDispOn(void) {
    MBSprSlotAttrReset(mbMovieSprSlot, 0x8000);
}

// Rumbles a human player's controller with one of the preset patterns.
void MBPlayerVibrateSet(s32 player, s32 strength) {
    if (!(GwPlayer[player].flags & 1)) {
        switch (strength) {
            case 1:
                omVibrate(player, 5, 0, 5);
                break;
            case 2:
                omVibrate(player, 2, 3, 10);
                break;
            case 3:
                omVibrate(player, 10, 0, 10);
                break;
            case 4:
                omVibrate(player, 20, 0, 20);
                break;
            case 5:
                omVibrate(player, 2, 2, 20);
                break;
            case 6:
                omVibrate(player, 30, 0, 30);
                break;
        }
    }
}

// Load the background of the current board. Some boards have one for each area.
void MBBoardBackCreate(void) {
    s32 board = GwSystem.curBoardIndex;
    s32 player = GwSystem.curPlayerIndex;
    s32 background;

    if (_CheckFlag(FLAG_HOUSE) != 0) {
        board = 9;
    }
    switch (board) {
        case 1:
            if (GwPlayer[player].cur_chain == 2) {
                background = 12;
            } else {
                background = 9;
            }
            break;
        case 3:
            switch (GwPlayer[player].cur_chain) {
                case 2:
                    background = 0x1D;
                    break;
                case 3:
                    background = 0x21;
                    break;
                case 8:
                    background = 0x1F;
                    break;
                case 1:
                    background = 0x20;
                    break;
                case 0:
                default:
                    background = 0x1E;
                    break;
            }
            break;
        case 10:
            if (islandMgIndex == -1 || islandMgIndex >= 10) {
                background = 0x59;
            } else {
                background = mbIslandBackTbl[islandMgIndex];
            }
            break;
        default:
            background = mbBoardBackTbl[board];
            break;
    }
    LoadBackgroundIndex(background);
}
