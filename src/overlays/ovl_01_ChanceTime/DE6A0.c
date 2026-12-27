// Chance Time: stars that go from one player to the other.
#include "ChanceTime.h"

// A star goes from one player to the other.
void chanceTime_StarGiveProc(void) {
    s8 objNos[2];
    Vec vec;
    f32 unused[2];
    s32 i;
    f32 angle;

    for (i = 0; i < 4; i++) {
        if (chanceTime_StarTaker == chanceTime_PlayerOrder[i]) {
            break;
        }
    }
    objNos[0] = i;
    for (i = 0; i < 4; i++) {
        if (chanceTime_StarGiver == chanceTime_PlayerOrder[i]) {
            break;
        }
    }
    objNos[1] = i;
    chanceTime_StarFrom.x = MgPlayerObjs[objNos[1]]->trans.x;
    chanceTime_StarFrom.y = MgPlayerObjs[objNos[1]]->trans.y;
    chanceTime_StarFrom.z = MgPlayerObjs[objNos[1]]->trans.z;
    chanceTime_StarTo.x = MgPlayerObjs[objNos[0]]->trans.x;
    chanceTime_StarTo.y = MgPlayerObjs[objNos[0]]->trans.y;
    chanceTime_StarTo.z = MgPlayerObjs[objNos[0]]->trans.z;
    chanceTime_StarPathFrom[0].x = chanceTime_StarFrom.x;
    chanceTime_StarPathFrom[0].y = chanceTime_StarFrom.y;
    chanceTime_StarPathFrom[0].z = chanceTime_StarFrom.z;
    chanceTime_StarPathTo[0].x = chanceTime_StarTo.x;
    chanceTime_StarPathTo[0].y = chanceTime_StarTo.y;
    chanceTime_StarPathTo[0].z = chanceTime_StarTo.z;
    vec.x = (Hu3DCameraCur->pos.x + chanceTime_StarTo.x) / 2.0f;
    vec.y = (Hu3DCameraCur->pos.y + chanceTime_StarTo.y) / 2.0f;
    vec.z = (Hu3DCameraCur->pos.z + chanceTime_StarTo.z) / 2.0f;
    MBVecDirGet(chanceTime_StarPathFrom, &vec, &chanceTime_StarPathFrom[1]);
    MBVecDirGet(chanceTime_StarPathTo, chanceTime_StarPathFrom, &chanceTime_StarPathTo[1]);
    omVibrate(chanceTime_StarGiver, 2, 2, 0x14);
    MBMusicPauseFadeDown();
    PlaySound(0x44);
    MBModelInit();
    chanceTime_StarModelObj = MBModelCreate(0x40, NULL);
    HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x, chanceTime_StarFrom.y + 200.0f, chanceTime_StarFrom.z);
    HuVecCopyXYZ(&chanceTime_StarModelObj->xScale, 0.5f, 0.5f, 0.5f);
    chanceTime_StarTrail = MBTrailCreate(chanceTime_StarModelObj, 0);
    for (i = 0; i <= 180; i += 5) {
        HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x + ((chanceTime_StarTo.x - chanceTime_StarFrom.x) * i / 180.0f), (chanceTime_StarFrom.y + 200.0f) + (sinf(i * (M_PI / 180)) * 100.0f), chanceTime_StarFrom.z + ((chanceTime_StarTo.z - chanceTime_StarFrom.z) * i / 180.0));
        chanceTime_StarModelObj->rot.x = sinf(angle = (i * 10) * (M_PI / 180));
        chanceTime_StarModelObj->rot.z = cosf(angle);
        HuPrcVSleep();
    }
    PlaySound(0x474);
    MBStatusFaceReset(chanceTime_StarTaker, 1);
    MBModelKill(chanceTime_StarModelObj);
    chanceTime_StarModelObj = NULL;
    MBTrailStop(chanceTime_StarTrail);
    chanceTime_StarTrail = NULL;
    MBVecDirGet(chanceTime_StarPathTo, &Hu3DCameraCur->pos, &chanceTime_StarPathTo[1]);
    chanceTime_IsStarTradeDone = 1;
    GwPlayer[chanceTime_StarTaker].stars++;
    GwPlayer[chanceTime_StarGiver].stars -= 1;
    HuPrcSleep(0x24);
    CharFXPlay(0x443, GwPlayer[chanceTime_StarTaker].character);
    HuPrcSleep(0x30);
    MBMusicPauseFadeUp();
    chanceTime_IsStarGiven = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Starts to give a star; returns 1 at the end.
s8 chanceTime_StarGiveStart(s8 to, s8 from) {
    if (chanceTime_IsStarGiveOn == 0) {
        chanceTime_StarTaker = to;
        chanceTime_StarGiver = from;
        chanceTime_IsStarGiven = 0;
        omAddPrcObj(&chanceTime_StarGiveProc, 0x300, 0x800, 0);
        chanceTime_IsStarGiveOn = 1;
    }
    return chanceTime_IsStarTradeDone;
}

// Both players trade all their stars.
void chanceTime_StarSwapProc(void) {
    s8 no[2];
    s8 player[2];
    Vec mid;
    f32 num[2];
    s16 stars[2];
    s16 step[2];
    FlyItem *items[2];
    FlyItem *item;
    s8 same;
    s16 count;
    s32 i;
    s32 j;
    f32 spin;

    HuPrcSleep(20);
    if (GwPlayer[chanceTime_LeftPlayer].stars == GwPlayer[chanceTime_RightPlayer].stars) {
        same = 1;
        player[0] = chanceTime_LeftPlayer;
        player[1] = chanceTime_RightPlayer;
    } else {
        same = 0;
        if (GwPlayer[chanceTime_LeftPlayer].stars < GwPlayer[chanceTime_RightPlayer].stars) {
            player[0] = chanceTime_LeftPlayer;
            player[1] = chanceTime_RightPlayer;
        } else {
            player[0] = chanceTime_RightPlayer;
            player[1] = chanceTime_LeftPlayer;
        }
    }
    stars[0] = GwPlayer[chanceTime_LeftPlayer].stars;
    stars[1] = GwPlayer[chanceTime_RightPlayer].stars;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (player[0] == chanceTime_PlayerOrder[i]) {
            break;
        }
    }
    no[0] = i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (player[1] == chanceTime_PlayerOrder[i]) {
            break;
        }
    }
    no[1] = i;
    chanceTime_StarFrom.x = MgPlayerObjs[no[1]]->trans.x;
    chanceTime_StarFrom.y = MgPlayerObjs[no[1]]->trans.y;
    chanceTime_StarFrom.z = MgPlayerObjs[no[1]]->trans.z;
    chanceTime_StarTo.x = MgPlayerObjs[no[0]]->trans.x;
    chanceTime_StarTo.y = MgPlayerObjs[no[0]]->trans.y;
    chanceTime_StarTo.z = MgPlayerObjs[no[0]]->trans.z;
    chanceTime_StarPathFrom[0].x = chanceTime_StarFrom.x;
    chanceTime_StarPathFrom[0].y = chanceTime_StarFrom.y;
    chanceTime_StarPathFrom[0].z = chanceTime_StarFrom.z;
    chanceTime_StarPathTo[0].x = chanceTime_StarTo.x;
    chanceTime_StarPathTo[0].y = chanceTime_StarTo.y;
    chanceTime_StarPathTo[0].z = chanceTime_StarTo.z;
    mid.x = (Hu3DCameraCur->pos.x + chanceTime_StarTo.x) / 2.0f;
    mid.y = (Hu3DCameraCur->pos.y + chanceTime_StarTo.y) / 2.0f;
    mid.z = (Hu3DCameraCur->pos.z + chanceTime_StarTo.z) / 2.0f;
    MBVecDirGet(&chanceTime_StarPathFrom[0], &mid, &chanceTime_StarPathFrom[1]);
    MBVecDirGet(&chanceTime_StarPathTo[0], &chanceTime_StarPathFrom[0], &chanceTime_StarPathTo[1]);
    for (i = 0; i < chanceTime_SwapStarNums[0]; i++) {
        chanceTime_FlyItems[i].model = chanceTime_TradeObj->model[i + 21];
        chanceTime_FlyItems[i].pos.x = MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.x;
        chanceTime_FlyItems[i].pos.y = MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.y + 140.0f;
        chanceTime_FlyItems[i].pos.z = MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.z;
        chanceTime_FlyItems[i].height = 0.0f;
        chanceTime_FlyItems[i].angle = 0.0f;
        chanceTime_FlyItems[i].active = 1;
        chanceTime_FlyItems[i].done = 0;
    }
    for (i = 0; i < chanceTime_SwapStarNums[1]; i++) {
        chanceTime_FlyItems[chanceTime_SwapStarNums[0] + i].model = chanceTime_TradeObj->model[chanceTime_SwapStarNums[0] + i + 21];
        chanceTime_FlyItems[chanceTime_SwapStarNums[0] + i].pos.x = MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.x;
        chanceTime_FlyItems[chanceTime_SwapStarNums[0] + i].pos.y = MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.y + 140.0f;
        chanceTime_FlyItems[chanceTime_SwapStarNums[0] + i].pos.z = MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.z;
        chanceTime_FlyItems[chanceTime_SwapStarNums[0] + i].height = 0.0f;
        chanceTime_FlyItems[chanceTime_SwapStarNums[0] + i].angle = 0.0f;
        chanceTime_FlyItems[chanceTime_SwapStarNums[0] + i].active = 1;
        chanceTime_FlyItems[chanceTime_SwapStarNums[0] + i].done = 0;
    }
    num[0] = num[1] = 0.0f;
    if (GwPlayer[chanceTime_LeftPlayer].stars <= chanceTime_SwapStarNums[0]) {
        step[0] = 1;
    } else {
        step[0] = GwPlayer[chanceTime_LeftPlayer].stars / chanceTime_SwapStarNums[0];
    }
    if (GwPlayer[chanceTime_RightPlayer].stars <= chanceTime_SwapStarNums[1]) {
        step[1] = 1;
    } else {
        step[1] = GwPlayer[chanceTime_RightPlayer].stars / chanceTime_SwapStarNums[1];
    }
    if (same != 1) {
        omVibrate(player[1], 30, 0, 30);
    }
    items[0] = chanceTime_FlyItems;
    items[1] = &chanceTime_FlyItems[chanceTime_SwapStarNums[0]];
    do {
        count = 0;
        for (j = 0; j < 2; j++) {
            item = items[j];
            for (i = 0; i < (s32)num[j]; i++) {
                if (item[i].done == 0) {
                    if (item[i].active == 1) {
                        Hu3DModelAttrChange(item[i].model, HU3D_ATTR_DISPOFF, 0);
                        item[i].pos.y += 10.0f;
                        if (item[i].pos.y >= MgPlayerObjs[no[j]]->trans.y + 200.0f) {
                            item[i].done = 1;
                        }
                        Hu3DModelPosSet(item[i].model, item[i].pos.x, item[i].pos.y, item[i].pos.z);
                        Hu3DModelRotSet(item[i].model, 90.0f, 0.0f, 0.0f);
                    }
                } else {
                    count++;
                }
            }
            GwPlayer[chanceTime_LeftPlayer].stars -= step[0];
            GwPlayer[chanceTime_RightPlayer].stars -= step[1];
            if (GwPlayer[chanceTime_LeftPlayer].stars < 0) {
                GwPlayer[chanceTime_LeftPlayer].stars = 0;
            }
            if (GwPlayer[chanceTime_RightPlayer].stars < 0) {
                GwPlayer[chanceTime_RightPlayer].stars = 0;
            }
            num[j] += 0.4;
            if ((s32)num[j] > chanceTime_SwapStarNums[j]) {
                num[j] = chanceTime_SwapStarNums[j];
            }
        }
        HuPrcVSleep();
    } while (count < chanceTime_SwapStarNums[0] + chanceTime_SwapStarNums[1]);
    GwPlayer[chanceTime_LeftPlayer].stars = 0;
    GwPlayer[chanceTime_RightPlayer].stars = 0;
    HuPrcSleep(20);
    if (same == 0) {
        i = 0;
        MBMusicPauseFadeDown();
        PlaySound(0x44);
        MBModelInit();
        chanceTime_StarModelObj = MBModelCreate(64, NULL);
        HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x, chanceTime_StarFrom.y + 200.0f, chanceTime_StarFrom.z);
        HuVecCopyXYZ(&chanceTime_StarModelObj->xScale, 0.5f, 0.5f, 0.5f);
        chanceTime_StarTrail = MBTrailCreate(chanceTime_StarModelObj, 0);
        for (; i < chanceTime_SwapStarNums[0] + chanceTime_SwapStarNums[1]; i++) {
            Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (chanceTime_SwapStarNums[0] != 0 && chanceTime_SwapStarNums[1] != 0) {
            Hu3DModelAttrChange(chanceTime_FlyItems[0].model, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelRotSet(chanceTime_FlyItems[0].model, 90.0f, 0.0f, 0.0f);
        }
        spin = 0.0f;
        for (i = 0; i < 181; i += 5) {
            HuVecCopyXYZ(&chanceTime_StarModelObj->coords, chanceTime_StarFrom.x + (chanceTime_StarTo.x - chanceTime_StarFrom.x) * i / 180.0f, chanceTime_StarFrom.y + 200.0f + sinf(i * (M_PI / 180)) * 100.0f, chanceTime_StarFrom.z + (chanceTime_StarTo.z - chanceTime_StarFrom.z) * i / 180.0);
            Hu3DModelPosSet(chanceTime_FlyItems[0].model, chanceTime_StarTo.x + (chanceTime_StarFrom.x - chanceTime_StarTo.x) * i / 180.0f, chanceTime_StarTo.y + 200.0f + sinf(i * (M_PI / 180)) * 50.0f, chanceTime_StarTo.z + (chanceTime_StarFrom.z - chanceTime_StarTo.z) * i / 180.0);
            spin += 20.0f;
            Hu3DModelRotSet(chanceTime_FlyItems[0].model, 90.0f, spin, 0.0f);
            chanceTime_StarModelObj->rot.x = sinf(i * 10 * (M_PI / 180));
            chanceTime_StarModelObj->rot.z = cosf(i * 10 * (M_PI / 180));
            HuPrcVSleep();
        }
        PlaySound(0x474);
        MBStatusFaceReset(player[0], 1);
        MBModelKill(chanceTime_StarModelObj);
        chanceTime_StarModelObj = NULL;
        MBTrailStop(chanceTime_StarTrail);
        chanceTime_StarTrail = NULL;
        if (chanceTime_SwapStarNums[0] != 0 && chanceTime_SwapStarNums[1] != 0) {
            Hu3DModelAttrChange(chanceTime_FlyItems[0].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        MBVecDirGet(&chanceTime_StarPathTo[0], &Hu3DCameraCur->pos, &chanceTime_StarPathTo[1]);
        chanceTime_IsStarTradeDone = 1;
        GwPlayer[chanceTime_LeftPlayer].stars = stars[1];
        GwPlayer[chanceTime_RightPlayer].stars = stars[0];
        HuPrcSleep(36);
        CharFXPlay(0x443, GwPlayer[player[0]].character);
        HuPrcSleep(48);
        MBMusicPauseFadeUp();
    } else {
        for (i = 0; i < chanceTime_SwapStarNums[0] + chanceTime_SwapStarNums[1]; i++) {
            Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelRotSet(chanceTime_FlyItems[i].model, 90.0f, 0.0f, 0.0f);
        }
        spin = 0.0f;
        for (i = 0; i < 181; i += 5) {
            Hu3DModelPosSet(chanceTime_FlyItems[0].model, chanceTime_StarFrom.x + (chanceTime_StarTo.x - chanceTime_StarFrom.x) * i / 180.0f, chanceTime_StarFrom.y + 200.0f + sinf(i * (M_PI / 180)) * 100.0f, chanceTime_StarFrom.z + (chanceTime_StarTo.z - chanceTime_StarFrom.z) * i / 180.0);
            Hu3DModelPosSet(chanceTime_FlyItems[1].model, chanceTime_StarTo.x + (chanceTime_StarFrom.x - chanceTime_StarTo.x) * i / 180.0f, chanceTime_StarTo.y + 200.0f + sinf(i * (M_PI / 180)) * 50.0f, chanceTime_StarTo.z + (chanceTime_StarFrom.z - chanceTime_StarTo.z) * i / 180.0);
            Hu3DModelRotSet(chanceTime_FlyItems[0].model, 90.0f, spin, 0.0f);
            spin += 20.0f;
            Hu3DModelRotSet(chanceTime_FlyItems[1].model, 90.0f, spin, 0.0f);
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelRotSet(chanceTime_FlyItems[i].model, 90.0f, 0.0f, 0.0f);
        }
        chanceTime_IsStarTradeDone = 1;
        GwPlayer[chanceTime_LeftPlayer].stars = stars[1];
        GwPlayer[chanceTime_RightPlayer].stars = stars[0];
        HuPrcSleep(36);
        HuPrcSleep(48);
    }
    chanceTime_IsStarGiven = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Starts to trade all stars, at most 10 are shown for each player; returns 1 at the end.
s32 chanceTime_StarSwapStart(s16 left, s16 right) {
    if (chanceTime_IsStarSwapOn == 0) {
        chanceTime_SwapStarNums[0] = left;
        chanceTime_SwapStarNums[1] = right;
        chanceTime_IsStarGiven = 0;
        omAddPrcObj(chanceTime_StarSwapProc, 0x300, 0x800, 0);
        chanceTime_IsStarSwapOn = 1;
    }
    return chanceTime_IsStarTradeDone;
}
