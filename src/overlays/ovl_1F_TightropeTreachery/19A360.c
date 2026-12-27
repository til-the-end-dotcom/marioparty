// Tightrope Treachery, helpers: camera, leaving the game early, the area of the three, and random numbers.
#include "common.h"
#include "TightropeTreachery.h"

extern f32 tightropeTreachery_CameraZoom;
extern f32 tightropeTreachery_CameraRotY;
extern f32 tightropeTreachery_CameraRotZ;
extern f32 tightropeTreachery_CameraX;
extern s8 tightropeTreachery_IsShaking;
extern s16 tightropeTreachery_ShakeTimer;
extern Vec2f tightropeTreachery_ShakeOfs[4];
extern s8 tightropeTreachery_IsExitStarted;
extern s8 tightropeTreachery_StickNo;
extern s8 tightropeTreachery_StickXs[8];
extern s8 tightropeTreachery_StickYs[8];
extern u16 tightropeTreachery_WalkerLastButtons;
extern s32 tightropeTreachery_RandSeed;

s8 tightropeTreachery_IsAreaMoving = 0; // the three follow the camera
s8 tightropeTreachery_IsShaking = 0;
s16 tightropeTreachery_ShakeTimer = 0;
f32 tightropeTreachery_AreaZ = 0.0f;

Vec2f tightropeTreachery_ShakeOfs[] = {
    { 10.0f, 10.0f },
    { -10.0f, 10.0f },
    { 10.0f, -10.0f },
    { -10.0f, -10.0f },
};

s8 tightropeTreachery_IsExitStarted = 0;
s8 tightropeTreachery_StickXs[8] = { 0 };
s8 tightropeTreachery_StickYs[8] = { 0 };
s8 tightropeTreachery_StickNo = 0;
u16 tightropeTreachery_WalkerLastButtons = 0;
s32 tightropeTreachery_RandSeed = 0;

// Sets the camera and its goal.
void tightropeTreachery_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoom = tightropeTreachery_CameraZoom = zoom;
    CRot.x = tightropeTreachery_CameraRotX = rotX;
    CRot.y = tightropeTreachery_CameraRotY = rotY;
    CRot.z = tightropeTreachery_CameraRotZ = rotZ;
    Center.x = tightropeTreachery_CameraX = x;
    Center.y = tightropeTreachery_CameraY = y;
    Center.z = tightropeTreachery_CameraZ = z;
}

// Moves the camera, and shakes it when a ball hits the rope.
void tightropeTreachery_CameraMain(void) {
    f32 shakeX;
    f32 shakeY;

    if (tightropeTreachery_IsShaking == 1) {
        shakeX = tightropeTreachery_ShakeOfs[tightropeTreachery_ShakeTimer & 3].x;
        shakeY = tightropeTreachery_ShakeOfs[tightropeTreachery_ShakeTimer & 3].y;
        Center.x = shakeX + tightropeTreachery_CameraX;
        Center.y = shakeY + tightropeTreachery_CameraY;
        if (++tightropeTreachery_ShakeTimer > 10) {
            tightropeTreachery_IsShaking = 0;
            tightropeTreachery_ShakeTimer = 0;
        }
    } else {
        Center.x = tightropeTreachery_CameraX;
        Center.y = tightropeTreachery_CameraY;
    }
    CZoom = tightropeTreachery_CameraZoom;
    CRot.x = tightropeTreachery_CameraRotX;
    CRot.y = tightropeTreachery_CameraRotY;
    CRot.z = tightropeTreachery_CameraRotZ;
    Center.z = tightropeTreachery_CameraZ;
}

void GMesSprClose();

// Leaves the minigame early when the system asks for it.
void tightropeTreachery_ExitCheck(void) {
    if (omSysExitReq == 1) {
        if (tightropeTreachery_IsExitStarted == 0) {
            InitFadeOut(0, 0x14);
            tightropeTreachery_IsExitStarted = 1;
            return;
        }
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(0x28);
            GMesSprClose();
            omOvlReturnEx(1);
        }
    }
}

// Unused in the game: keeps the shadow under an object, smaller when it is higher.
void tightropeTreachery_ShadowUpdate(omObjData *obj) {
    f32 size = 0.4f - obj->trans.y * 0.0015f;

    Hu3DModelScaleSet(obj->model[1], size, 0.0f, size);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 2.4f, obj->trans.z);
}

extern s8 ContStkY[];

// Unused in the game: returns the direction of the stick averaged over eight frames, or -1.
f32 tightropeTreachery_StickDirGet(void) {
    s8 port = ((unkGlobalStruct_00 *)MgPlayerObjs[0]->data)->unk_56;
    s8 y = ContStkY[port];
    s8 x = ContStkX[port];
    f32 sumX;
    f32 sumY;
    f32 direction;
    s16 i;

    if (x > 60) {
        x = 60;
    }
    if (y > 60) {
        y = 60;
    }
    if (x < -60) {
        x = -60;
    }
    if (y < -60) {
        y = -60;
    }
    tightropeTreachery_StickXs[tightropeTreachery_StickNo] = (f32)x;
    tightropeTreachery_StickYs[tightropeTreachery_StickNo] = (f32)y;
    tightropeTreachery_StickNo = (tightropeTreachery_StickNo + 1) & 7;
    sumX = 0.0f;
    sumY = 0.0f;
    for (i = 0; i < 8; i++) {
        sumX += tightropeTreachery_StickXs[i];
        sumY += tightropeTreachery_StickYs[i];
    }
    sumX /= 8.0f;
    sumY /= 8.0f;
    if (sumX * sumX + sumY * sumY > 100.0f) {
        direction = atan2df(sumX, -sumY) + 180.0f;
    } else {
        direction = -1.0f;
    }
    return direction;
}

void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// Unused in the game: makes a matrix for a rotation around an axis that goes through a point.
void tightropeTreachery_AxisMtxGet(Vec *point, Vec *axis, f32 angle, f32 (*mtx)[4]) {
    f32 sin;
    f32 cos;
    f32 t;
    f32 x;
    f32 y;
    f32 axisX;
    f32 axisY;
    f32 axisZ;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 xx;
    f32 yy;
    f32 zz;

    sincosdf(angle, &sin, &cos);
    t = 1.0f - cos;
    x = point->z;
    y = point->y;
    axisX = axis->x;
    axisY = axis->y;
    axisZ = axis->z;
    xy = axisX * axisY;
    yz = axisY * axisZ;
    zx = axisZ * axisX;
    xx = axisX * axisX;
    yy = axisY * axisY;
    zz = axisZ * axisZ;
    axisX *= sin;
    axisY *= sin;
    axisZ *= sin;
    mtx[3][3] = 1.0f;
    mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
    mtx[0][0] = t * xx + cos;
    mtx[0][1] = t * xy + axisZ;
    mtx[0][2] = t * zx - axisY;
    mtx[1][0] = t * xy - axisZ;
    mtx[1][1] = t * yy + cos;
    mtx[1][2] = t * yz + axisX;
    mtx[2][0] = t * zx + axisY;
    mtx[2][1] = t * yz - axisX;
    mtx[2][2] = t * zz + cos;
    mtx[3][0] = x * t * (1.0f - xx) + y * (axisZ - t * xy) - x * (t * zx + axisY);
    mtx[3][1] = -x * (t * xy + axisZ) + y * t * (1.0f - yy) + x * (axisX - t * yz);
    mtx[3][2] = x * (axisY - t * zx) - y * (t * yz + axisX) + x * t * (1.0f - zz);
}

extern u16 ContBtn[];

// Takes stick and buttons away from the player on the rope, except START.
void tightropeTreachery_WalkerPadClear(void *work) {
    unkGlobalStruct_00 *player = work;
    u16 buttons = 0;

    if (ContBtn[player->unk_56] & 0x1000) {
        buttons |= 0x1000;
    }
    ContBtnTrg[player->unk_56] = ContBtn[player->unk_56] = buttons;
    ContBtnTrg[player->unk_56] = buttons & (buttons ^ tightropeTreachery_WalkerLastButtons);
    tightropeTreachery_WalkerLastButtons = buttons;
    ContStkX[player->unk_56] = 0;
    ContStkY[player->unk_56] = 0;
}

// Moves the area where the three can fly.
void tightropeTreachery_AreaMove(omObjData *obj, f32 step) {
    tightropeTreachery_AreaZ -= step;
    MgObjBoxSet(obj, -600.0f, -800.0f, -1200.0f, 800.0f, tightropeTreachery_AreaZ + 1200.0f);
    MgObjNoBounceSet(obj);
}

// Keeps one of the three inside the area.
void tightropeTreachery_AreaLimit(omObjData *obj, f32 *moveX, f32 *moveZ) {
    f32 x;
    f32 z;

    x = obj->trans.x + *moveX;
    z = obj->trans.z + *moveZ;
    if (x < -660.0f) {
        x = -660.0f;
        obj->trans.x = -660.0f;
        *moveX = 0.0f;
    }
    if (x > 660.0f) {
        obj->trans.x = 660.0f;
        *moveX = 0.0f;
    }
    if (tightropeTreachery_IsAreaMoving == 0) {
        if (((tightropeTreachery_AreaZ + 1000.0f) - 140.0f) < z) {
            z = (tightropeTreachery_AreaZ + 1000.0f) - 140.0f;
            obj->trans.z = (tightropeTreachery_AreaZ + 1000.0f) - 140.0f;
            *moveZ = 0.0f;
        }
        if (z < (tightropeTreachery_AreaZ + -740.0f + 140.0f)) {
            obj->trans.z = tightropeTreachery_AreaZ + -740.0f + 140.0f;
            *moveZ = 0.0f;
        }
    }
}

extern u32 guRandom(void);

// One step of the random numbers.
u32 tightropeTreachery_RandStep(u32 seed) {
    s32 high, low;

    if (seed == 0) {
        seed = rand8();
        seed ^= guRandom();
        seed ^= 0xD826BC89;
    }

    high = seed / 0x1F31D;
    low = seed - (high * 0x1F31D);
    seed = high * 0xB14;
    seed =  seed - low * 0x41A7;
    return seed;
}

u32 tightropeTreachery_RandStep(u32 seed);

// Returns the next random number.
u32 tightropeTreachery_RandNext(void) {
    return tightropeTreachery_RandSeed = tightropeTreachery_RandStep(tightropeTreachery_RandSeed);
}
