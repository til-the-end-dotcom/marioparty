// Key-Pa-Way: the camera.

#include "KeyPaWay.h"

// Unused in the game.
void keyPaWay_CameraInit(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    omCameraViewAdd();
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    gCameraList->fov = fov;
}

// Does nothing.
void keyPaWay_Dummy(void) {
    s32 i;
    for (i = 0; i < gNumOfControllers; i++) {}
}

void keyPaWay_OvlExit(s32 ovl) { //just ignores the arg??
    omOvlReturnEx(1);
}

// Gives the camera values to the 3D system.
void keyPaWay_CameraMain(void) {
    omOutViewDataSingle.unk_04 = 0;
    omOutViewDataSingle.unk_08 = 900.0f;
    omOutViewDataSingle.unk_00 = 0;
    gCameraList->fov = 20.0f;
    omOutViewDataSingle.fov = 20.0f;
    omOutViewDataSingle.far = 20000.0f;
    omOutViewDataSingle.near = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &keyPaWay_CameraPos, &keyPaWay_CameraAt, &keyPaWay_CameraUp);
    Hu3DCamUpdateMtx(0);
}

// Finds the camera position from which all players are in the picture.
void keyPaWay_CameraPosGet(Vec *pos) {
    Vec oldCenter = keyPaWay_CameraPos;
    Vec oldRot = keyPaWay_CameraAt;
    Vec points[4];
    Vec2f screen;
    omObjData *right;
    omObjData *left;
    omObjData *front;
    omObjData *back;
    omObjData *obj;
    f32 maxX;
    f32 minX;
    f32 maxZ;
    f32 minZ;
    s32 i;

    keyPaWay_CameraAt.x = 0.0f;
    keyPaWay_CameraAt.y = 250.0f;
    keyPaWay_CameraAt.z = -700.0f;
    keyPaWay_CameraPos.x = 0.0f;
    keyPaWay_CameraPos.y = 250.0f;
    keyPaWay_CameraPos.z = 500.0f;
    maxX = maxZ = -10000.0f;
    minX = minZ = 10000.0f;
    for (i = 0; i < 4; i++) {
        obj = keyPaWay_PlayerObj[i];
        if (maxX < obj->trans.x) {
            maxX = obj->trans.x;
            right = obj;
        }
        if (obj->trans.x < minX) {
            minX = obj->trans.x;
            left = obj;
        }
        if (maxZ < obj->trans.z) {
            maxZ = obj->trans.z;
            front = obj;
        }
        if (obj->trans.z < minZ) {
            minZ = obj->trans.z;
            back = obj;
        }
    }
    points[0].x = right->trans.x;
    points[0].y = right->trans.y;
    points[0].z = right->trans.z;
    points[1].x = left->trans.x;
    points[1].y = left->trans.y;
    points[1].z = left->trans.z;
    points[2].x = front->trans.x;
    points[2].y = front->trans.y;
    points[2].z = front->trans.z;
    points[3].x = back->trans.x;
    points[3].y = back->trans.y;
    points[3].z = back->trans.z;
    do {
        Hu3DCamSetPositionOrientation(0, &keyPaWay_CameraPos, &keyPaWay_CameraAt, &keyPaWay_CameraUp);
        Hu3DCamUpdateMtx(0);
        for (i = 0; i < 4; i++) {
            Convert3DTo2D(0, &points[i], &screen);
            if (screen.x < 32.0f || screen.x > 288.0f || screen.y < 32.0f || screen.y > 208.0f) {
                keyPaWay_CameraPos.z += 50.0f;
                break;
            }
        }
    } while (i != 4);
    *pos = keyPaWay_CameraPos;
    keyPaWay_CameraPos = oldCenter;
    keyPaWay_CameraAt = oldRot;
}

typedef struct {
    /* 0x00 */ char pad_00[20];
    /* 0x14 */ s32 func;
    /* 0x18 */ char pad_18[56];
    /* 0x50 */ void *data;
} CameraObjWork;

void keyPaWay_CameraObjInit(s32 obj) {
    CameraObjWork *work = (CameraObjWork *) obj;

    work->data = HuMemAllocTag(0x40, 0x7918);
    work->func = 0;
}

typedef struct {
    /* 0x00 */ s16 time;
    /* 0x02 */ char pad_02[14];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ f32 atX;
    /* 0x20 */ f32 atY;
    /* 0x24 */ f32 atZ;
    /* 0x28 */ f32 moveX;
    /* 0x2C */ f32 moveY;
    /* 0x30 */ f32 moveZ;
    /* 0x34 */ f32 moveAtX;
    /* 0x38 */ f32 moveAtY;
    /* 0x3C */ f32 moveAtZ;
} CameraMoveInit;
void keyPaWay_CameraMoveMain(omObjData *arg0);

// Moves the camera to a new place in this number of frames.
void keyPaWay_CameraMoveSet(u16 time, f32 x, f32 y, f32 z, f32 atX, f32 atY, f32 atZ) {
    CameraMoveInit *work;

    work = keyPaWay_CameraObj->data;
    work->time = time;
    work->x = x;
    work->y = y;
    work->z = z;
    work->atX = atX;
    work->atY = atY;
    work->atZ = atZ;
    work->moveX = ((x - keyPaWay_CameraPos.x) / time);
    work->moveY = ((y - keyPaWay_CameraPos.y) / time);
    work->moveZ = (f32) ((z - keyPaWay_CameraPos.z) / time);
    work->moveAtX = (f32) ((atX - keyPaWay_CameraAt.x) / time);
    work->moveAtY = (f32) ((atY - keyPaWay_CameraAt.y) / time);
    work->moveAtZ = (f32) ((atZ - keyPaWay_CameraAt.z) / time);
    keyPaWay_CameraObj->func_ptr = keyPaWay_CameraMoveMain;
}

void keyPaWay_CameraFollowMain(void);

// Unused in the game.
void keyPaWay_CameraFollowSet(void) {
    keyPaWay_CameraObj->func_ptr = &keyPaWay_CameraFollowMain;
}

typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 dist;
    /* 0x0C */ f32 oldDist;
} CameraZoomInit;
void keyPaWay_CameraZoomMain(omObjData *arg0);

void keyPaWay_CameraZoomSet(f32 angle, f32 dist) {
    CameraZoomInit *work;

    work = keyPaWay_CameraObj->data;
    work->angle = angle;
    work->dist = dist;
    work->oldDist = (f32) -dist;
    keyPaWay_CameraObj->func_ptr = keyPaWay_CameraZoomMain;
}

typedef struct {
    /* 0x00 */ u16 time;
    /* 0x02 */ char pad_02[38];
    /* 0x28 */ f32 moveX;
    /* 0x2C */ f32 moveY;
    /* 0x30 */ f32 moveZ;
    /* 0x34 */ f32 moveAtX;
    /* 0x38 */ f32 moveAtY;
    /* 0x3C */ f32 moveAtZ;
} CameraMoveWork;

// Moves the camera by one step.
void keyPaWay_CameraMoveMain(omObjData *obj) {
    u16 time;
    CameraMoveWork *work;

    work = obj->data;
    keyPaWay_CameraPos.x += work->moveX;
    keyPaWay_CameraPos.y += work->moveY;
    keyPaWay_CameraPos.z += work->moveZ;
    keyPaWay_CameraAt.x += work->moveAtX;
    keyPaWay_CameraAt.y += work->moveAtY;
    keyPaWay_CameraAt.z += work->moveAtZ;
    time = work->time - 1;
    work->time = time;
    if (!(time & 0xFFFF)) {
        obj->func_ptr = NULL;
    }
}

extern f32 keyPaWay_CameraShiftX;
extern omObjData *keyPaWay_KeyPlayerObj;

// Follows the key or the player who has it.
void keyPaWay_CameraFollowMain(void) {
    omObjData *obj;
    Vec pos;
    Vec2f screen;

    if (keyPaWay_KeyPlayerObj != NULL) {
        obj = keyPaWay_KeyPlayerObj;
    } else {
        obj = keyPaWay_KeyObj;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    Convert3DTo2D(0, &pos, &screen);
    keyPaWay_CameraShiftX = 0.0f;
    if (screen.x < 48.0f) {
        keyPaWay_CameraShiftX = -(48.0f - screen.x);
    } else if (screen.x > 272.0f) {
        keyPaWay_CameraShiftX = -(272.0f - screen.x);
    }
    keyPaWay_CameraAt.x += keyPaWay_CameraShiftX;
    if (keyPaWay_CameraAt.x < -330.0f) {
        keyPaWay_CameraAt.x = -330.0f;
        keyPaWay_CameraPos.x = -330.0f;
    } else if (keyPaWay_CameraAt.x > 330.0f) {
        keyPaWay_CameraAt.x = 330.0f;
        keyPaWay_CameraPos.x = 330.0f;
    } else {
        keyPaWay_CameraPos.x += keyPaWay_CameraShiftX;
    }
}

typedef struct { char pad_00[4]; f32 angle; f32 dist; f32 oldDist; f32 goalX; f32 goalY; f32 goalZ; char pad_1C[0xC]; f32 speedX; f32 speedY; f32 speedZ; } CameraZoomWork;

// Keeps the players, the key and the stand in the picture.
void keyPaWay_CameraZoomMain(omObjData *cameraObj) {
    Vec points[4];
    Vec sides[2];
    Vec2f screen;
    Vec2f side;
    CameraZoomWork *work = cameraObj->data;
    omObjData *obj;
    omObjData *top;
    omObjData *right;
    omObjData *left;
    omObjData *front;
    omObjData *back;
    f32 maxX;
    f32 maxY;
    f32 maxZ;
    f32 minX;
    f32 minZ;
    f32 oldX;
    f32 oldY;
    f32 oldZ;
    f32 offset;
    s32 i;

    maxY = maxX = maxZ = -10000.0f;
    minX = minZ = 10000.0f;
    for (i = 0; i < 4; i++) {
        obj = keyPaWay_PlayerObj[i];
        if (maxY < obj->trans.y) {
            maxY = obj->trans.y;
            top = obj;
        }
        if (maxX < obj->trans.x) {
            maxX = obj->trans.x;
            right = obj;
        }
        if (obj->trans.x < minX) {
            minX = obj->trans.x;
            left = obj;
        }
        if (maxZ < obj->trans.z) {
            maxZ = obj->trans.z;
            front = obj;
        }
        if (obj->trans.z < minZ) {
            minZ = obj->trans.z;
            back = obj;
        }
    }
    if (keyPaWay_KeyPlayerObj == NULL) {
        obj = keyPaWay_KeyObj;
        if (maxY < obj->trans.y) {
            maxY = obj->trans.y;
            top = obj;
        }
        if (maxX < obj->trans.x) {
            maxX = obj->trans.x;
            right = obj;
        }
        if (obj->trans.x < minX) {
            minX = obj->trans.x;
            left = obj;
        }
        if (maxZ < obj->trans.z) {
            maxZ = obj->trans.z;
            front = obj;
        }
        if (obj->trans.z < minZ) {
            minZ = obj->trans.z;
            back = obj;
        }
    }
    obj = keyPaWay_StandObj;
    if (maxY < obj->trans.y) {
        maxY = obj->trans.y;
        top = obj;
    }
    if (maxX < obj->trans.x) {
        maxX = obj->trans.x;
        right = obj;
    }
    if (obj->trans.x < minX) {
        minX = obj->trans.x;
        left = obj;
    }
    if (maxZ < obj->trans.z) {
        maxZ = obj->trans.z;
        front = obj;
    }
    if (obj->trans.z < minZ) {
        minZ = obj->trans.z;
        back = obj;
    }
    points[0].x = right->trans.x;
    points[0].y = top->trans.y;
    points[0].z = right->trans.z;
    points[1].x = left->trans.x;
    points[1].y = top->trans.y;
    points[1].z = left->trans.z;
    points[2].x = front->trans.x;
    points[2].y = top->trans.y;
    points[2].z = front->trans.z;
    points[3].x = back->trans.x;
    points[3].y = top->trans.y;
    points[3].z = back->trans.z;
    work->dist = 2500.0f;
    sides[0].x = -700.0f;
    sides[0].y = 100.0f;
    sides[0].z = 1000.0f;
    sides[1].x = 700.0f;
    sides[1].y = 100.0f;
    sides[1].z = 1000.0f;
    oldX = keyPaWay_CameraPos.x;
    oldY = keyPaWay_CameraPos.y;
    oldZ = keyPaWay_CameraPos.z;
    keyPaWay_CameraPos.x = keyPaWay_CameraAt.x = (fabs(points[0].x) + fabs(points[1].x)) / 2.0 + points[1].x;
    while (1) {
        keyPaWay_CameraPos.y = sindf(work->angle) * work->dist;
        keyPaWay_CameraPos.z = cosdf(work->angle) * work->dist;
        Hu3DCamSetPositionOrientation(0, &keyPaWay_CameraPos, &keyPaWay_CameraAt, &keyPaWay_CameraUp);
        Hu3DCamUpdateMtx(0);
        for (i = 0; i < 4; i++) {
            Convert3DTo2D(0, &points[i], &screen);
            if (screen.x < 32.0f || screen.x > 288.0f || screen.y < 16.0f || screen.y > 224.0f) {
                work->dist += 50.0f;
                if (cosdf(work->angle) * work->dist >= 3550.0f) {
                    work->dist -= 50.0f;
                    i = 4;
                }
                break;
            }
        }
        if (i == 4) {
            if (work->oldDist != work->dist) {
                work->goalY = keyPaWay_CameraPos.y;
                work->goalZ = keyPaWay_CameraPos.z;
                work->speedY = (work->goalY - oldY) / 10.0f;
                work->speedZ = (work->goalZ - oldZ) / 10.0f;
                work->oldDist = work->dist;
            }
            break;
        }
    }
    offset = 0.0f;
    if (keyPaWay_CameraPos.z > 3400.0f) {
        keyPaWay_CameraPos.x = 0.0f;
    } else {
        do {
            keyPaWay_CameraPos.x = keyPaWay_CameraAt.x = offset + (fabs(points[0].x) + fabs(points[1].x)) / 2.0 + points[1].x;
            Hu3DCamSetPositionOrientation(0, &keyPaWay_CameraPos, &keyPaWay_CameraAt, &keyPaWay_CameraUp);
            Hu3DCamUpdateMtx(0);
            for (i = 0; i < 2; i++) {
                Convert3DTo2D(0, &sides[i], &side);
                if (side.x >= 0.0f && side.x <= 320.0f) {
                    if (i == 0) {
                        offset += 10.0f;
                    } else {
                        offset -= 10.0f;
                    }
                    break;
                }
            }
        } while (i != 2);
    }
    if (oldX != keyPaWay_CameraPos.x) {
        work->goalX = keyPaWay_CameraPos.x;
        work->speedX = (work->goalX - oldX) / 10.0f;
    }
    keyPaWay_CameraPos.y = oldY + work->speedY;
    if (work->speedY < 0.0f) {
        if (keyPaWay_CameraPos.y < work->goalY) {
            keyPaWay_CameraPos.y = work->goalY;
        }
    } else {
        if (keyPaWay_CameraPos.y > work->goalY) {
            keyPaWay_CameraPos.y = work->goalY;
        }
    }
    keyPaWay_CameraPos.z = oldZ + work->speedZ;
    if (work->speedZ < 0.0f) {
        if (keyPaWay_CameraPos.z < work->goalZ) {
            keyPaWay_CameraPos.z = work->goalZ;
        }
    } else {
        if (keyPaWay_CameraPos.z > work->goalZ) {
            keyPaWay_CameraPos.z = work->goalZ;
        }
    }
    keyPaWay_CameraPos.x = oldX + work->speedX;
    keyPaWay_CameraAt.x = oldX + work->speedX;
    if (work->speedX < 0.0f) {
        if (keyPaWay_CameraPos.x < work->goalX) {
            keyPaWay_CameraPos.x = keyPaWay_CameraAt.x = work->goalX;
        }
    } else {
        if (keyPaWay_CameraPos.x > work->goalX) {
            keyPaWay_CameraPos.x = keyPaWay_CameraAt.x = work->goalX;
        }
    }
}
