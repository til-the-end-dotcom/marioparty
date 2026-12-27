// Chance Time: the wheels.
// The left and the right wheel show the faces of the players, the middle one the trade.
#include "ChanceTime.h"

// Loads the model of the wheels.
void chanceTime_WheelModelLoad(void) {
    chanceTime_WheelModel = ModelRead2(0x130001, 0x289);
    Hu3DModelAttrChange(chanceTime_WheelModel, 4, 4);
}

// One step of the wheel on the left; it turns until the player hits it.
void chanceTime_LeftWheelMain(omObjData *obj) {
    WheelWork *reel;
    WheelWork *other;
    omObjData *player;
    s16 i;
    s16 j;
    s16 k;
    s16 no;
    s16 next;
    f32 rot;
    f32 angle;

    reel = ((WheelObjWork *) obj->data)->wheel;
    player = MgPlayerObjs[0];
    if (chanceTime_IsHitReady == 1 && chanceTime_WheelHitCheck(obj, 80.0f, player) != 0 && chanceTime_IsLeftHit == 0) {
        chanceTime_IsLeftHit = 1;
    }
    if (chanceTime_IsLeftStopped == 0) {
        if (chanceTime_IsWheelStart == 1) {
            if (chanceTime_IsKoopaTime == 0) {
                HmfModelData[obj->model[1]].rotX += chanceTime_WheelSpeeds[chanceTime_WheelSpeedNo];
            } else {
                HmfModelData[obj->model[1]].rotX += chanceTime_KoopaWheelSpeed;
            }
            if (HmfModelData[obj->model[1]].rotX >= 360.0f) {
                HmfModelData[obj->model[1]].rotX -= 360.0f;
            }
            if (chanceTime_IsKoopaTime == 0) {
                reel->rot += chanceTime_WheelSpeeds[chanceTime_WheelSpeedNo];
            } else {
                reel->rot += chanceTime_KoopaWheelSpeed;
            }
            if (reel->rot >= 90.0f) {
                HmfAnimBankSet(reel->face[reel->faceNo], reel->item[reel->itemNo]);
                reel->faceNo = (reel->faceNo - 1) & 3;
                reel->rot -= 90.0f;
                if (++reel->itemNo >= reel->itemNum) {
                    reel->itemNo = 0;
                }
            }
            if (chanceTime_IsWheelSoundOn[0] == 0) {
                if (chanceTime_IsKoopaTime == 0) {
                    chanceTime_LeftWheelSound = PlaySound(0x1C8);
                } else {
                    chanceTime_LeftWheelSound = PlaySound(0x1CA);
                }
                chanceTime_IsWheelSoundOn[0] = 1;
                chanceTime_WheelStates.left = 1;
            }
        }
        if (chanceTime_IsLeftHit == 1) {
            chanceTime_LeftHitItem = chanceTime_LeftItem;
            chanceTime_IsLeftStopped = 1;
            chanceTime_IsLeftHit = 0;
            chanceTime_IsHitReady = 0;
            chanceTime_WheelStates.left = 2;
            if (chanceTime_WheelStates.middle != 1 && chanceTime_WheelStates.right != 1) {
                HuAudFXStop(chanceTime_LeftWheelSound);
            } else if (chanceTime_IsKoopaTime == 0) {
                HuAudFXStop(chanceTime_LeftWheelSound);
                switch (chanceTime_WheelSpeedNo) {
                case 0:
                    chanceTime_LeftWheelSound = PlaySound(0x1C9);
                    break;
                case 1:
                    chanceTime_LeftWheelSound = PlaySound(0x1CA);
                    break;
                }
            }
            chanceTime_IsWheelDone[0] = 1;
            rot = HmfModelData[obj->model[1]].rotX;
            if (rot - (s32) (rot / 90.0f) * 90 >= 45.0f) {
                // The number of the item is used as the picture; the wheel in the middle uses the item itself.
                HmfAnimBankSet(reel->face[reel->faceNo], reel->itemNo);
                reel->faceNo = (reel->faceNo - 1) & 3;
                if (++reel->itemNo >= reel->itemNum) {
                    reel->itemNo = 0;
                }
                HmfModelData[obj->model[1]].rotX = (s32) (HmfModelData[obj->model[1]].rotX / 90.0f + 1.0f) * 90;
            } else {
                HmfModelData[obj->model[1]].rotX = (s32) (HmfModelData[obj->model[1]].rotX / 90.0f) * 90;
            }
            if (HmfModelData[obj->model[1]].rotX >= 360.0f) {
                HmfModelData[obj->model[1]].rotX -= 360.0f;
            }
            reel->itemNo -= 2;
            if (reel->itemNo < 0) {
                reel->itemNo += reel->itemNum;
            }
            chanceTime_LeftPlayer = reel->item[reel->itemNo];
            if (chanceTime_RightPlayer == 0xFF) {
                other = ((WheelObjWork *) chanceTime_WheelObjs[2]->data)->wheel;
                other->itemNum = 3;
                if (other->itemNo >= 3) {
                    other->itemNo = 0;
                }
                j = 0;
                for (i = 0; i < 4; i++) {
                    if (chanceTime_LeftPlayer != GwPlayer[i].character) {
                        other->item[j++] = GwPlayer[i].character;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if (chanceTime_LeftPlayer == GwPlayer[i].character) {
                    chanceTime_LeftPlayer = i;
                    break;
                }
            }
            for (i = 0; i < 4; i++) {
                if (chanceTime_LeftPlayer == chanceTime_PlayerOrder[i]) {
                    break;
                }
            }
            chanceTime_TradeObjNos[0] = i;
            omVibrate(chanceTime_LeftPlayer, 0x14, 0, 0x14);
            if (chanceTime_IsKoopaTime == 0) {
                k = chanceTime_WheelSpeedNo;
            } else {
                k = chanceTime_WheelSpeedNo + 1;
            }
            switch (k) {
            case 0:
                PlaySound(0x1CC);
                break;
            case 1:
                PlaySound(0x1CE);
                break;
            default:
                PlaySound(0x1D0);
                break;
            }
            chanceTime_WheelSpeedNo++;
        }
        no = reel->itemNo;
        angle = HmfModelData[obj->model[1]].rotX;
        if (angle - (s32) (angle / 90.0f) * 90 >= 45.0f) {
            next = no + 1;
            no = (next < reel->itemNum) ? next : 0;
            angle = (s32) (angle / 90.0f + 1.0f) * 90;
        } else {
            angle = (s32) (angle / 90.0f) * 90;
        }
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        no -= 2;
        if (no < 0) {
            no += reel->itemNum;
        }
        chanceTime_LeftItem = reel->item[no];
    }
}

// Object function: creates the wheel on the left, with the faces of the players.
void chanceTime_LeftWheelInit(omObjData *obj) {
    WheelObjWork *work;
    WheelWork *reel;
    void *data;
    s8 i;
    s8 rnd;
    s8 faceNo;
    s8 turn;

    obj->model[0] = Hu3DModelLink(chanceTime_WheelModel);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->model[1] = ModelRead2(0x130001, 0x689);
    obj->trans.x = -140.0f;
    obj->trans.y = 230.0f;
    obj->trans.z = 1400.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.8f, 0.8f, 0.8f);
    Hu3DModelRotSet(obj->model[1], 90.0f, 0.0f, 0.0f);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 2;
    work->wheel = HuMemAllocTag(0x3C, 0x7918);
    memset(work->wheel, 0, 0x3C);
    reel = work->wheel;
    data = DataRead(0x130004);
    chanceTime_FaceAnim = reel->face[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, chanceTime_FaceTexNames[0]);
    HmfAnimFlagSet(reel->face[0], 1, 1);
    HuMemDirectFree(data);
    for (i = 1; i < 4; i++) {
        reel->face[i] = HmfAnimLink((s32) HmfModelData[obj->model[1]].hmf, chanceTime_FaceAnim, 0, chanceTime_FaceTexNames[i]);
        HmfAnimFlagSet(reel->face[i], 1, 1);
    }
    i = 0;
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    reel->itemNo = 2;
    reel->rot = 0;
    reel->faceNo = 2;
    reel->itemNum = 4;
    do {
        reel->item[i] = GwPlayer[i].character;
        i++;
    } while (i < 4);
    turn = rnd = guRandom() % 3;
    faceNo = turn;
    for (i = 0; i < 4; i++) {
        rnd &= 3;
        faceNo &= 3;
        HmfAnimBankSet(reel->face[faceNo], reel->item[rnd]);
        faceNo--;
        rnd++;
    }
    reel->itemNo += turn;
    if (reel->itemNo >= reel->itemNum) {
        reel->itemNo -= reel->itemNum;
    }
    reel->faceNo = (reel->faceNo - turn) & 3;
    HmfModelData[obj->model[1]].rotX += turn * 90;
    HmfModelData[obj->model[1]].rotX = (s32) HmfModelData[obj->model[1]].rotX % 360;
    obj->func_ptr = chanceTime_LeftWheelMain;
}

// One step of the wheel in the middle; it chooses the trade.
void chanceTime_MiddleWheelMain(omObjData *obj) {
    WheelWork *reel;
    omObjData *player;
    f32 angle;
    f32 turn;
    s16 idx;
    s16 next;
    s16 no;
    f32 shownAngle;
    s8 tradeNo;

    reel = ((WheelObjWork *) obj->data)->wheel;
    player = *MgPlayerObjs;
    if (chanceTime_IsHitReady == 1 && chanceTime_WheelHitCheck(obj, 80.0f, player) != 0 && chanceTime_IsMiddleHit == 0) {
        chanceTime_IsMiddleHit = 1;
    }
    if (chanceTime_IsMiddleStopped != 0) {
        return;
    }
    if (chanceTime_IsWheelStart == 1) {
        if (chanceTime_IsKoopaTime == 0) {
            HmfModelData[obj->model[1]].rotX += chanceTime_WheelSpeeds[chanceTime_WheelSpeedNo];
        } else {
            HmfModelData[obj->model[1]].rotX += chanceTime_KoopaWheelSpeed;
        }
        if (HmfModelData[obj->model[1]].rotX >= 360.0f) {
            HmfModelData[obj->model[1]].rotX -= 360.0f;
        }
        if (chanceTime_IsKoopaTime == 0) {
            reel->rot += chanceTime_WheelSpeeds[chanceTime_WheelSpeedNo];
        } else {
            reel->rot += chanceTime_KoopaWheelSpeed;
        }
        if (reel->rot >= 90.0f) {
            HmfAnimBankSet(reel->face[reel->faceNo], reel->item[reel->itemNo]);
            reel->faceNo = (reel->faceNo - 1) & 3;
            reel->rot -= 90.0f;
            if (++reel->itemNo >= reel->itemNum) {
                reel->itemNo = 0;
            }
        }
        if (chanceTime_IsWheelSoundOn[1] == 0) {
            if (chanceTime_IsKoopaTime == 0) {
                chanceTime_MiddleWheelSound = PlaySound(0x1C8);
            } else {
                chanceTime_MiddleWheelSound = PlaySound(0x1CA);
            }
            chanceTime_IsWheelSoundOn[1] = 1;
            chanceTime_WheelStates.middle = 1;
        }
    }
    if (chanceTime_IsMiddleHit == 1) {
        chanceTime_MiddleHitItem = chanceTime_MiddleItem;
        chanceTime_IsMiddleStopped = 1;
        chanceTime_IsMiddleHit = 0;
        chanceTime_IsHitReady = 0;
        chanceTime_WheelStates.middle = 2;
        if (chanceTime_WheelStates.left != 1 && chanceTime_WheelStates.right != 1) {
            HuAudFXStop(chanceTime_MiddleWheelSound);
        } else if (chanceTime_IsKoopaTime == 0) {
            HuAudFXStop(chanceTime_MiddleWheelSound);
            switch (chanceTime_WheelSpeedNo) {
            case 0:
                chanceTime_MiddleWheelSound = PlaySound(0x1C9);
                break;
            case 1:
                chanceTime_MiddleWheelSound = PlaySound(0x1CA);
                break;
            }
        }
        chanceTime_IsWheelDone[1] = 1;
        turn = HmfModelData[obj->model[1]].rotX;
        if (turn - (s32) (turn / 90.0f) * 90 >= 45.0f) {
            HmfAnimBankSet(reel->face[reel->faceNo], reel->item[reel->itemNo]);
            reel->faceNo = (reel->faceNo - 1) & 3;
            if (++reel->itemNo >= reel->itemNum) {
                reel->itemNo = 0;
            }
            HmfModelData[obj->model[1]].rotX = (s32) (HmfModelData[obj->model[1]].rotX / 90.0f + 1.0f) * 90;
        } else {
            HmfModelData[obj->model[1]].rotX = (s32) (HmfModelData[obj->model[1]].rotX / 90.0f) * 90;
        }
        if (HmfModelData[obj->model[1]].rotX >= 360.0f) {
            HmfModelData[obj->model[1]].rotX -= 360.0f;
        }
        reel->itemNo -= 2;
        if (reel->itemNo < 0) {
            reel->itemNo += reel->itemNum;
        }
        if (chanceTime_IsKoopaTime == 0) {
            chanceTime_TradeNo = chanceTime_Trades[reel->itemNo];
            no = chanceTime_WheelSpeedNo;
        } else {
            chanceTime_TradeNo = chanceTime_KoopaTrades[reel->itemNo];
            no = chanceTime_WheelSpeedNo + 1;
        }
        switch (no) {
        case 0:
            PlaySound(0x1CC);
            break;
        case 1:
            PlaySound(0x1CE);
            break;
        default:
            PlaySound(0x1D0);
            break;
        }
        chanceTime_WheelSpeedNo++;
    }
    idx = reel->itemNo;
    angle = HmfModelData[obj->model[1]].rotX;
    if (angle - (s32) (angle / 90.0f) * 90 >= 45.0f) {
        next = idx + 1;
        idx = (next < reel->itemNum) ? next : 0;
        shownAngle = (s32) (angle / 90.0f + 1.0f) * 90;
    } else {
        shownAngle = (s32) (angle / 90.0f) * 90;
    }
    if (shownAngle >= 360.0f) {
        shownAngle -= 360.0f;
    }
    idx--;
    if (idx < 0) {
        idx = reel->itemNum + idx;
    }
    if (chanceTime_IsKoopaTime == 0) {
        tradeNo = chanceTime_Trades[idx];
    } else {
        tradeNo = chanceTime_KoopaTrades[idx];
    }
    chanceTime_MiddleItem = tradeNo;
}

// Object function: creates the wheel in the middle, with the pictures of the trades.
void chanceTime_MiddleWheelInit(omObjData *obj) {
    WheelObjWork *work;
    WheelWork *reel;
    void *data;
    u8 kinds[21] = { 9, 10, 5, 1, 4, 6, 2, 7, 3, 0, 8, 9, 10, 5, 1, 4, 6, 2, 7, 3, 0 };
    s8 order[19] = { 3, 0, 6, 4, 8, 2, 1, 5, 7, 10, 3, 0, 6, 4, 8, 2, 1, 5, 7 };
    s32 unused[2];
    s8 i;
    s8 item;
    s32 faceNo;
    s8 turn;

    obj->model[0] = Hu3DModelLink(chanceTime_WheelModel);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->model[1] = ModelRead2(0x130001, 0x689);
    obj->trans.x = 0.0f;
    obj->trans.y = 230.0f;
    obj->trans.z = 1400.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.8f, 0.8f, 0.8f);
    Hu3DModelRotSet(obj->model[1], 90.0f, 0.0f, 0.0f);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 1;
    work->wheel = HuMemAllocTag(0x3C, 0x7918);
    memset(work->wheel, 0, 0x3C);
    reel = work->wheel;
    data = DataRead(0x130003);
    reel->face[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, chanceTime_FaceTexNames[0]);
    HuMemDirectFree(data);
    for (i = 1; i < 4; i++) {
        reel->face[i] = HmfAnimLink((s32) HmfModelData[obj->model[1]].hmf, reel->face[0], 0, chanceTime_FaceTexNames[i]);
        HmfAnimFlagSet(reel->face[i], 1, 1);
    }
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    if (chanceTime_IsKoopaTime == 0) {
        reel->itemNo = 2;
        reel->rot = 0;
        reel->faceNo = 2;
        reel->itemNum = 19;
        for (i = 0; i < 19; i++) {
            reel->item[i] = (s8) kinds[order[i]];
        }
        item = 0;
        turn = 0;
        i = 0;
        faceNo = 0;
        do {
            item = (item < 19) ? item : 0;
            faceNo &= 3;
            HmfAnimBankSet(reel->face[faceNo--], reel->item[item]);
            item++;
            i++;
        } while (i < 4);
    } else {
        reel->itemNo = 2;
        reel->rot = 0;
        reel->faceNo = 2;
        reel->itemNum = 6;
        reel->item[0] = (s8) kinds[2];
        reel->item[1] = (s8) kinds[5];
        reel->item[2] = (s8) kinds[7];
        reel->item[3] = (s8) kinds[2];
        reel->item[4] = (s8) kinds[5];
        reel->item[5] = (s8) kinds[7];
        item = 0;
        turn = 0;
        i = 0;
        faceNo = 0;
        do {
            item = (item < 6) ? item : 0;
            faceNo &= 3;
            HmfAnimBankSet(reel->face[faceNo--], reel->item[item]);
            item++;
            i++;
        } while (i < 4);
    }
    reel->itemNo += turn;
    if (reel->itemNo >= reel->itemNum) {
        reel->itemNo -= reel->itemNum;
    }
    reel->faceNo = (reel->faceNo - turn) & 3;
    HmfModelData[obj->model[1]].rotX += turn * 90;
    HmfModelData[obj->model[1]].rotX = (s32) HmfModelData[obj->model[1]].rotX % 360;
    obj->func_ptr = chanceTime_MiddleWheelMain;
}

// One step of the wheel on the right.
void chanceTime_RightWheelMain(omObjData *obj) {
    WheelWork *reel;
    WheelWork *other;
    omObjData *player;
    f32 angle;
    f32 turn;
    s16 idx;
    s16 next;
    s16 i;
    s16 n;
    f32 shownAngle;

    reel = ((WheelObjWork *) obj->data)->wheel;
    player = *MgPlayerObjs;
    if (chanceTime_IsHitReady == 1 && chanceTime_WheelHitCheck(obj, 80.0f, player) != 0 && chanceTime_IsRightHit == 0) {
        chanceTime_IsRightHit = 1;
    }
    if (chanceTime_IsRightStopped != 0) {
        return;
    }
    if (chanceTime_IsWheelStart == 1) {
        HmfModelData[obj->model[1]].rotX += chanceTime_WheelSpeeds[chanceTime_WheelSpeedNo];
        if (HmfModelData[obj->model[1]].rotX >= 360.0f) {
            HmfModelData[obj->model[1]].rotX -= 360.0f;
        }
        reel->rot += chanceTime_WheelSpeeds[chanceTime_WheelSpeedNo];
        if (reel->rot >= 90.0f) {
            HmfAnimBankSet(reel->face[reel->faceNo], reel->item[reel->itemNo]);
            reel->faceNo = (reel->faceNo - 1) & 3;
            reel->rot -= 90.0f;
            if (++reel->itemNo >= reel->itemNum) {
                reel->itemNo = 0;
            }
        }
        if (chanceTime_IsWheelSoundOn[2] == 0) {
            chanceTime_RightWheelSound = PlaySound(0x1C8);
            chanceTime_IsWheelSoundOn[2] = 1;
            chanceTime_WheelStates.right = 1;
        }
    }
    if (chanceTime_IsRightHit == 1) {
        chanceTime_RightHitItem = chanceTime_RightItem;
        chanceTime_IsRightStopped = 1;
        chanceTime_IsRightHit = 0;
        chanceTime_IsHitReady = 0;
        chanceTime_WheelStates.right = 2;
        if (chanceTime_WheelStates.left != 1 && chanceTime_WheelStates.middle != 1) {
            HuAudFXStop(chanceTime_RightWheelSound);
        } else {
            HuAudFXStop(chanceTime_RightWheelSound);
            switch (chanceTime_WheelSpeedNo) {
            case 0:
                chanceTime_RightWheelSound = PlaySound(0x1C9);
                break;
            case 1:
                chanceTime_RightWheelSound = PlaySound(0x1CA);
                break;
            }
        }
        chanceTime_IsWheelDone[2] = 1;
        turn = HmfModelData[obj->model[1]].rotX;
        if (turn - (s32) (turn / 90.0f) * 90 >= 45.0f) {
            // The number of the item is used as the picture; the wheel in the middle uses the item itself.
            HmfAnimBankSet(reel->face[reel->faceNo], reel->itemNo);
            reel->faceNo = (reel->faceNo - 1) & 3;
            if (++reel->itemNo >= reel->itemNum) {
                reel->itemNo = 0;
            }
            HmfModelData[obj->model[1]].rotX = (s32) (HmfModelData[obj->model[1]].rotX / 90.0f + 1.0f) * 90;
        } else {
            HmfModelData[obj->model[1]].rotX = (s32) (HmfModelData[obj->model[1]].rotX / 90.0f) * 90;
        }
        if (HmfModelData[obj->model[1]].rotX >= 360.0f) {
            HmfModelData[obj->model[1]].rotX -= 360.0f;
        }
        reel->itemNo -= 2;
        if (reel->itemNo < 0) {
            reel->itemNo += reel->itemNum;
        }
        chanceTime_RightPlayer = reel->item[reel->itemNo];
        if (chanceTime_LeftPlayer == 0xFF) {
            other = ((WheelObjWork *) chanceTime_WheelObjs[0]->data)->wheel;
            other->itemNum = 3;
            if (other->itemNo >= 3) {
                other->itemNo = 0;
            }
            n = 0;
            for (i = 0; i < 4; i++) {
                if (chanceTime_RightPlayer != GwPlayer[i].character) {
                    other->item[n++] = GwPlayer[i].character;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (chanceTime_RightPlayer == GwPlayer[i].character) {
                chanceTime_RightPlayer = i;
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            if (chanceTime_RightPlayer == chanceTime_PlayerOrder[i]) {
                break;
            }
        }
        chanceTime_TradeObjNos[1] = i;
        omVibrate(chanceTime_RightPlayer, 0x14, 0, 0x14);
        switch (chanceTime_WheelSpeedNo) {
        case 0:
            PlaySound(0x1CC);
            break;
        case 1:
            PlaySound(0x1CE);
            break;
        default:
            PlaySound(0x1D0);
            break;
        }
        chanceTime_WheelSpeedNo++;
    }
    idx = reel->itemNo;
    angle = HmfModelData[obj->model[1]].rotX;
    if (angle - (s32) (angle / 90.0f) * 90 >= 45.0f) {
        next = idx + 1;
        idx = (next < reel->itemNum) ? next : 0;
        shownAngle = (s32) (angle / 90.0f + 1.0f) * 90;
    } else {
        shownAngle = (s32) (angle / 90.0f) * 90;
    }
    if (shownAngle >= 360.0f) {
        shownAngle -= 360.0f;
    }
    idx -= 2;
    if (idx < 0) {
        idx = reel->itemNum + idx;
    }
    chanceTime_RightItem = reel->item[idx];
}

// Object function: creates the wheel on the right, with the faces of the players.
void chanceTime_RightWheelInit(omObjData *obj) {
    WheelObjWork *work;
    WheelWork *reel;
    s8 i;
    s8 rnd;
    s8 faceNo;
    s8 turn;

    obj->model[0] = Hu3DModelLink(chanceTime_WheelModel);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->model[1] = ModelRead2(0x130001, 0x689);
    obj->trans.x = 140.0f;
    obj->trans.y = 230.0f;
    obj->trans.z = 1400.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.8f, 0.8f, 0.8f);
    Hu3DModelRotSet(obj->model[1], 90.0f, 0.0f, 0.0f);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 3;
    work->wheel = HuMemAllocTag(0x3C, 0x7918);
    memset(work->wheel, 0, 0x3C);
    reel = work->wheel;
    for (i = 0; i < 4; i++) {
        reel->face[i] = HmfAnimLink((s32) HmfModelData[obj->model[1]].hmf, chanceTime_FaceAnim, 0, chanceTime_FaceTexNames[i]);
        HmfAnimFlagSet(reel->face[i], 1, 1);
    }
    i = 0;
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    reel->itemNo = 2;
    reel->rot = 0;
    reel->faceNo = 2;
    do {
        reel->item[i] = GwPlayer[i].character;
        i++;
    } while (i < 4);
    reel->itemNum = 4;
    turn = rnd = guRandom() % 3;
    i = 0;
    faceNo = turn;
    do {
        rnd &= 3;
        faceNo &= 3;
        HmfAnimBankSet(reel->face[faceNo], reel->item[rnd]);
        faceNo--;
        rnd++;
        i++;
    } while (i < 4);
    reel->itemNo += turn;
    if (reel->itemNo >= reel->itemNum) {
        reel->itemNo -= reel->itemNum;
    }
    reel->faceNo = (reel->faceNo - turn) & 3;
    HmfModelData[obj->model[1]].rotX += turn * 90;
    HmfModelData[obj->model[1]].rotX = (s32) HmfModelData[obj->model[1]].rotX % 360;
    obj->func_ptr = chanceTime_RightWheelMain;
}

// The wheel on the right in Bowser's Chance Time does not turn; it always counts as hit.
void chanceTime_KoopaWheelMain(omObjData *obj) {
    if (((chanceTime_WheelHitCheck(obj, 80.0f, MgPlayerObjs[0])) != 0) && (chanceTime_IsKoopaWheelHit == 0)) {
        chanceTime_IsKoopaWheelHit = 1;
    }

    chanceTime_IsWheelDone[2] = 1;
    chanceTime_RightPlayer = 0;
}

// Object function: creates the wheel on the right in Bowser's Chance Time.
void chanceTime_KoopaWheelInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    obj->model[0] = Hu3DModelLink(chanceTime_WheelModel);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->model[1] = ModelRead2(0x130002, 0x699);
    obj->trans.x = 140.0f;
    obj->trans.y = 230.0f;
    obj->trans.z = 1400.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.8f, 0.8f, 0.8f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 3;
    work->unk_28 = HuMemAllocTag(sizeof(unkGlobalStruct_01), 0x7918);
    memset(work->unk_28, 0, sizeof(unkGlobalStruct_01));
    obj->func_ptr = &chanceTime_KoopaWheelMain;
}
