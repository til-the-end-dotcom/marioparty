// Teetering Towers: the camera and the start scene.
#include "common.h"
#include "TeeteringTowers.h"

f32 teeteringTowers_StartZ = 0.0f; // not used

CameraKey teeteringTowers_StartPath[] = {
    { 300.0f, 0.0f, 0.0f, -777.0f, 425.0f, 0.0f, 0.0f, 60.0f, 0 },
    { 2000.0f, 0.0f, 251.0f, -1477.0f, 305.0f, 0.0f, 0.0f, 3.0f, 0 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

CameraKey *teeteringTowers_StartPathTop = teeteringTowers_StartPath;
s32 D_800FAE44_TeeteringTowers = 0;
f32 teeteringTowers_CameraFov = 15.0f;
s32 teeteringTowers_LightTime = 0;
s32 teeteringTowers_StartStep = 0;
s32 teeteringTowers_StartTime = 0;
f32 teeteringTowers_StartRate = 0.0f;
CameraKey *teeteringTowers_StartKey = teeteringTowers_StartPath;
s32 teeteringTowers_StartKeyNo = 0;

CameraKey2 teeteringTowers_WinPath[] = { // also used when the player falls
    { 2000.0f, 0.0f, 251.0f, -1477.0f, 305.0f, 0.0f, 0.0f, 30.0f, 2 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

f32 teeteringTowers_WinRate = 0.0f;
CameraKey2 *teeteringTowers_WinKey = teeteringTowers_WinPath;
s32 teeteringTowers_WinKeyNo = 0;
s32 teeteringTowers_IsWinPathEnd = 0;

CameraKey2 teeteringTowers_FallPath[] = { // not used, the fall uses WinPath
    { 2000.0f, 0.0f, 251.0f, -1477.0f, 305.0f, 0.0f, 0.0f, 60.0f, 2 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

f32 teeteringTowers_FallRate = 0.0f;
CameraKey2 *teeteringTowers_FallKey = teeteringTowers_WinPath;
s32 teeteringTowers_FallKeyNo = 0;
s32 teeteringTowers_FallTime = 0;

CameraKey3 teeteringTowers_FollowPath[] = {
    { 2000.0f, 0.0f, 251.0f, -1477.0f, 305.0f, 0.0f, 0.0f, 30.0f, 0x2000000 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

f32 teeteringTowers_FollowRate = 0.0f;
CameraKey3 *teeteringTowers_FollowKey = teeteringTowers_FollowPath;
s32 teeteringTowers_FollowKeyNo = 0;

// Clears the camera variable.
void teeteringTowers_CameraWorkInit(void) {
    teeteringTowers_StartZ = 0.0f;
}

// Adds up the length of the camera flight at the start, but does not use it.
void teeteringTowers_StartPathInit(void) {
    s32 i;
    f32 time;

    time = 0.0f;
    teeteringTowers_StartPathTop = teeteringTowers_StartPath;
    D_800FAE44_TeeteringTowers = 0;
    for (i = 0; teeteringTowers_StartPath[i].centerY > 0.0f; i++) {
        time += teeteringTowers_StartPath[i].centerY;
    }
    MgPlayStatGameSet();
}

// The part of PlayerWork that StartMain uses.
typedef struct StartWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x16];
    /* 0x56 */ s8 port;
} StartWork;

// The start scene: the player looks around and the camera moves behind. Returns 1 at the end.
s32 teeteringTowers_StartMain(void) {
    CameraView view;
    StartWork *work;
    f32 rate;
    s32 port;

    work = teeteringTowers_PlayerObj->data;
    port = work->port;
    if (teeteringTowers_StartStep < 4) {
        teeteringTowers_CameraPathGet(teeteringTowers_StartRate, teeteringTowers_StartKey, &view);
        CZoom = view.zoom;
        CRot.x = view.rotX;
        CRot.y = view.rotY;
        CRot.z = view.rotZ;
        Center.x = view.centerX;
        Center.y = view.centerY;
        Center.z = view.centerZ;
    }
    if (teeteringTowers_StartStep >= 3) {
        teeteringTowers_LightTime++;
        if (teeteringTowers_LightTime < 31) {
            rate = teeteringTowers_LightTime / 30.0f;
            HmfLightColorSet(2, rate * 255.0f, rate * 255.0f, rate * 140.0f);
            HmfLightColorSet(3, rate * 175.0f, rate * 175.0f, rate * 255.0f);
        }
    }
    if (teeteringTowers_StartStep == 0) {
        Hu3DModelAttrChange(teeteringTowers_PlayerObj->model[1], 4, 4);
        ContStkX[port] = sindf(90.0f) * 60.0f;
        ContStkY[port] = -(cosdf(90.0f) * 60.0f);
        ContBtn[port] &= 0x1FFF;
        ContBtnTrg[port] &= 0x1FFF;
        if (teeteringTowers_StartTime == 15) {
            PlayMusic(0x1C);
        }
        if (teeteringTowers_StartTime >= 40) {
            teeteringTowers_StartTime = 0;
            teeteringTowers_StartStep++;
        }
    } else if (teeteringTowers_StartStep == 1) {
        Hu3DModelAttrChange(teeteringTowers_PlayerObj->model[1], 4, 4);
        ContStkX[port] = sindf(270.0f) * 60.0f / 2.0f;
        ContStkY[port] = -(cosdf(270.0f) * 60.0f) / 2.0f;
        ContBtn[port] &= 0x1FFF;
        ContBtnTrg[port] &= 0x1FFF;
        if (teeteringTowers_StartTime >= 27) {
            teeteringTowers_StartTime = 0;
            teeteringTowers_StartStep += 2;
        }
    } else if (teeteringTowers_StartStep == 2) {
    } else if (teeteringTowers_StartStep == 3) {
        Hu3DModelAttrChange(teeteringTowers_PlayerObj->model[1], 4, 0);
        teeteringTowers_IsBackMoving = 1;
        ContStkX[port] = sindf(180.0f) * 60.0f / 5.0f;
        ContStkY[port] = -(cosdf(180.0f) * 60.0f) / 5.0f;
        ContBtn[port] &= 0x1FFF;
        ContBtnTrg[port] &= 0x1FFF;
        teeteringTowers_PlayerObj->trans.x = 0.0f;
        teeteringTowers_PlayerObj->trans.y = 51.0f;
        teeteringTowers_PlayerObj->trans.z = -977.0f;
        work->angle = 180.0f;
        teeteringTowers_StartRate += 1.0f / teeteringTowers_StartKey->time;
        teeteringTowers_CameraFov += 0.5f;
        if (teeteringTowers_CameraFov > 40.0f) {
            teeteringTowers_CameraFov = 40.0f;
        }
        Hu3DCamSetPerspective(0, teeteringTowers_CameraFov, 80.0f, 8000.0f);
        if (teeteringTowers_StartRate >= 1.0f) {
            teeteringTowers_StartRate = 0.0f;
            teeteringTowers_StartKey++;
            teeteringTowers_StartKeyNo++;
            if (teeteringTowers_StartKey[1].zoom <= 0.0f) {
                teeteringTowers_StartKey = &teeteringTowers_StartPath;
                teeteringTowers_StartKeyNo = 0;
                teeteringTowers_StartTime = 0;
                teeteringTowers_StartStep = 7;
                teeteringTowers_IsBackMoving = 0;
            }
        }
    } else if (teeteringTowers_StartStep == 4) {
        ContStkX[port] = sindf(180.0f) * 60.0f;
        ContStkY[port] = -(cosdf(180.0f) * 60.0f);
        ContBtn[port] &= 0x1FFF;
        ContBtnTrg[port] &= 0x1FFF;
        teeteringTowers_CameraMain();
        if (teeteringTowers_StartTime >= 45) {
            teeteringTowers_StartTime = 0;
            teeteringTowers_StartStep++;
        }
    } else if (teeteringTowers_StartStep == 5) {
        ContStkX[port] = sindf(180.0f) * 60.0f;
        ContStkY[port] = -(cosdf(180.0f) * 60.0f);
        ContBtn[port] &= 0x1FFF;
        ContBtnTrg[port] &= 0x1FFF;
        ContBtn[port] |= 0x8000;
        ContBtnTrg[port] |= 0x8000;
        teeteringTowers_CameraMain();
        if (teeteringTowers_StartTime >= 20) {
            teeteringTowers_StartTime = 0;
            teeteringTowers_StartStep++;
        }
    } else if (teeteringTowers_StartStep != 6) {
        if (teeteringTowers_StartStep == 7) {
            ContStkX[port] = 0;
            ContStkY[port] = 0;
            ContBtn[port] &= 0x1FFF;
            ContBtnTrg[port] &= 0x1FFF;
            teeteringTowers_CameraMain();
            if (teeteringTowers_StartTime >= 15) {
                teeteringTowers_StartTime = 0;
                teeteringTowers_StartStep++;
                return 1;
            }
        }
    } else {
        ContStkX[port] = sindf(180.0f) * 60.0f;
        ContStkY[port] = -(cosdf(180.0f) * 60.0f);
        ContBtn[port] &= 0x1FFF;
        ContBtnTrg[port] &= 0x1FFF;
        teeteringTowers_CameraMain();
        if (teeteringTowers_StartTime >= 5) {
            teeteringTowers_StartTime = 0;
            teeteringTowers_StartStep++;
        }
    }
    MgPlayerMain(teeteringTowers_PlayerObj);
    teeteringTowers_StartTime++;
    return 0;
}

// Sets the way of the camera to the winner.
void teeteringTowers_WinPathSet(void) {
    teeteringTowers_WinPath[0].centerX = Center.x;
    teeteringTowers_WinPath[0].centerY = Center.y;
    teeteringTowers_WinPath[0].centerZ = Center.z;
    teeteringTowers_WinPath[0].rotX = CRot.x;
    teeteringTowers_WinPath[0].rotY = CRot.y;
    teeteringTowers_WinPath[0].rotZ = CRot.z;
    teeteringTowers_WinPath[0].zoom = CZoom;
    teeteringTowers_WinPath[1].zoom = 350.0f;
    teeteringTowers_WinPath[1].centerX = teeteringTowers_PlayerObj->trans.x;
    teeteringTowers_WinPath[1].centerY = teeteringTowers_PlayerObj->trans.y + 60.0f;
    teeteringTowers_WinPath[1].centerZ = teeteringTowers_PlayerObj->trans.z;
    teeteringTowers_WinPath[1].rotX = 350.0f;
    teeteringTowers_WinPath[1].rotY = CRot.y;
    teeteringTowers_WinPath[1].rotZ = CRot.z;
    teeteringTowers_WinPath[1].time = 15.0f;
}

// Moves the camera and the light to the winner. Returns 1 at the end.
s32 teeteringTowers_WinCameraMain(void) {
    CameraKey2 *key;

    if (teeteringTowers_IsWinPathEnd == 1) {
        return 1;
    }
    if (teeteringTowers_WinRate == 0.0) {
        teeteringTowers_WinPathSet();
    }
    key = teeteringTowers_WinKey;
    CZoom = ((1.0f - teeteringTowers_WinRate) * key->zoom) + (key[1].zoom * teeteringTowers_WinRate);
    CRot.x = ((1.0f - teeteringTowers_WinRate) * key->rotX) + (key[1].rotX * teeteringTowers_WinRate);
    CRot.y = ((1.0f - teeteringTowers_WinRate) * key->rotY) + (key[1].rotY * teeteringTowers_WinRate);
    CRot.z = ((1.0f - teeteringTowers_WinRate) * key->rotZ) + (key[1].rotZ * teeteringTowers_WinRate);
    Center.x = ((1.0f - teeteringTowers_WinRate) * key->centerX) + (key[1].centerX * teeteringTowers_WinRate);
    Center.y = ((1.0f - teeteringTowers_WinRate) * key->centerY) + (key[1].centerY * teeteringTowers_WinRate);
    Center.z = ((1.0f - teeteringTowers_WinRate) * key->centerZ) + (key[1].centerZ * teeteringTowers_WinRate);
    HmfLightDirSet(2, ((1.0f - teeteringTowers_WinRate) * 0.0f) + (teeteringTowers_WinRate * 0.0f), ((1.0f - teeteringTowers_WinRate) * 100.0f) + (teeteringTowers_WinRate * 130.0f), ((1.0f - teeteringTowers_WinRate) * 65.0f) + (teeteringTowers_WinRate * 40.0f));
    HmfLightColorSet(2, (((1.0f - teeteringTowers_WinRate) * 255.0f) + (teeteringTowers_WinRate * 255.0f)), (((1.0f - teeteringTowers_WinRate) * 255.0f) + (teeteringTowers_WinRate * 255.0f)), (((1.0f - teeteringTowers_WinRate) * 140.0f) + (teeteringTowers_WinRate * 170.0f)));
    HmfLightDirSet(3, ((1.0f - teeteringTowers_WinRate) * 0.0f) + (teeteringTowers_WinRate * 0.0f), ((1.0f - teeteringTowers_WinRate) * -35.0f) + (teeteringTowers_WinRate * -116.0f), ((1.0f - teeteringTowers_WinRate) * 114.0f) + (teeteringTowers_WinRate * 29.0f));
    HmfLightColorSet(3, (((1.0f - teeteringTowers_WinRate) * 175.0f) + (teeteringTowers_WinRate * 200.0f)), (((1.0f - teeteringTowers_WinRate) * 175.0f) + (teeteringTowers_WinRate * 240.0f)), (((1.0f - teeteringTowers_WinRate) * 255.0f) + (teeteringTowers_WinRate * 255.0f)));
    teeteringTowers_WinRate += 1.0f / teeteringTowers_WinKey->time;
    if (teeteringTowers_WinRate >= 1.0f) {
        teeteringTowers_WinRate = 0.0f;
        teeteringTowers_WinKey++;
        teeteringTowers_WinKeyNo++;
        if (teeteringTowers_WinKey[1].zoom <= 0.0f) {
            teeteringTowers_WinKey = teeteringTowers_WinPath;
            teeteringTowers_WinKeyNo = 0;
            teeteringTowers_IsWinPathEnd = 1;
            return 1;
        }
    }
    return 0;
}

// Sets the way of the camera to a view from above.
void teeteringTowers_FallPathSet(void) {
    teeteringTowers_WinPath[0].centerX = Center.x;
    teeteringTowers_WinPath[0].centerY = Center.y;
    teeteringTowers_WinPath[0].centerZ = Center.z;
    teeteringTowers_WinPath[0].rotX = CRot.x;
    teeteringTowers_WinPath[0].rotY = CRot.y;
    teeteringTowers_WinPath[0].rotZ = CRot.z;
    teeteringTowers_WinPath[0].zoom = CZoom;
    teeteringTowers_WinPath[1].zoom = 2000.0f;
    teeteringTowers_WinPath[1].centerX = teeteringTowers_PlayerObj->trans.x;
    teeteringTowers_WinPath[1].centerY = teeteringTowers_PlayerObj->trans.y;
    teeteringTowers_WinPath[1].centerZ = teeteringTowers_PlayerObj->trans.z;
    teeteringTowers_WinPath[1].rotX = 270.0f;
    teeteringTowers_WinPath[1].rotY = 0.0f;
    teeteringTowers_WinPath[1].rotZ = 0.0f;
    teeteringTowers_WinPath[1].time = 3.0f;
}

// Moves the camera to a view from above when the player falls. Returns 1 at the end.
s32 teeteringTowers_FallCameraMain(void) {
    CameraKey2 *lastKey;
    CameraKey2 *key;
    f32 rest;

    if (teeteringTowers_FallRate == 0.0) {
        teeteringTowers_FallPathSet();
    }
    key = teeteringTowers_FallKey;
    rest = 1.0f - teeteringTowers_FallRate;
    CZoom = (rest * teeteringTowers_FallKey->zoom) + (key[1].zoom * teeteringTowers_FallRate);
    CRot.x = (rest * teeteringTowers_FallKey->rotX) + (teeteringTowers_FallKey[1].rotX * teeteringTowers_FallRate);
    CRot.y = (rest * teeteringTowers_FallKey->rotY) + (teeteringTowers_FallKey[1].rotY * teeteringTowers_FallRate);
    CRot.z = (rest * teeteringTowers_FallKey->rotZ) + (teeteringTowers_FallKey[1].rotZ * teeteringTowers_FallRate);
    Center.x = (rest * teeteringTowers_FallKey->centerX) + (teeteringTowers_FallKey[1].centerX * teeteringTowers_FallRate);
    Center.y = (rest * teeteringTowers_FallKey->centerY) + (teeteringTowers_FallKey[1].centerY * teeteringTowers_FallRate);
    Center.z = (rest * teeteringTowers_FallKey->centerZ) + (teeteringTowers_FallKey[1].centerZ * teeteringTowers_FallRate);
    teeteringTowers_FallRate += 1.0f / teeteringTowers_FallKey->time;
    if (teeteringTowers_FallTime == 0xA) {
        HuAudSeqFadeOut(0x28);
    }
    if (teeteringTowers_FallRate >= 1.0f) {
        teeteringTowers_FallRate = 0.0f;
        lastKey = teeteringTowers_FallKey;
        teeteringTowers_FallKey = lastKey + 1;
        teeteringTowers_FallKeyNo++;
        if (lastKey[2].zoom <= 0.0f) {
            teeteringTowers_FallKey = teeteringTowers_WinPath;
            teeteringTowers_FallKeyNo = 0;
            return 1;
        }
    }
    teeteringTowers_FallTime++;
    return 0;
}

// Sets up the camera.
void teeteringTowers_CameraInit(void) {
    u8 view;

    teeteringTowers_IsFollowing = 0;
    teeteringTowers_StartZ = -977.0f;
    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 15.0f, 80.0f, 8000.0f);
    Center.x = teeteringTowers_StartPath[0].centerX;
    Center.y = teeteringTowers_StartPath[0].centerY;
    Center.z = teeteringTowers_StartPath[0].centerZ;
    CRot.x = teeteringTowers_StartPath[0].rotX;
    CRot.y = teeteringTowers_StartPath[0].rotY;
    CRot.z = teeteringTowers_StartPath[0].rotZ;
    CZoom = teeteringTowers_StartPath[0].zoom;
}

// Sets the way of the camera to the tower on which the player stands.
void teeteringTowers_FollowPathSet(void) {
    s32 floorNo;

    floorNo = ((s8 *) teeteringTowers_PlayerObj->data)[0x53];
    teeteringTowers_FollowPath[0].centerX = Center.x;
    teeteringTowers_FollowPath[0].centerY = Center.y;
    teeteringTowers_FollowPath[0].centerZ = Center.z;
    teeteringTowers_FollowPath[0].rotX = CRot.x;
    teeteringTowers_FollowPath[0].rotY = CRot.y;
    teeteringTowers_FollowPath[0].rotZ = CRot.z;
    teeteringTowers_FollowPath[0].zoom = CZoom;
    teeteringTowers_FollowPath[1].centerX = MgFloorObjs[floorNo]->trans.x + 0.0f;
    teeteringTowers_FollowPath[1].centerY = MgFloorObjs[floorNo]->trans.y + 200.0f;
    teeteringTowers_FollowPath[1].centerZ = MgFloorObjs[floorNo]->trans.z + -500.0f;
    teeteringTowers_FollowPath[1].rotX = CRot.x;
    teeteringTowers_FollowPath[1].rotY = CRot.y;
    teeteringTowers_FollowPath[1].rotZ = CRot.z;
    teeteringTowers_FollowPath[1].zoom = CZoom;
    teeteringTowers_FollowPath[1].time = 5.0f;
}

// Moves the camera to the tower in 5 frames. Returns 1 at the end.
s32 teeteringTowers_FollowCameraMain(void) {
    CameraKey3 *key;
    f32 rest;

    if (teeteringTowers_FollowRate == 0.0) {
        teeteringTowers_FollowPathSet();
    }
    key = teeteringTowers_FollowKey;
    rest = 1.0f - teeteringTowers_FollowRate;
    CZoom = (rest * key->zoom) + (key[1].zoom * teeteringTowers_FollowRate);
    CRot.x = (rest * key->rotX) + (key[1].rotX * teeteringTowers_FollowRate);
    CRot.y = (rest * key->rotY) + (key[1].rotY * teeteringTowers_FollowRate);
    CRot.z = (rest * key->rotZ) + (key[1].rotZ * teeteringTowers_FollowRate);
    Center.x = (rest * key->centerX) + (key[1].centerX * teeteringTowers_FollowRate);
    Center.y = (rest * key->centerY) + (key[1].centerY * teeteringTowers_FollowRate);
    Center.z = (rest * key->centerZ) + (key[1].centerZ * teeteringTowers_FollowRate);
    teeteringTowers_FollowRate = (1.0f / key->time) + teeteringTowers_FollowRate;
    if (teeteringTowers_FollowRate >= 1.0f) {
        teeteringTowers_FollowRate = 0.0f;
        teeteringTowers_FollowKey = key + 1;
        teeteringTowers_FollowKeyNo++;
        if (key[2].zoom <= 0.0f) {
            teeteringTowers_FollowKey = teeteringTowers_FollowPath;
            teeteringTowers_FollowKeyNo = 0;
            return 1;
        }
    }
    return 0;
}

// Lets the camera follow the player.
void teeteringTowers_CameraMain(void) {
    s32 temp_s0;

    if (teeteringTowers_GameStep == 2) {
        temp_s0 = teeteringTowers_IsFollowing;
        if ((temp_s0 == 1) && (teeteringTowers_FollowCameraMain() == temp_s0)) {
            teeteringTowers_IsFollowing = 0;
        }
    } else if (teeteringTowers_GameStep == 3) {
        temp_s0 = teeteringTowers_IsFollowing;
        if ((temp_s0 == 1) && (teeteringTowers_FollowCameraMain() == temp_s0)) {
            teeteringTowers_IsFollowing = 0;
        }
    } else {
        Center.x = teeteringTowers_PlayerObj->trans.x + 0.0f;
        Center.y = teeteringTowers_PlayerObj->trans.y + 200.0f;
        Center.z = teeteringTowers_PlayerObj->trans.z + -500.0f;
    }
}

// Calculates a point of a camera flight, a curve through three keys. rate runs from 0 to 1.
void teeteringTowers_CameraPathGet(f32 rate, CameraKey *key, CameraView *view) {
    f32 weight2;
    f32 weight0;
    f32 weight1;

    weight0 = ((1.0f - rate) * (1.0f - rate)) / 2.0f;
    weight1 = ((1.0f - rate) * rate) + 0.5f;
    weight2 = (rate * rate) / 2.0f;
    if (key[2].zoom < 0.0f) {
        view->zoom = (weight0 * key->zoom) + (weight1 * key[1].zoom) + (weight2 * key[1].zoom);
        view->rotX = (weight0 * key->rotX) + (weight1 * key[1].rotX) + (weight2 * key[1].rotX);
        view->rotY = (weight0 * key->rotY) + (weight1 * key[1].rotY) + (weight2 * key[1].rotY);
        view->rotZ = (weight0 * key->rotZ) + (weight1 * key[1].rotZ) + (weight2 * key[1].rotZ);
        view->centerX = (weight0 * key->centerX) + (weight1 * key[1].centerX) + (weight2 * key[1].centerX);
        view->centerY = (weight0 * key->centerY) + (weight1 * key[1].centerY) + (weight2 * key[1].centerY);
        view->centerZ = (weight0 * key->centerZ) + (weight1 * key[1].centerZ) + (weight2 * key[1].centerZ);
        return;
    }
    view->zoom = (weight0 * key->zoom) + (weight1 * key[1].zoom) + (weight2 * key[2].zoom);
    view->rotX = (weight0 * key->rotX) + (weight1 * key[1].rotX) + (weight2 * key[2].rotX);
    view->rotY = (weight0 * key->rotY) + (weight1 * key[1].rotY) + (weight2 * key[2].rotY);
    view->rotZ = (weight0 * key->rotZ) + (weight1 * key[1].rotZ) + (weight2 * key[2].rotZ);
    view->centerX = (weight0 * key->centerX) + (weight1 * key[1].centerX) + (weight2 * key[2].centerX);
    view->centerY = (weight0 * key->centerY) + (weight1 * key[1].centerY) + (weight2 * key[2].centerY);
    view->centerZ = (weight0 * key->centerZ) + (weight1 * key[1].centerZ) + (weight2 * key[2].centerZ);
}
