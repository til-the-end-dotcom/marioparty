// Knock Block Tower, a minigame for one player: knock the wood blocks out of the tower until the treasure chest comes down.
// Hitting a Thwomp throws the player away. The time is 11 seconds. The chest gives 10 coins, losing costs 5.
#include "common.h"
#include "KnockBlockTower.h"

s32 knockBlockTower_WinCameraStep = 0;

// Sets up the camera and adds the objects of the minigame.
void knockBlockTower_OvlEntry(void) {
    omObjData *obj;
    omObjData *newObj;
    omObjData *newObj2;
    u16 no;
    u16 no2;
    u16 playerNum;
    u8 view;

    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    knockBlockTower_WorkInit();
    MgStageObjSet(MgFloorObjNum);
    obj = omAddObj(1, 3, 0, -1, knockBlockTower_StageInit);
    no = MgFloorObjNum;
    MgFloorObjNum = no + 1;
    MgFloorObjs[no] = obj;
    newObj = omAddObj(1, 1, 0, -1, knockBlockTower_FloorInit);
    no2 = MgFloorObjNum;
    MgFloorObjNum = no2 + 1;
    MgFloorObjs[no2] = newObj;
    knockBlockTower_ThwompHopObj = omAddObj(2, 0, 0, -1, knockBlockTower_ThwompHopInit);
    knockBlockTower_TowerCreate();
    knockBlockTower_PlayerNoFind();
    MgPhysicsInit();
    MgJumpSpeed = 1.52f;
    newObj2 = omAddObj(0xA, 0xB, 0x32, -1, knockBlockTower_PlayerInit);
    playerNum = MgPlayerNum;
    MgPlayerNum = playerNum + 1;
    MgPlayerObjs[playerNum] = newObj2;
    MgModelObjDataInit();
    knockBlockTower_ChestObj = MgModelObjCreate(0x1E, 0x699, 0xA89, 0x1A89, 0);
    omAddObj(0x28, 0, 0, -1, knockBlockTower_ChestInit);
    omAddObj(0x1E, 2, 0, -1, knockBlockTower_ThiefInit);
    omAddObj(1, 0, 0, -1, knockBlockTower_SkyInit);
    omAddObj(1, 0, 0, -1, knockBlockTower_ExitCheck);
    GMesPreload("\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67", 1); // "ＦＩＮＩＳＨ"
    Hu3DBGColorSet(0, 0, 0);
    Hu3DFogSet(0x3A5, 0x402, 0xFF, 0xC8, 0xC8);
    SetFadeInTypeAndTime(0, 0x10);
}

// Lets the Thwomps hop, one after another every 90 frames.
void knockBlockTower_ThwompHopMain(omObjData *obj) {
    Block *block;
    s32 i;

    if ((mgPlayStat == 1) && (knockBlockTower_IsTimeUp == 0) && (knockBlockTower_WinnerNo == -1)) {
        if (obj->work[0] != 0) {
            obj->work[0]--;
            return;
        }
        block = knockBlockTower_Blocks->next;
        i = 0;
        while (block->next != NULL) {
            if (block->kind == 1) {
                if (obj->work[1] == i++) {
                    block->state = 2;
                    obj->work[0] = 0x5A;
                    if (++obj->work[1] >= 2) {
                        obj->work[1] = 0;
                    }
                    break;
                }
            }
            block = block->next;
        }
    }
}

// Starts the hopping of the Thwomps.
void knockBlockTower_ThwompHopInit(omObjData *obj) {
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->func_ptr = knockBlockTower_ThwompHopMain;
}

// Builds the tower: 5 or 6 blocks, two of them are Thwomps.
void knockBlockTower_TowerCreate(void) {
    Block *block;
    Block *nextBlock;
    s32 num;
    s32 i;
    s32 no;
    s32 range;
    s32 random;

    num = (rand8() & 1) + 5;
    block = knockBlockTower_Blocks;
    block->obj = NULL;
    block->kind = -1;
    block->next = block + 1;
    block = block->next;
    for (i = 0; i < num; i++, block = nextBlock) {
        nextBlock = block + 1;
        block->kind = 0;
        block->state = 0;
        block->fallSpeed = 0.0f;
        block->gravity = 2.0f;
        block->shakeAngle = 0.0f;
        block->next = nextBlock;
    }
    block->obj = NULL;
    block->kind = -1;
    block->next = NULL;
    no = rand8() & 1;
    knockBlockTower_Blocks[no + 1].kind = 1;
    random = rand8();
    range = num - 3;
    range -= no;
    range = random % range;
    range += 2;
    no += range;
    knockBlockTower_Blocks[no + 1].kind = 1;
    block = knockBlockTower_Blocks[0].next;
    for (i = 0; i < num; i++) {
        if (block->kind == 0) {
            MgFloorObjs[MgFloorObjNum++] = block->obj = omAddObj(i + 3, 1, 0, -1, knockBlockTower_WoodInit);
        } else {
            MgFloorObjs[MgFloorObjNum++] = block->obj = omAddObj(i + 3, 2, 0, -1, knockBlockTower_ThwompInit);
        }
        block++;
    }
}

// Leaves the overlay when the game asks for it.
void knockBlockTower_ExitCheck(void) {
    s32 isDone = omSysExitReq == 1;

    if (isDone) {
        HuAudSeqFadeOut(40);
        Hu3DBGColorSet(0, 0, 0);
        knockBlockTower_SkyKill();
        omOvlReturnEx(1);
    }
}

// Finds the player who plays alone.
void knockBlockTower_PlayerNoFind(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    if (i >= 4) {
        i = 0;
    }
    knockBlockTower_PlayerNo = i;
}

// Clears the variables and sets the camera.
void knockBlockTower_WorkInit(void) {
    PlayerControl *work;
    s32 i;

    work = knockBlockTower_PlayerWork;
    i = 0;
    do {
        work->flags = 0;
        work->comStep = 0;
        work->unk_06 = 0;
        ((s16 *) work)[5] = 0;
        ((s16 *) work)[6] = 0;
        work->comBtnTrg = 0;
        work->comBtn = 0;
        i++;
        work++;
    } while (i < 4);
    knockBlockTower_IsTimeUp = 0;
    knockBlockTower_Result = 0;
    knockBlockTower_IsChestTaken = 0;
    knockBlockTower_WinnerNo = -1;
    knockBlockTower_IsResultReady = 0;
    CZoom = 3380.0f;
    CRot.x = 340.75f;
    CRot.y = -6.75f;
    CRot.z = 0.0f;
    Center.x = 40.0f;
    Center.y = 0.0f;
    Center.z = -1375.0f;
}

// Unused in the game: shows a time.
void knockBlockTower_TimerSet(s32 unused, u8 flag, s32 time) {
    if (flag == 1) {
        GMesTimerValueSet((u32) time / 30);
    }
}

// Unused in the game: empty.
void knockBlockTower_Empty0(void) {
}

// Unused in the game: empty.
void knockBlockTower_Empty1(void) {
}

// Moves the camera to the player, then lets the zoom swing a few times.
void knockBlockTower_WinCameraMain(omObjData *obj) {
    switch (knockBlockTower_WinCameraStep) {
    case 0:
        if (knockBlockTower_CameraTimer != 0) {
            Center.x += knockBlockTower_CameraSpeedX;
            Center.y += knockBlockTower_CameraSpeedY;
            Center.z += knockBlockTower_CameraSpeedZ;
            CZoom += knockBlockTower_CameraZoomSpeed;
            knockBlockTower_CameraTimer--;
            return;
        }
        knockBlockTower_WinCameraStep = 7;
        knockBlockTower_ZoomBase = CZoom;
        knockBlockTower_ZoomSwing = 0.0f;
        knockBlockTower_ZoomSwingSpeed = -120.0f;
        return;
    case 1:
        obj->func_ptr = NULL;
        return;
    default:
        CZoom = knockBlockTower_ZoomBase + knockBlockTower_ZoomSwing;
        knockBlockTower_ZoomSwing += knockBlockTower_ZoomSwingSpeed;
        if (ABS(knockBlockTower_ZoomSwing) > 200.0f) {
            knockBlockTower_ZoomSwingSpeed = -knockBlockTower_ZoomSwingSpeed;
            knockBlockTower_WinCameraStep--;
        }
        return;
    }
}

// Starts the camera movement to the player at the end.
void knockBlockTower_WinCameraInit(omObjData *obj) {
    omObjData *player = *MgPlayerObjs;

    if (knockBlockTower_Result != 0) {
        knockBlockTower_CameraTimer = 0x21;
    } else {
        knockBlockTower_CameraTimer = 0x14;
    }
    knockBlockTower_CameraSpeedX = (player->trans.x - Center.x) / knockBlockTower_CameraTimer;
    knockBlockTower_CameraSpeedY = ((player->trans.y - Center.y) + 50.0f) / knockBlockTower_CameraTimer;
    knockBlockTower_CameraSpeedZ = (player->trans.z - Center.z) / knockBlockTower_CameraTimer;
    knockBlockTower_CameraZoomSpeed = (900.0f - CZoom) / knockBlockTower_CameraTimer;
    obj->func_ptr = knockBlockTower_WinCameraMain;
}

// Places and scales the shadow model of a player.
void knockBlockTower_ShadowSet(omObjData *obj, f32 scale, f32 y, s32 no) {
    Hu3DModelPosSet(obj->model[no], obj->trans.x, y + obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[no], scale, scale, scale);
}

// Notes that the player is a computer player, and how good.
void knockBlockTower_ComInit(omObjData *obj) {
    PlayerControl *work;
    u8 playerNo;

    playerNo = obj->work[0];
    work = &knockBlockTower_PlayerWork[playerNo];
    if (GwPlayer[playerNo].flags & 1) {
        work->flags |= 1;
        work->comLevel = GwPlayer[playerNo].cpu_difficulty;
    }
}

// Is the player standing or walking on the ground?
s32 knockBlockTower_PlayerGroundCheck(u16 no) {
    omObjData *player;
    s32 state;
    s32 ret;
    void *work;

    if (no >= MgPlayerNum) {
        return 0;
    }
    player = MgPlayerObjs[no];
    work = player->data;
    state = MgPlayerStateGet((s32) player);
    ret = 0;
    if (((f32 *) work)[0xE] == 1000.0f) {
        ret = (state & 6) != 0;
    }
    return ret;
}

// Hides an object that is still there and shows an effect at the place.
void knockBlockTower_ObjBurst(omObjData *obj, Vec3f *pos) {
    LooseObjData *work;

    work = obj->data;
    if (work->isActive != 0) {
        Hu3DModelAttrChange(obj->model[3], 4, 0);
        HmfSprFrameSet(work->burstSpr, 0);
        HmfSprAttrChange(work->burstSpr, 4, 4);
        Hu3DModelPosSet(obj->model[3], pos->x, pos->y, pos->z);
        Hu3DModelScaleSet(obj->model[3], 10.0f, 10.0f, 10.0f);
        work->isActive = 0;
        MgPlayerModelDispSet((s32) obj, 0, 0);
        MgPlayerModelDispSet((s32) obj, 1, 0);
    }
}

// Does this for all loose objects.
void knockBlockTower_ObjBurstAll(void) {
    Vec3f vec;
    omObjData *obj;
    s32 i;
    Vec3f *pos;

    pos = &vec;
    for (i = 0; i < MgObjNum; i++) {
        obj = MgObjs[i];
        pos->x = obj->trans.x;
        pos->y = obj->trans.y;
        pos->z = obj->trans.z;
        knockBlockTower_ObjBurst(obj, pos);
    }
}

// Finds a block by its hit number.
Block *knockBlockTower_BlockFind(s32 hitNo) {
    Block *block;

    for (block = knockBlockTower_Blocks->next; block->next != NULL; block = block->next) {
        if (hitNo == block->hitNo) {
            break;
        }
    }
    return block;
}

// Players do not hit this block any more.
void knockBlockTower_BlockHitOff(omObjData *obj) {
    FloorHitData *work;
    s32 i;

    work = obj->data;
    for (i = 0; i < MgPlayerNum; i++) {
        MgPlayerHitFlagSet(MgPlayerObjs[i], work->hitNo, 1);
    }
}

// Takes a wood block out of the tower.
void knockBlockTower_BlockBreak(omObjData *obj, s32 hitNo) {
    PlayerData *work;
    Block *block;
    Block *broken;
    Block *next;

    work = obj->data;
    block = knockBlockTower_BlockFind(hitNo);
    if (block != NULL) {
        next = block->next;
        broken = block;
        block = knockBlockTower_Blocks;
        while (block->next != broken) {
            block = block->next;
        }
        block->next = next;
        Hu3DModelAttrChange(*broken->obj->model, 4, 4);
        knockBlockTower_BlockHitOff(broken->obj);
        Hu3DModelAttrChange(obj->model[10], 4, 0);
        HmfSprFrameSet(work->breakSpr, 0);
        HmfSprAttrChange(work->breakSpr, 4, 4);
        Hu3DModelPosSet(obj->model[10], broken->obj->trans.x, broken->obj->trans.y, broken->obj->trans.z + 200.0f);
        Hu3DModelScaleSet(obj->model[10], 5.0f, 5.0f, 5.0f);
        PlaySound(0x2B2);
        broken->obj->func_ptr = NULL;
    }
}

// Returns the height of the place below a block.
f32 knockBlockTower_BlockFloorGet(Block *block) {
    Block *prev;

    prev = knockBlockTower_Blocks;
    while (prev->next != NULL) {
        if (prev->next->obj == block->obj) {
            break;
        }
        prev = prev->next;
    }
    if (prev->obj == NULL) {
        return 0.0f;
    }
    return prev->obj->trans.y + 150.0f;
}

// Runs a block every frame: it falls when there is room, Thwomps hop and shake when they were hit.
void knockBlockTower_BlockMain(omObjData *obj) {
    Vec vec;
    Block *block;
    Block *prev;
    f32 floorY;
    f32 shake;
    f32 y;
    omObjData *player;
    omObjData *prevObj;
    Vec *v;

    player = MgPlayerObjs[0];
    v = &vec;
    HuVecCopyXYZ(v, player->trans.x, 0.0f, player->trans.z);
    vec.x -= obj->trans.x;
    vec.y -= 0.0f;
    vec.z -= obj->trans.z;
    HuVecGetLength3F(v);
    for (prev = knockBlockTower_Blocks; prev->next != NULL; prev = prev->next) {
        if (prev->next->obj == obj) {
            break;
        }
    }
    block = prev->next;
    if (block != NULL) {
        if (prev->obj != NULL) {
            y = prev->obj->trans.y;
        } else {
            y = -150.0f;
        }
        if ((obj->trans.y < (block->baseY + 150.0f)) && (block->state == 2) && (block->fallSpeed == 0.0f)) {
            obj->trans.y += 5.0f;
        } else if (y < (obj->trans.y - 150.0f)) {
            block->fallSpeed += block->gravity;
            obj->trans.y -= block->fallSpeed;
            if ((obj->trans.y - 150.0f) <= y) {
                if ((block->kind == 1) && (block->state == 2)) {
                    PlaySound(0x2B4);
                }
                obj->trans.y = y + 150.0f;
                block->fallSpeed = 0.0f;
                block->state = 1;
                block->baseY = obj->trans.y;
            }
        } else {
            obj->trans.y = y + 150.0f;
        }
    }
    if ((block->kind != 0) && (block->shakeMax > 0.0f)) {
        block->obj->trans.x = sindf(block->shakeDir) * block->shake;
        block->obj->trans.z = cosdf(block->shakeDir) * block->shake;
        block->shakeAngle -= 30.0f;
        if ((cosdf(block->shakeAngle) * block->shakeMax) < 0.0f) {
            shake = -(cosdf(block->shakeAngle) * block->shakeMax);
        } else {
            shake = cosdf(block->shakeAngle) * block->shakeMax;
        }
        block->shake = shake;
        if (block->shakeAngle < 0.0f) {
            block->shakeAngle = 180.0f;
            block->shakeMax -= 10.0f;
        }
    } else {
        block->obj->trans.x = 0.0f;
        block->obj->trans.z = 0.0f;
    }
    if (block->kind == 1) {
        if (block->state != 0) {
            for (prev = knockBlockTower_Blocks; prev->next != NULL; prev = prev->next) {
                if (prev->next == block) {
                    break;
                }
            }
            y = 0.0f;
            prevObj = prev->obj;
            if (prevObj != NULL) {
                y = prevObj->trans.y + 150.0f;
            }
            MgObjBoxWallSet(obj, 150.0f, (obj->trans.y - y) + 150.0f, -75.0f, -75.0f, 75.0f, 75.0f);
        }
        floorY = knockBlockTower_BlockFloorGet(block);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, floorY + 1.0f, obj->trans.z);
        y = obj->trans.y - floorY;
        if (y > 200.0f) {
            y = 0.6f;
        } else {
            y = 0.8f - (y / 2000.0001f);
        }
        Hu3DModelScaleSet(obj->model[1], y, y, y);
    }
    if (block->state == 1) {
        block->state = 0;
    }
}

// Returns the height of the top of the tower.
f32 knockBlockTower_TowerTopGet(void) {
    Block *block;
    omObjData *obj;

    block = knockBlockTower_Blocks;
    if (knockBlockTower_Blocks->next->next != NULL) {
        do {
            block = block->next;
        } while (block->next->next != NULL);
    }
    obj = block->obj;
    if (obj == NULL) {
        return 0.0f;
    }
    return obj->trans.y + 150.0f;
}

// Is everything at rest, so that the scene for the end of the time can start?
s32 knockBlockTower_TowerRestCheck(void) {
    Block *block = knockBlockTower_Blocks->next;
    omObjData *chest = knockBlockTower_ChestObj;
    omObjData *obj = block->obj;

    if (obj == NULL) {
        return 0;
    }
    if (obj->trans.y != 0.0f) {
        return 0;
    }
    if (knockBlockTower_TowerTopGet() == chest->trans.y) {
        if (knockBlockTower_WinnerNo != -1) {
            return 0;
        }
        if (knockBlockTower_PlayerGroundCheck(0) & 0xFF) {
            return 1;
        }
    }
    return 0;
}

// Returns the place of the lowest wood block, or -1.
s32 knockBlockTower_WoodNoGet(void) {
    Block *block;
    s32 no;

    for (block = knockBlockTower_Blocks->next, no = 0; block->next != NULL; block = block->next, no++) {
        if (block->kind == 0) {
            break;
        }
    }
    if (block->next == NULL) {
        return -1;
    }
    return no;
}

// Starts the shaking of a Thwomp that was hit.
void knockBlockTower_ThwompHit(Block *block) {
    Vec vec;

    HuVecCopyXYZ(&vec, -(*MgPlayerObjs)->trans.x, 0.0f, -(*MgPlayerObjs)->trans.z);
    block->shakeDir = atan2df(vec.x, vec.z);
    block->shake = 0.0f;
    block->shakeAngle = 180.0f;
    block->shakeMax = 30.0f;
    PlaySound(0x2B1);
}

// Can a computer player attack block no now, before the next hop of a Thwomp?
s32 knockBlockTower_ComBlockCheck(s32 no) {
    Block *block;
    s32 i;

    block = knockBlockTower_Blocks->next;
    i = 0;
    if ((block->next != NULL) & (no != 0)) {
        do {
            i++;
            block = block->next;
        } while ((block->next != NULL) & (no != i));
    }
    if (block->next != 0) {
        if (knockBlockTower_ThwompHopObj->work[0] < 0x2D) {
            return 1;
        }
    }
    return 0;
}

// Is the next hop of a Thwomp near?
s32 knockBlockTower_ComHopCheck(void) {
    return knockBlockTower_ThwompHopObj->work[0] < 0x2D;
}

// Returns how long a computer player waits in the jump before the attack. Bad players are less exact.
s32 knockBlockTower_ComWaitGet(s32 time, s32 level) {
    s32 range;
    s32 random;
    s32 wait;

    switch (level) {
    case 0:
        range = 5;
        break;
    case 1:
        range = 4;
        break;
    case 2:
        range = 3;
        break;
    default:
        range = ((rand8() % 100) < 0x32) ? 3 : 2;
        break;
    }
    random = rand8() % range;
    wait = (time - range) + random;
    if (wait <= 0) {
        wait = time + ((u32) random >> 1);
    }
    return wait;
}

// Controls a computer player: go to the tower, turn to it, then attack the lowest wood block.
void knockBlockTower_ComMain(omObjData *obj) {
    Vec3f pos;
    Vec3f *dir;
    PlayerData *data;
    PlayerControl *work;
    f32 angle;
    f32 dist;
    u16 no;

    data = obj->data;
    no = obj->work[0];
    work = &knockBlockTower_PlayerWork[no];
    dir = &pos;
    if ((work->flags & 1) && mgPlayStat == 1) {
        ((s16 *) work)[5] = ((s16 *) work)[6] = 0;
        work->comBtnTrg = 0;
        ContBtn[GwPlayer[no].port] = 0;
        ContBtnTrg[GwPlayer[no].port] = 0;
        ContStkX[GwPlayer[no].port] = 0;
        ContStkY[GwPlayer[no].port] = 0;
        switch (work->comStep) {
        case 0:
            if (knockBlockTower_FirstBlock->next != NULL) {
                angle = HuAngleWrap(knockBlockTower_Blocks->next->obj->rot.y - 90.0f);
                HuVecCopyXYZ(dir, sindf(angle) * 130.0f, 0.0f, cosdf(angle) * 130.0f);
                dir->x -= obj->trans.x;
                dir->y -= 0.0f;
                dir->z -= obj->trans.z;
                dist = HuVecGetLength3F(dir);
            } else {
                dist = 0.0f;
            }
            if (dist > 10.0f) {
                angle = atan2df(dir->x, dir->z);
                ((s16 *) work)[5] = sindf(angle) * 60.0f * 0.7f;
                ((s16 *) work)[6] = cosdf(angle) * 60.0f * 0.7f;
                break;
            }
            if ((knockBlockTower_PlayerGroundCheck(0) & 0xFF) == 0) {
                break;
            }
            work->comStep = 4;
        case 4:
            HuVecCopyXYZ(dir, -obj->trans.x, 0.0f, -obj->trans.z);
            angle = HuAngleWrap(atan2df(dir->x, dir->z));
            ((s16 *) work)[5] = sindf(angle) * 60.0f;
            ((s16 *) work)[6] = cosdf(angle) * 60.0f;
            if (((HuAngleWrap(data->angle) - angle < 0.0f) ? -(HuAngleWrap(data->angle) - angle) : (HuAngleWrap(data->angle) - angle)) < 5.0f) {
                work->comStep = 1;
            }
            break;
        case 1:
            switch (knockBlockTower_WoodNoGet()) {
            case 0:
                if (knockBlockTower_ComBlockCheck(0) != 0) {
                    work->comBtnTrg |= 0x4000;
                    work->comStep = 0;
                }
                break;
            case 1:
                if (knockBlockTower_ComBlockCheck(1) != 0) {
                    work->comBtnTrg |= 0x8000;
                    work->comBtn |= 0x8000;
                    work->comTimer = knockBlockTower_ComWaitGet(1, work->comLevel);
                    work->comStep = 2;
                }
                break;
            case 2:
                if (knockBlockTower_ComBlockCheck(2) != 0) {
                    work->comBtnTrg |= 0x8000;
                    work->comBtn |= 0x8000;
                    work->comTimer = knockBlockTower_ComWaitGet(10, work->comLevel);
                    work->comStep = 2;
                }
                break;
            case -1:
                if (knockBlockTower_ComHopCheck() != 0) {
                    work->comBtnTrg |= 0x8000;
                    work->comBtn |= 0x8000;
                    work->comTimer = 10;
                    work->comStep = 3;
                }
                break;
            }
            break;
        case 2:
            work->comBtnTrg = 0;
            if (work->comTimer == 0) {
                work->comBtn = 0;
                work->comBtnTrg |= 0x4000;
                work->comStep = 0;
            } else {
                work->comTimer--;
            }
            break;
        case 3:
            work->comBtnTrg = 0;
            HuVecCopyXYZ(dir, -obj->trans.x, 0.0f, -obj->trans.z);
            angle = atan2df(dir->x, dir->z);
            ((s16 *) work)[5] = sindf(angle) * 60.0f;
            ((s16 *) work)[6] = cosdf(angle) * 60.0f;
            if (work->comTimer == 0) {
                work->comBtn = 0;
                if ((knockBlockTower_PlayerGroundCheck(0) & 0xFF) != 0 && data->unk_53 == 0) {
                    work->comStep = 0;
                }
            } else {
                work->comTimer--;
            }
            break;
        }
        ContBtn[GwPlayer[no].port] = work->comBtn;
        ContBtnTrg[GwPlayer[no].port] = work->comBtnTrg;
        ContStkX[GwPlayer[no].port] = ((s16 *) work)[5];
        ContStkY[GwPlayer[no].port] = -((s16 *) work)[6];
    }
}

// Lets the player cry out after a short time.
void knockBlockTower_VoiceMain(omObjData *obj) {
    u8 timer;

    timer = obj->work[0] - 1;
    obj->work[0] = timer;
    if (timer == 0xFF) {
        HuAudFXPlayPlayerChecked(GwPlayer[knockBlockTower_PlayerNo].character + 0x45F, 0);
        obj->func_ptr = NULL;
    }
}

// Sets the time before the cry.
void knockBlockTower_VoiceInit(omObjData *obj) {
    obj->work[0] = 0x12;
    obj->func_ptr = knockBlockTower_VoiceMain;
}

// Runs the player every frame: moves, breaks blocks and gets thrown away by a Thwomp.
void knockBlockTower_PlayerMain(omObjData *obj) {
    PlayerData *work2;
    Block *block;
    PlayerControl *work;
    f32 effX;
    f32 angle;
    f32 time;
    f32 y;
    f32 floorY;
    f32 floorY2;
    f32 floorY3;
    s8 hitNo;
    s32 playerNo;

    playerNo = obj->work[0];
    work2 = obj->data;
    work = &knockBlockTower_PlayerWork[playerNo];
    work->padBtn = ContBtn[GwPlayer[playerNo].port];
    work->padBtnTrg = ContBtnTrg[GwPlayer[playerNo].port];
    ((s16 *) work)[9] = ContStkX[GwPlayer[playerNo].port];
    ((s16 *) work)[0xA] = ContStkY[GwPlayer[playerNo].port];
    knockBlockTower_ComMain(obj);
    if ((ContBtnTrg[GwPlayer[playerNo].port] & B_BUTTON) && !(MgPlayerStateGet((s32) obj) & 0x140)) {
        obj->work[1] = 0;
    }
    if (knockBlockTower_IsTimeUp != 0) {
        ContBtn[GwPlayer[playerNo].port] = 0;
        ContBtnTrg[GwPlayer[playerNo].port] = 0;
        ContStkX[GwPlayer[playerNo].port] = 0;
        ContStkY[GwPlayer[playerNo].port] = 0;
    }
    if (obj->work[2] == 0) {
        ContStkY[GwPlayer[playerNo].port] = 0;
        MgPlayerMain(obj);
        ContBtn[GwPlayer[playerNo].port] = work->padBtn;
        ContBtnTrg[GwPlayer[playerNo].port] = work->padBtnTrg;
        ContStkX[GwPlayer[playerNo].port] = work->padStickX;
        ContStkY[GwPlayer[playerNo].port] = work->padStickY;
    } else {
        y = obj->trans.y;
        if (work2->jumpTime < 1000.0f) {
            time = work2->jumpTime;
            if (time > 2.0f) {
                time = 2.0f;
            }
            y += time * time * ((work2->jumpTime >= 0.0f) ? -35.0f : 35.0f);
            floorY = 0.0f;
            if ((ABS(obj->trans.x) < 75.0f) && (ABS(obj->trans.z) < 75.0f)) {
                floorY = knockBlockTower_TowerTopGet();
            }
            if (y < floorY) {
                work2->jumpTime = 1000.0f;
                y = floorY;
            }
            work2->jumpTime += MgGravity;
        } else {
            floorY2 = 0.0f;
            if ((ABS(obj->trans.x) < 75.0f) && (ABS(obj->trans.z) < 75.0f)) {
                floorY2 = knockBlockTower_TowerTopGet();
            }
            if (floorY2 < y) {
                work2->jumpTime = 0.0f;
            }
            if (y < floorY2) {
                y = floorY2;
            }
        }
        obj->trans.y = y;
        floorY3 = 0.0f;
        if ((ABS(obj->trans.x) < 75.0f) && (ABS(obj->trans.z) < 75.0f)) {
            floorY3 = knockBlockTower_TowerTopGet();
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, floorY3 + 1.0f, obj->trans.z);
        MgPlayerMotionUpdate(obj);
    }
    hitNo = work2->hitNo;
    if ((hitNo != -1) && (knockBlockTower_WinnerNo == -1)) {
        block = knockBlockTower_BlockFind(hitNo);
        if (block->next == NULL) {
            return;
        }
        if (obj->work[1] == 0) {
            obj->work[1] = 1;
            block->unk_0E = work2->hitNo;
            angle = work2->angle;
            effX = (sindf(angle) * work2->armLength) + obj->trans.x;
            MgPlayerEffectPlay((s32) obj, 6, effX, obj->trans.y + 50.0f, (cosdf(angle) * work2->armLength) + obj->trans.z, 0, angle);
            if (block->kind == 0) {
                work2->speed = 0.0f;
                knockBlockTower_BlockBreak(obj, work2->hitNo);
            } else if ((obj->trans.y + 110.0f) > block->obj->trans.y) {
                omAddObj(0xA, 0, 0, -1, knockBlockTower_VoiceInit);
                MgPlayerMotionSet(obj, 0x1E);
                work2->speed = -45.0f;
                work2->jumpTime = -1.6f;
                knockBlockTower_BlockHitOff(D_800F2AFC);
                omVibrate(work2->playerNo, 0x14, 0, 0x14);
                knockBlockTower_ThwompHit(block);
            } else {
                work2->speed = 0.0f;
            }
        } else {
            work2->speed = 0.0f;
        }
    }
    if ((obj->trans.y < -500.0f) && (mgPlayStat == 1)) {
        knockBlockTower_IsResultReady = mgPlayStat;
        HuAudSeqFadeOut(0x28);
        knockBlockTower_Result = 2;
        MgPlayStatFinishSet();
    }
    if (obj->trans.y < -2000.0f) {
        obj->trans.y = -2000.0f;
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        obj->func_ptr = NULL;
    }
}

typedef struct WinnerData {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
} WinnerData;

// The scene after the player has touched the chest.
void knockBlockTower_WinMain(omObjData *obj) {
    s32 pad[3];
    f32 motionTime;
    f32 floorY;
    omObjData *player;
    s16 modelId;
    WinnerData *work2;

    player = *MgPlayerObjs;
    work2 = player->data;
    switch (obj->work[1]) {
    case 0:
        obj->work[1] = 1;
        break;
    case 1:
        MgModelObjTargetSet((s32) knockBlockTower_ChestObj, player->trans.x, player->trans.y, player->trans.z);
        MgModelObjStateSet((s32) knockBlockTower_ChestObj, 1);
        obj->work[1] = 2;
        break;
    case 2:
        modelId = knockBlockTower_ChestObj->model[0];
        motionTime = Hu3DMotionTimeGet(modelId);
        if (Hu3DModelMotionMaxTimeGet(modelId) <= motionTime) {
            obj->work[2] = 0xA;
            obj->work[1] = 3;
        }
        break;
    case 3:
        if (obj->work[2] == 0) {
            GMesTimerEnd();
            GMesCreate(2);
            GMesTimerEnd();
            obj->work[1] = 4;
        }
        obj->work[2]--;
        break;
    case 4:
        if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                PlayMusic(0x33);
                MgPlayerMotionSet(player, 0xD);
                omAddObj(0xA, 0, 0, -1, knockBlockTower_WinCameraInit);
                work2->angle = CRot.y;
                HuMtxRotXYZF(HmfModelData[player->model[0]].mtx[0], 0.0f, work2->angle, 0.0f);
            }
            obj->work[1] = 5;
        }
        break;
    case 5:
        if (MgModelObjStateGet((s32) knockBlockTower_ChestObj) == 0) {
            obj->work[1] = 6;
        }
        break;
    case 6:
        knockBlockTower_IsResultReady = 1;
        break;
    }
    floorY = 0.0f;
    if ((ABS(knockBlockTower_ChestObj->trans.x) < 75.0f) && (ABS(knockBlockTower_ChestObj->trans.z) < 75.0f)) {
        floorY = knockBlockTower_TowerTopGet();
    }
    Hu3DModelPosSet(knockBlockTower_ChestObj->model[1], knockBlockTower_ChestObj->trans.x, floorY + 1.0f, knockBlockTower_ChestObj->trans.z);
    Hu3DModelScaleSet(knockBlockTower_ChestObj->model[1], 0.5f, 0.5f, 0.5f);
}

// Lets the chest shake after the touch.
void knockBlockTower_ChestShakeMain(omObjData *obj) {
    u8 angle;
    f32 sin;

    sin = sindf(obj->work[0]) * obj->work[1];
    knockBlockTower_ChestObj->trans.x = sin + knockBlockTower_ChestX;
    angle = obj->work[0];
    obj->work[0] = angle + 0x1E;
    if (obj->work[0] >= 0xB5) {
        obj->work[0] = angle + 0x6A;
        obj->work[1] >>= 1;
        obj->work[2]--;
        if (obj->work[2] == 0) {
            omDelObj(obj);
            knockBlockTower_ChestObj->trans.x = knockBlockTower_ChestX;
        }
    }
}

// Starts the shaking of the chest.
void knockBlockTower_ChestShakeInit(omObjData *obj) {
    knockBlockTower_ChestX = knockBlockTower_ChestObj->trans.x;
    obj->work[0] = 0;
    obj->work[1] = 0x14;
    obj->work[2] = 4;
    obj->func_ptr = knockBlockTower_ChestShakeMain;
}

// Runs the chest: it falls with the tower, and touching it wins the game.
void knockBlockTower_ChestMain(omObjData *self) {
    Vec d;
    Vec *dir;
    unkGlobalStruct_00 *player;
    unkGlobalStruct_00 *other;
    Block *block;
    omObjData *obj;
    f32 x;
    f32 y;
    f32 z;
    f32 time;
    f32 floorY;
    f32 ground;
    s32 i;

    player = self->data;
    dir = &d;
    if (knockBlockTower_WinnerNo == -1) {
        for (i = 0; i < MgPlayerNum; i++) {
            obj = MgPlayerObjs[i];
            other = obj->data;
            dir->x = knockBlockTower_ChestObj->trans.x - obj->trans.x;
            dir->y = knockBlockTower_ChestObj->trans.y - obj->trans.y;
            dir->z = knockBlockTower_ChestObj->trans.z - obj->trans.z;
            if (HuVecGetLength3F(dir) <= *(f32 *) &other->unk_44[4] + 30.0f) {
                other->unk_38 = -1.5f;
                other->unk_40 = -10.0f;
                knockBlockTower_WinnerNo = i;
                HuAudSeqFadeOut(0x28);
                knockBlockTower_Result = 0;
                omVibrate(other->unk_58, 20, 0, 20);
                omAddObj(100, 0, 0, -1, knockBlockTower_ChestShakeInit);
                MgPlayStatFinishSet();
            }
        }
    } else {
        for (block = knockBlockTower_FirstBlock; block->next != NULL; block = block->next) {
            if (block->fallSpeed != 0.0f || block->state == 2) {
                break;
            }
        }
        obj = MgPlayerObjs[0];
        other = obj->data;
        if (block->next == NULL && player->unk_38 == 1000.0f && other->unk_38 == 1000.0f) {
            self->work[1] = 0;
            self->work[2] = 0;
            self->func_ptr = knockBlockTower_WinMain;
        }
    }
    HuMtxTransF(HmfModelData[knockBlockTower_ChestObj->model[0]].mtx, 0.0f, 50.0f, 0.0f);
    x = knockBlockTower_ChestObj->trans.x;
    y = knockBlockTower_ChestObj->trans.y;
    z = knockBlockTower_ChestObj->trans.z;
    if (knockBlockTower_IsChestTaken == 0) {
        MgFloorPushX = MgFloorPushZ = 0.0f;
        if (player->unk_38 < 1000.0f) {
            time = player->unk_38;
            if (time > 2.0f) {
                time = 2.0f;
            }
            y += time * time * ((player->unk_38 >= 0.0f) ? -35.0f : 35.0f);
            ground = knockBlockTower_TowerTopGet();
            if (y < ground) {
                player->unk_38 = 1000.0f;
                y = ground;
            } else {
                player->unk_38 += MgGravity;
            }
        } else {
            floorY = knockBlockTower_TowerTopGet();
            if (floorY < y) {
                player->unk_38 = 0.0f;
            }
            if (y < floorY) {
                y = floorY;
            }
            ground = floorY;
        }
        ((void (*)(omObjData *, f32, f32, f32)) MgModelObjPosSet)(knockBlockTower_ChestObj, x + MgFloorPushX, y, z + MgFloorPushZ);
    } else {
        ground = 0.0f;
        if (((knockBlockTower_ChestObj->trans.x < 0.0f) ? -knockBlockTower_ChestObj->trans.x : knockBlockTower_ChestObj->trans.x) < 75.0f
            && ((knockBlockTower_ChestObj->trans.z < 0.0f) ? -knockBlockTower_ChestObj->trans.z : knockBlockTower_ChestObj->trans.z) < 75.0f) {
            ground = knockBlockTower_TowerTopGet();
        }
    }
    Hu3DModelPosSet(knockBlockTower_ChestObj->model[1], knockBlockTower_ChestObj->trans.x, ground + 1.0f, knockBlockTower_ChestObj->trans.z);
    Hu3DModelScaleSet(knockBlockTower_ChestObj->model[1], 0.5f, 0.5f, 0.5f);
}
