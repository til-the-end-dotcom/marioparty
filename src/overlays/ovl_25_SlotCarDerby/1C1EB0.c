// Slot Car Derby, everyone for themselves: the race, the cars and the camera.
// The players set the speed of their car with the stick; one that is too fast in a curve spins and loses time, and one that is hit from behind falls
// off. The first car around the track wins. The counterpart in Mario Party 2 is ovl_30_SlotCarDerby.
#include "common.h"
#include "SlotCarDerby.h"

extern f32 slotCarDerby_TrackPoints1[];
extern f32 slotCarDerby_TrackPoints2[];
extern f32 slotCarDerby_DefaultView1[];
extern f32 slotCarDerby_DefaultView2[];

f32 slotCarDerby_TrackPoints1[] = {
    43.255f, 131.195f, 101.305f, 7.362f, 131.2f, 101.778f, -41.595f, 131.204f, 101.305f, -71.693f, 131.204f,
    101.445f, -100.58f, 131.204f, 100.478f, -128.784f, 130.728f, 84.847f, -144.522f, 133.008f, 59.208f,
    -154.665f, 137.989f, 11.419f, -144.69f, 140.469f, -38.054f, -128.018f, 140.253f, -63.487f, -99.755f,
    140.462f, -78.379f, -76.887f, 141.889f, -77.955f, -28.747f, 178.337f, -78.926f, 33.824f, 196.881f,
    -113.796f, 82.259f, 173.888f, -131.195f, 126.163f, 167.512f, -134.715f, 166.591f, 167.512f, -105.606f,
    199.587f, 167.496f, -51.949f, 212.526f, 165.682f, 12.137f, 199.398f, 148.176f, 77.506f, 165.292f, 139.541f,
    125.061f, 114.113f, 131.195f, 157.323f, 74.693f, 131.195f, 157.293f, 43.764f, 131.195f, 157.598f, 6.663f,
    131.195f, 157.243f, -41.351f, 131.195f, 157.599f, -73.684f, 131.195f, 157.561f, -113.857f, 131.195f,
    157.048f, -164.935f, 139.52f, 124.839f, -199.469f, 148.116f, 77.436f, -212.265f, 165.663f, 11.968f,
    -200.158f, 167.326f, -51.616f, -165.418f, 167.326f, -105.116f, -114.39f, 167.321f, -134.226f, -24.184f,
    167.11f, -143.647f, 47.405f, 157.108f, -107.931f, 111.672f, 156.889f, -119.768f, 154.386f, 157.544f,
    -89.353f, 180.5f, 157.535f, -45.275f, 192.35f, 155.649f, 11.632f, 180.0f, 142.989f, 71.603f, 151.421f,
    136.194f, 111.78f, 109.569f, 131.204f, 137.937f, 73.268f, 131.204f, 137.766f, 43.985f, 131.204f, 137.827f,
    7.362f, 131.204f, 138.007f, -40.866f, 131.204f, 138.342f, -72.637f, 131.204f, 138.268f, -108.18f, 131.204f,
    138.292f, -153.618f, 136.332f, 111.649f, -180.592f, 142.977f, 71.578f, -191.56f, 155.531f, 11.468f,
    -179.759f, 157.683f, -47.811f, -152.536f, 157.816f, -91.259f, -110.589f, 157.734f, -115.471f, -28.113f,
    157.518f, -125.067f, 45.344f, 149.036f, -91.828f, 105.398f, 148.701f, -101.053f, 141.149f, 148.701f,
    -76.295f, 163.516f, 148.524f, -40.138f, 173.579f, 146.64f, 11.558f, 162.459f, 138.04f, 64.543f, 138.842f,
    133.104f, 98.195f, 104.931f, 131.204f, 120.243f, 73.262f, 131.204f, 120.256f, 43.331f, 131.204f, 120.532f,
    7.362f, 131.204f, 120.542f, -41.545f, 131.204f, 120.507f, -72.66f, 131.204f, 119.889f, -104.156f, 131.204f,
    120.022f, -139.31f, 133.128f, 97.998f, -162.643f, 138.031f, 64.644f, -173.913f, 146.632f, 11.652f,
    -162.906f, 148.479f, -42.219f, -139.882f, 148.864f, -76.509f, -105.776f, 149.036f, -97.03f, -32.801f,
    148.709f, -105.242f, 38.241f, 139.547f, -72.242f, 99.33f, 139.874f, -82.658f, 129.143f, 139.555f, -63.277f,
    147.62f, 139.516f, -36.194f, 155.018f, 137.989f, 11.451f, 145.348f, 133.008f, 58.727f, 127.275f, 130.72f,
    83.466f, 100.535f, 131.195f, 101.16f, 73.127f, 131.195f, 101.589f,
};

f32 slotCarDerby_TrackPoints2[] = {
    90.76f, 131.195f, 98.805f, 87.282f, 131.197f, 61.773f, 57.425f, 131.198f, 11.875f, 0.54f, 131.2f, -1.756f,
    -54.511f, 131.202f, 10.702f, -84.093f, 131.203f, 62.459f, -89.023f, 131.204f, 100.755f, -100.434f,
    131.204f, 119.942f, -124.945f, 131.204f, 132.102f, -139.342f, 130.966f, 132.303f, -163.841f, 131.52f,
    120.052f, -182.69f, 134.093f, 91.326f, -191.948f, 138.84f, 42.65f, -191.841f, 137.989f, -11.682f,
    -183.477f, 140.469f, -38.054f, -166.805f, 140.253f, -63.487f, -99.755f, 140.462f, -78.379f, -76.887f,
    141.889f, -77.955f, -28.747f, 178.337f, -78.926f, 33.824f, 196.881f, -113.796f, 82.259f, 173.888f,
    -131.195f, 126.163f, 167.512f, -134.715f, 206.671f, 167.512f, -105.606f, 239.667f, 167.496f, -51.949f,
    251.453f, 166.589f, -13.636f, 251.731f, 166.444f, 17.387f, 252.604f, 165.656f, 45.127f, 238.709f, 150.918f,
    110.059f, 206.195f, 139.892f, 158.653f, 159.118f, 131.195f, 189.827f, 110.53f, 131.195f, 187.296f, 60.392f,
    131.195f, 159.487f, 33.763f, 131.195f, 113.427f, 32.439f, 131.195f, 87.142f, 21.175f, 131.195f, 64.484f,
    -0.159f, 131.195f, 53.709f, -21.4f, 131.195f, 62.427f, -34.735f, 131.195f, 88.514f, -35.723f, 131.195f,
    115.132f, -56.92f, 131.195f, 157.681f, -109.344f, 131.195f, 188.671f, -152.462f, 131.544f, 189.184f,
    -202.337f, 140.131f, 158.556f, -234.68f, 151.184f, 109.0f, -248.335f, 166.061f, 43.598f, -249.44f,
    165.663f, -12.745f, -238.945f, 167.326f, -51.616f, -204.205f, 167.326f, -105.116f, -114.39f, 167.321f,
    -134.226f, -24.184f, 167.11f, -143.647f, 47.405f, 157.108f, -107.931f, 111.672f, 156.889f, -119.768f,
    194.466f, 157.544f, -89.353f, 220.58f, 157.535f, -45.275f, 233.082f, 156.592f, -13.636f, 231.555f,
    156.411f, 16.883f, 232.332f, 156.146f, 44.475f, 219.838f, 144.32f, 103.446f, 192.033f, 136.643f, 145.319f,
    154.574f, 131.204f, 170.44f, 114.105f, 131.204f, 169.436f, 74.555f, 131.204f, 148.652f, 52.319f, 131.204f,
    107.824f, 49.576f, 131.204f, 79.6f, 34.402f, 131.204f, 47.05f, 0.54f, 131.204f, 34.472f, -32.371f,
    131.204f, 44.506f, -50.501f, 131.204f, 79.6f, -52.634f, 131.204f, 110.713f, -70.75f, 131.204f, 147.139f,
    -112.418f, 131.204f, 171.666f, -148.963f, 133.768f, 170.807f, -188.338f, 136.845f, 144.554f, -216.883f,
    143.959f, 104.45f, -228.738f, 156.66f, 43.5f, -229.81f, 155.531f, -12.708f, -218.547f, 157.683f, -47.811f,
    -191.324f, 157.816f, -91.259f, -110.589f, 157.734f, -115.471f, -28.113f, 157.518f, -125.067f, 45.344f,
    149.036f, -91.828f, 105.398f, 148.701f, -101.053f, 181.229f, 148.701f, -76.295f, 203.596f, 148.524f,
    -40.138f, 212.963f, 147.582f, -11.885f, 212.784f, 147.402f, 16.808f, 213.04f, 147.449f, 42.666f, 202.258f,
    138.343f, 98.195f, 178.701f, 133.445f, 130.317f, 149.103f, 131.204f, 151.913f, 119.1f, 131.204f, 152.759f,
    88.72f, 131.204f, 134.484f, 70.834f, 131.204f, 102.197f, 68.772f, 131.204f, 70.001f, 46.058f, 131.204f,
    29.508f, 0.54f, 131.204f, 17.007f, -43.54f, 131.204f, 29.021f, -67.64f, 131.204f, 71.372f, -71.472f,
    131.204f, 104.205f, -86.524f, 131.204f, 132.261f, -118.896f, 131.204f, 152.521f, -143.715f, 132.166f,
    151.555f, -175.214f, 133.544f, 131.428f, -199.695f, 138.287f, 98.718f, -210.069f, 147.677f, 43.046f,
    -210.551f, 146.632f, -12.523f, -201.693f, 148.479f, -42.219f, -178.67f, 148.864f, -76.509f, -105.776f,
    149.036f, -97.03f, -32.801f, 148.709f, -105.242f, 38.241f, 139.547f, -72.242f, 99.33f, 139.874f, -82.658f,
    169.223f, 139.555f, -63.277f, 187.701f, 139.516f, -36.194f, 192.843f, 138.752f, -11.01f, 194.223f,
    138.751f, 16.701f, 194.18f, 138.67f, 43.851f, 185.691f, 133.922f, 91.801f, 167.868f, 131.915f, 118.649f,
    143.039f, 131.195f, 132.83f, 123.966f, 131.195f, 134.925f, 101.217f, 131.195f, 120.316f,
};

Vec *slotCarDerby_TrackPointTbl[] = { slotCarDerby_TrackPoints1, slotCarDerby_TrackPoints2 }; // the points of each course
s16 slotCarDerby_TrackPointNums[] = { 86, 122 };

s16 slotCarDerby_StartPoints[][CAR_NUM] = {
    { 0, 23, 44, 65 },
    { 24, 54, 84, 114 },
};

s16 slotCarDerby_StartOffsets[] = { 30, 15 };
s32 slotCarDerby_SpeedLevels[] = { 0, 40, 55, 70, 85, 100, 150 }; // for the stick, and the safe speeds of the curves
s32 slotCarDerby_PlaceSpeeds[] = { 0, 5, 10, 15 }; // added for the cars that are behind

// Sets up the game.
void slotCarDerby_OvlEntry(void) {
    omObjData *obj;
    u8 cam;

    slotCarDerby_IsGameClosed = 0;
    slotCarDerby_IsExitStart = 0;
    slotCarDerby_IsFadeOut = 0;
    slotCarDerby_GoalTime = 0;
    slotCarDerby_NewRecordNum = 0;
    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(32, 0);
    omSysObjInit();
    slotCarDerby_IsComSlow = 0;
    slotCarDerby_IsHumanWin = 0;
    slotCarDerby_GameMode = 0;
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        slotCarDerby_GameMode = 1;
        if (_CheckFlag(FLAG_ISLAND_GOAL) != 0) {
            slotCarDerby_GameMode = 2;
        }
    }
    if (slotCarDerby_GameMode == 2 && GwCommon.boardWork[1] > 0) {
        if (((rand8() << 8 | rand8()) * 100 >> 16) < 20) {
            slotCarDerby_IsComSlow = 1;
        }
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omOutView(obj);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 4000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    if (slotCarDerby_GameMode != 0) {
        slotCarDerby_CourseNo = slotCarDerby_GameMode != 1;
    } else {
        slotCarDerby_CourseNo = 0;
        if (_CheckFlag(FLAG_SLOT_CAR_2) != 0) {
            slotCarDerby_CourseNo = 1;
        }
    }
    HmfLightColorSet(0, 0x88, 0x88, 0x88);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 2000.0f, 2000.0f);
    MgFloorObjNum = 0;
    MgFloorObjs[MgFloorObjNum++] = omAddObj(0, 0, 0, -1, slotCarDerby_GameInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 3, 0, -1, slotCarDerby_TrackModelInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(4, 2, 2, -1, slotCarDerby_Car1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(5, 2, 2, -1, slotCarDerby_Car2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(6, 2, 2, -1, slotCarDerby_Car3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(7, 2, 2, -1, slotCarDerby_Car4Init);
    slotCarDerby_StageCreate(slotCarDerby_CourseNo);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73\x82\x66\x82\x6E\x82\x60\x82\x6B\x82\x76\x82\x68\x82\x6D\x81\x49", 1); // "ＳＴＡＲＴＧＯＡＬＷＩＮ！"
}

// Starts the game.
void slotCarDerby_GameInit(omObjData *obj) {
    obj->func_ptr = slotCarDerby_GameMain;
    slotCarDerby_RaceInit();
}

// One step of the game; leaves after the picture is dark.
void slotCarDerby_GameMain(omObjData *obj) {
    if (slotCarDerby_IsExitStart != 0 && slotCarDerby_IsFadeOut == 0) {
        InitFadeOut(0, 20);
        slotCarDerby_IsFadeOut = 1;
        HuAudFXAllFadeOut(40);
    } else if (slotCarDerby_IsFadeOut != 0 && slotCarDerby_IsGameClosed == 0 && WipeStatGet() == 0) {
        slotCarDerby_IsGameClosed = 1;
        slotCarDerby_RaceEnd();
        omOvlReturnEx(1);
        return;
    }
    slotCarDerby_RaceMain(0, 400, 400);
}

// Reads the points of the track.
void slotCarDerby_TrackInit(void) {
    s32 i;
    s32 next;
    f32 total;
    f32 x;
    f32 y;
    f32 z;

    slotCarDerby_Track = slotCarDerby_TrackPointTbl[slotCarDerby_CourseNo];
    slotCarDerby_TrackPointNum = slotCarDerby_TrackPointNums[slotCarDerby_CourseNo];
    slotCarDerby_TrackLengths = HuMemAllocTag(slotCarDerby_TrackPointNum * sizeof(f32), OM_OBJ_TAG);
    slotCarDerby_TrackDists = HuMemAllocTag((slotCarDerby_TrackPointNum + 1) * sizeof(f32), OM_OBJ_TAG);
    total = 0.0f;
    for (i = 0; i < slotCarDerby_TrackPointNum; i++) {
        next = (i + 1) % slotCarDerby_TrackPointNum;
        x = slotCarDerby_Track[next].x - slotCarDerby_Track[i].x;
        y = slotCarDerby_Track[next].y - slotCarDerby_Track[i].y;
        z = slotCarDerby_Track[next].z - slotCarDerby_Track[i].z;
        slotCarDerby_TrackLengths[i] = sqrtf(x * x + y * y + z * z);
        slotCarDerby_TrackDists[i] = total;
        total += slotCarDerby_TrackLengths[i];
        slotCarDerby_TrackCenters[i].x = slotCarDerby_Track[i].x + x * 0.5;
        slotCarDerby_TrackCenters[i].y = slotCarDerby_Track[i].y + y * 0.5;
        slotCarDerby_TrackCenters[i].z = slotCarDerby_Track[i].z + z * 0.5;
    }
    slotCarDerby_TrackDists[i] = total;
    slotCarDerby_TrackTotal = total;
    for (i = 0; i < 16; i++) {
        D_80101DA0_SlotCarDerby[i] = 0;
    }
}

// Clears the cars and shuffles their places at the start.
void slotCarDerby_CarClear(void) {
    s32 i;
    s32 j;

    for (i = 0; i < CAR_NUM; i++) {
        memset(&slotCarDerby_Cars[i], 0, sizeof(SlotCar));
    }
    for (i = 0; i < CAR_NUM; i++) {
        slotCarDerby_StartOrder[i] = i;
    }
    for (i = 0; i < CAR_NUM; i++) {
        for (j = 0; j < CAR_NUM; j++) {
            if (i != j && ((rand16() * 1000) >> 16) < 500) {
                s32 temp = slotCarDerby_StartOrder[i];

                slotCarDerby_StartOrder[i] = slotCarDerby_StartOrder[j];
                slotCarDerby_StartOrder[j] = temp;
            }
        }
    }
    slotCarDerby_StartSlotNo = 0;
    slotCarDerby_NextRank = 1;
    slotCarDerby_StartSlotCount = 1;
}

// Stops the engine sound of a car and plays another sound.
void slotCarDerby_CarSoundPlay(SlotCar *car, s16 seNo) {
    if (car->seNo >= 0) {
        HuAudFXStop(car->seNo);
    }
    car->seNo = -1;
    if (seNo >= 0) {
        HuAudFXPlayPlayerChecked(seNo, car->playerNo);
        car->seWait = 30;
    }
}

// Puts the car of an object on the line.
void slotCarDerby_CarStartSet(omObjData *obj) {
    SlotCar *car;
    s32 playerNo;
    s32 no;
    s32 i;

    playerNo = slotCarDerby_StartSlotNo;
    if (playerNo < CAR_NUM) {
        slotCarDerby_StartSlotNo++;
        no = slotCarDerby_StartOrder[playerNo];
        slotCarDerby_StartSlotCount = slotCarDerby_StartSlotNo;
        car = &slotCarDerby_Cars[no];
        car->flags = CAR_ACTIVE;
        car->state = CAR_WAIT;
        car->playerNo = playerNo;
        car->seNo = car->unk78 = -1;
        car->slide = 0;
        car->obj = obj;
        obj->work[1] = no;
        for (i = 0; i < slotCarDerby_StartPoints[slotCarDerby_CourseNo][no]; i++) {
            car->start += slotCarDerby_TrackLengths[i];
        }
        car->start += slotCarDerby_StartOffsets[slotCarDerby_CourseNo];
        slotCarDerby_MotionSpeedSet(obj->model[0], 0.0f);
    }
}

// Sets up the car of a player.
void slotCarDerby_CarSetup(omObjData *obj) {
    slotCarDerby_CarStartSet(obj);
    MgPlayerMotionSet(obj, 0);
    slotCarDerby_MotionSpeedSet(obj->model[0], 0.0f);
}

// Returns the car of an object.
SlotCar *slotCarDerby_CarGet(omObjData *obj) {
    return &slotCarDerby_Cars[obj->work[1]];
}

// Lets cars bump into each other; returns the number of cars that still drive.
s32 slotCarDerby_CarBump(void) {
    struct {
        s8 hit[8];
        s16 no[CAR_NUM];
        f32 dist[CAR_NUM];
    } list;
    SlotCar *car;
    SlotCar *other;
    s16 num;
    s32 i;
    s32 j;
    s32 k;
    f32 limit;
    f32 dist;
    f32 d;

    num = 0;
    car = slotCarDerby_Cars;
    for (i = 0; i < CAR_NUM; i++, car++) {
        if ((car->flags & CAR_ACTIVE) && (car->state == CAR_RACE || car->state == CAR_GOAL)) {
            list.hit[num] = 0;
            list.no[num] = i;
            dist = car->start + car->dist;
            list.dist[num] = fmod(dist, slotCarDerby_TrackTotal);
            num++;
        }
    }
    if (num < 2) {
        return num;
    }
    limit = slotCarDerby_Game.state == DERBY_GAME_RACE ? 15.0f : 30.0f;
    for (i = 0; i < num; i++) {
        for (j = 0; j < num; j++) {
            if (i != j) {
                dist = list.dist[j] - list.dist[i];
                if (dist < 0.0) {
                    dist += slotCarDerby_TrackTotal;
                }
                if (!(dist > SMALLEST_DIST)) {
                    car = &slotCarDerby_Cars[list.no[i]];
                    other = &slotCarDerby_Cars[list.no[j]];
                    dist = 0.0f;
                    for (k = 0; k < 3; k++) {
                        d = (&car->pos.x)[k] - (&other->pos.x)[k];
                        dist += d * d;
                    }
                    if (!(limit < sqrtf(dist))) {
                        list.hit[j] = -1;
                        if (list.hit[i] == 0) {
                            list.hit[i] = 1;
                        }
                        if (slotCarDerby_Game.state == 2) {
                            slotCarDerby_CarSoundPlay(car, 324);
                        }
                    }
                }
            }
        }
    }
    j = num;
    for (i = 0; i < num; i++) {
        if (list.hit[i] != 0) {
            car = &slotCarDerby_Cars[list.no[i]];
            if (list.hit[i] > 0) {
                if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
                    slotCarDerby_CarEffectAdd(2, car);
                }
            } else if (slotCarDerby_Game.state != DERBY_GAME_RACE) {
                car->speed = 10.5f;
            } else {
                car->state = CAR_FALL;
                car->time = car->isStarted = 0;
                j--;
            }
        }
    }
    return j;
}

// Shows an effect at the car: 0 fire, 1 smoke, 2 a flash of light.
void slotCarDerby_CarEffectAdd(s16 type, SlotCar *car) {
    f32 offsetZ[3] = { -8.0f, -10.0f, 10.0f };
    f32 offsetY[3] = { -0.0f, -5.0f, 0.0f };
    Vec pos;
    Vec dir;
    Vec rot;
    HuMtx4F mtx;

    slotCarDerby_TrackPosGet(car->start, car->dist, offsetZ[type], &pos, &dir);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    slotCarDerby_DirToAngles(&dir, &rot.x);
    if (type < 2) {
        if (type == 0) {
            slotCarDerby_TrackPosGet(car->start, car->dist, car->speed, &pos, &dir);
            HuMtxTransF(mtx, pos.x, pos.y, pos.z);
        } else {
            HuMtxTransF(mtx, car->pos.x, car->pos.y, car->pos.z);
        }
        MtxRotate(mtx, car->rot.x, car->rot.y, car->rot.z);
        slotCarDerby_MtxVecApply(mtx, 0.0f, 0.0f, offsetZ[type], &pos.x);
    }
    pos.y += offsetY[type];
    if (type < 2) {
        slotCarDerby_EffectAdd(type, &pos, &rot);
    } else {
        MgHitEffStart(1, pos.x * 10.0, pos.y * 10.0, pos.z * 10.0);
    }
}

// Sets the speed of a motion.
void slotCarDerby_MotionSpeedSet(s16 model, f32 time) {
    HmfModel *hmfModel = &HmfModelData[model];

    hmfModel->motionSpeed = time;
}

// Sets up the car of the first player.
void slotCarDerby_Car1Init(omObjData *obj) {
    slotCarDerby_CarInit(obj, 0);
}

// Sets up the car of the second player.
void slotCarDerby_Car2Init(omObjData *obj) {
    slotCarDerby_CarInit(obj, 1);
}

// Sets up the car of the third player.
void slotCarDerby_Car3Init(omObjData *obj) {
    slotCarDerby_CarInit(obj, 2);
}

// Sets up the car of the fourth player.
void slotCarDerby_Car4Init(omObjData *obj) {
    slotCarDerby_CarInit(obj, 3);
}

const char *slotCarDerby_BodyNames[] = { // the part with the head, for each character
    "atama_2", "Luigi1-atama_2", "C002_000b-bmerge10_1", "c003_000-head_1", "Luigi1-atama_1",
    "c005_000-bmerge1", "c100_1-atama",
};

u16 slotCarDerby_CarFiles[] = { 0, 1, 2, 3, 4, 5, 6, 0 };
f32 slotCarDerby_HeadScales[] = { 1.2f, 1.45f, 1.3f, 1.2f, 1.0f, 1.1f, 0.9f };

f32 slotCarDerby_HeadOffsets[][2] = {
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 10.0f, -20.0f },
    { 0 },
};

SlotCarCurve slotCarDerby_TrackCurves1[] = {
    { 3, 10, 2 },
    { 34, 35, 4 },
    { 36, 41, 4 },
    { 48, 53, 4 },
    { 55, 56, 4 },
    { 57, 62, 3 },
    { 69, 74, 3 },
    { 76, 77, 4 },
    { 78, 83, 2 },
    { 255, 255, 255 },
};

SlotCarCurve slotCarDerby_TrackCurves2[] = {
    { 0, 6, 4 },
    { 6, 9, 1 },
    { 28, 32, 4 },
    { 32, 38, 1 },
    { 38, 41, 4 },
    { 49, 51, 4 },
    { 58, 62, 3 },
    { 62, 68, 2 },
    { 68, 71, 3 },
    { 79, 81, 4 },
    { 82, 84, 4 },
    { 88, 92, 2 },
    { 92, 98, 3 },
    { 98, 101, 2 },
    { 109, 111, 4 },
    { 112, 114, 3 },
    { 118, 119, 1 },
    { 255, 255, 255 },
};

f32 slotCarDerby_CameraStart1[] = { 40.0f, -60.0f, 0.0f, 200.0f, 80.0f, 440.0f };
f32 slotCarDerby_CameraStart2[] = { 60.0f, -60.0f, 0.0f, 240.0f, 120.0f, 500.0f };
f32 slotCarDerby_DefaultView1[] = { 0.0f, 80.0f, 0.0f, 0.0f, 200.0f, 600.0f };
f32 slotCarDerby_DefaultView2[] = { 0.0f, 80.0f, 0.0f, 0.0f, 400.0f, 700.0f };
f32 *slotCarDerby_DefaultViews[] = { slotCarDerby_DefaultView1, slotCarDerby_DefaultView2 }; // when no car has to be in the picture
f32 slotCarDerby_CameraFollowRate = 0.0f;

ViewPoint slotCarDerby_IntroViews[] = {
    { { -100.0f, 173.6f, 75.4f }, 0.12f },
    { { 0.0f, 160.0f, 160.0f }, 0.12f },
    { { -120.0f, 180.0f, 180.0f }, 0.12f },
    { { 150.0f, 200.0f, 0.0f }, 0.12f },
    { { 240.0f, 140.0f, 0.0f }, 0.12f },
    { { 140.0f, 170.0f, 180.0f }, 0.12f },
    { { 0.0f, 180.0f, 75.4f }, 0.2f },
    { { 80.0f, 160.0f, 40.0f }, 0.2f },
    { { -80.0f, 160.0f, 40.0f }, 0.2f },
};

s16 slotCarDerby_EngineSound = -1;
s16 slotCarDerby_ResultWait = 0;
f32 slotCarDerby_IntroRate = 0.0f;
f32 D_80100E98_SlotCarDerby[2] = { 0 };
s32 slotCarDerby_StageState = 0;
s32 slotCarDerby_IsRecordStopped = 0;
s32 slotCarDerby_AnimBufferNo = 0;
s32 slotCarDerby_StageNo = 0;
s32 slotCarDerby_RaceTime = 0;
s32 slotCarDerby_RecordTime = 0;
s32 slotCarDerby_IsNewRecord = 0;
s32 slotCarDerby_IsStarterRacing = 0; // the character of the starter drives a car

Vec slotCarDerby_StarterPos[] = {
    { -85.0f, 183.6f, 75.4f },
    { 167.0f, 183.6f, 13.0f },
};

f32 slotCarDerby_DigitX[] = { -71.0f, -39.0f, -14.0f, 18.0f, 43.0f, 68.0f };
f32 slotCarDerby_DigitZ[] = { 21.0f, -35.0f };
f32 slotCarDerby_MarkX[] = { -55.0f, 2.0f };

Vec3f slotCarDerby_SignPos[] = {
    { -85.0f, 160.08f, 79.0f },
    { 167.0f, 160.08f, 17.0f },
};

s32 slotCarDerby_DigitSprX[] = { 0, 16, 28, 48, 60, 4, 36 };
s32 slotCarDerby_RecordDigits[] = { 5, 0, 0, 0, 0, 10, 11 };
s32 slotCarDerby_MarkFiles[] = { 27, 28 };
s32 slotCarDerby_SignTimes[] = { 30, 2, 27, 2, 27, 2 };
s32 slotCarDerby_TimeDigits[5] = { 0 };
s32 D_80100F84_SlotCarDerby = 0;
s16 slotCarDerby_TexFilters[] = { 0, 12288, 8192, 0 };

// Creates the car and the driver of a player.
void slotCarDerby_CarInit(omObjData *obj, s32 playerNo) {
    MgPlayerData *data;
    HmfNodeData *head;
    u32 character;
    s32 file;
    s16 no = playerNo;

    obj->func_ptr = slotCarDerby_CarMain;
    obj->work[0] = no;
    OBJ_WORK_ALLOC(obj, MgPlayerData);
    data = obj->data;
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    memset(data->motions, 0, obj->mtncnt * sizeof(MgPlayerMotion));
    character = GwPlayer[(s16)playerNo].character;
    if ((slotCarDerby_GameMode == 2) & ((s16)playerNo == 3)) {
        character = 6;
    }
    if (character < 6) {
        s32 dir = CharFileNoTbl[character].motionDir;

        file = CharFileNoTbl[character].model[1];
        dir |= file;
        file = dir;
    } else {
        character = 6;
        file = 0x70000;
    }
    obj->model[1] = LoadFormFile(file, 0x6BD);
    obj->model[0] = LoadFormFile(slotCarDerby_CarFiles[character] | 0x390000, 0x6B9);
    Hu3DMotionKill(HmfModelData[obj->model[1]].motionNo);
    head = Hu3DModelObjGroupGet(obj->model[0], "head");
    slotCarDerby_CarHeads[obj->work[0]] = head;
    Hu3DModelObjLink(obj->model[1], slotCarDerby_BodyNames[character], obj->model[0], "head");
    head->pos.y += slotCarDerby_HeadOffsets[character][0];
    head->pos.z += slotCarDerby_HeadOffsets[character][1];
    head->scale.x = slotCarDerby_HeadScales[character];
    head->scale.y = slotCarDerby_HeadScales[character];
    head->scale.z = slotCarDerby_HeadScales[character];
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.4f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    data->loopCount = 0xFFFF;
    MgPlayerMotionRegister(obj, 0, 0x390007, 1, 0);
    HmfModelData[obj->model[0]].motionNo = 0;
    data->padNo = GwPlayer[no].port;
    slotCarDerby_CarSetup(obj);
    slotCarDerby_CarGet(obj)->character = character;
}

// One step of a car.
void slotCarDerby_CarMain(omObjData *obj) {
    SlotCar *car;
    s16 wait;
    s32 speed;

    if (slotCarDerby_IsGameClosed == 0) {
        speed = 0;
        if (slotCarDerby_Game.state == 2) {
            speed = slotCarDerby_CarPowerGet(obj);
        }
        slotCarDerby_CarUpdate(obj, speed);
        car = slotCarDerby_CarGet(obj);
        wait = car->seWait;
        if (wait != 0) {
            car->seWait = wait - 1;
        }
        MgPlayerMotionUpdate(obj);
    }
}

// Returns how far the stick of a player is pushed, as a speed from 0 to 100.
s32 slotCarDerby_CarPowerGet(omObjData *obj) {
    SlotCar *car;
    s32 speed;
    s32 step;
    s32 base;
    s32 isNew;
    s32 temp;
    u8 level;
    u8 slow;
    s8 port;

    car = slotCarDerby_CarGet(obj);
    car->isHuman = 0;
    level = GwPlayer[obj->work[0]].cpu_difficulty & 3;
    slow = 4 - level;
    port = ((MgPlayerData *)obj->data)->padNo;
    if (!(GwPlayer[obj->work[0]].flags & PLAYER_IS_CPU)) {
        temp = kmc_sqrtf(ContStkX[port] * ContStkX[port] + ContStkY[port] * ContStkY[port]) / 64.0f * 5.0f;
        if (temp > 5) {
            temp = 5;
        }
        speed = slotCarDerby_SpeedLevels[temp];
        if (speed != 0) {
            speed += slotCarDerby_PlaceSpeeds[car->place];
        }
        if (speed > 100) {
            speed = 100;
        }
        car->isHuman = 1;
        if (speed < 10 || speed > 90) {
            rand16();
        }
    } else if (slotCarDerby_GameMode == 0) {
        step = 1600 - slow * 200;
        if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            speed = car->comGoal;
            isNew = 0;
            if (car->comStep == 0) {
                if (RANDOM(100) < slow * 8) {
                    isNew = 1;
                }
                car->comError = RANDOM(100);
            } else if (car->overSpeed == 0 && (car->comStep & 7) == 1) {
                isNew = 1;
            }
            if (isNew) {
                speed = 10000 - (slotCarDerby_TrackSpeedGet(car->start + car->dist + 40.0) + slotCarDerby_PlaceSpeeds[car->place]) * 100;
                if (speed < 0) {
                    speed = 0;
                }
                isNew = slow + 1;
                if (isNew > 4) {
                    isNew = 4;
                }
                base = 9900 - RANDOM(300);
                speed = base - speed * isNew / 4 - car->comError;
            }
            if (car->overSpeed == 0) {
                car->comReact = slow * 2 + RANDOM(slow * 2) + car->comError * 0.03;
            } else {
                if (car->overSpeed > 20 - car->comReact) {
                    speed = 0;
                    car->comStep = 0;
                }
                step = 4500 / (car->comReact + 1) - RANDOM(slow * 100) - car->comError * 0.5;
            }
            car->comGoal = speed;
        }
        if (car->comGoal > car->comSpeed) {
            car->comSpeed += step;
            if (car->comSpeed > car->comGoal) {
                car->comSpeed = car->comGoal;
            }
        } else {
            car->comSpeed -= step;
            if (car->comSpeed < car->comGoal) {
                car->comSpeed = car->comGoal;
            }
        }
        speed = car->comSpeed * 0.01;
        car->comStep++;
    } else {
        if (car->character == 6) {
            slow = 1;
            if (slotCarDerby_IsComSlow != 0 && car->comTime < car->comError * 4 + 390) {
                slow = 2;
            }
        } else {
            slow = 3;
            if (slotCarDerby_IsComSlow != 0 && car->comTime > 600 - car->comError * 2) {
                slow = 5;
            }
        }
        if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            speed = car->comGoal;
            if (car->overSpeed == 0 && (car->comStep & 7) == 1) {
                speed = 9800 - RANDOM(280);
                speed -= slow * 200;
                if (level == 5) {
                    speed -= car->comError * 5;
                }
            }
            if (car->comTime == 0) {
                car->comError = RANDOM(100);
                if (slotCarDerby_IsComSlow != 0 && car->character == 6) {
                    speed = 10000;
                }
            }
            if (car->overSpeed == 0) {
                car->comReact = 20 - slow * 2;
            } else if (car->overSpeed > car->comReact) {
                speed = 0;
                car->comStep = 0;
            }
            car->comGoal = speed;
        }
        if (car->comGoal > car->comSpeed) {
            car->comSpeed += 1700 - slow * 200;
            if (car->comSpeed > car->comGoal) {
                car->comSpeed = car->comGoal;
            }
        } else {
            car->comSpeed -= 1700 - slow * 200;
            if (car->comSpeed < car->comGoal) {
                car->comSpeed = car->comGoal;
            }
        }
        speed = car->comSpeed * 0.01;
        car->comStep++;
        car->comTime++;
    }
    if (speed < 0) {
        speed = 0;
    } else if (speed > 100) {
        speed = 100;
    }
    return speed;
}

// Moves a car; speed is 0 to 100.
void slotCarDerby_CarUpdate(omObjData *obj, s32 speed) {
    HuMtx4F mtx;
    HuMtx4F dirMtx;
    Vec rot;
    Vec pos;
    SlotCar *car;
    HmfNodeData *head;
    f32 power;
    f32 angle;
    f64 rate;

    power = speed * 0.01;
    car = slotCarDerby_CarGet(obj);
    if (car->state == CAR_WAIT && slotCarDerby_Game.state == DERBY_GAME_RACE) {
        car->state = CAR_RACE;
        car->time = car->isStarted = 0;
    }
    switch (car->state) {
        case CAR_GONE:
            break;
        case CAR_RACE:
            slotCarDerby_CarRace(obj, power);
            break;
        case CAR_GOAL:
            slotCarDerby_CarGoal(obj);
            break;
        case CAR_FALL:
            slotCarDerby_CarFall(obj);
            break;
        case CAR_WAIT:
            slotCarDerby_CarWait(obj);
            break;
    }
    car->time++;
    if (car->flags & CAR_ON_ROAD) {
        car->rollAngle -= 24.0;
        if (car->rollAngle < 0.0) {
            if (car->overSpeed != 0 || car->stall != 0) {
                car->rollAngle += 360.0;
            } else {
                car->rollAngle = 0.0f;
            }
        }
        if (car->stall != 0) {
            angle = sindf(car->rollAngle) * 45.0;
        } else {
            angle = car->overSpeed;
            if (angle > 20.0f) {
                angle = 20.0f;
            }
            angle = (angle + 40.0f) * sindf(car->rollAngle);
        }
        HuMtxIdentF(mtx);
        HuMtxIdentF(dirMtx);
        HuMtxRotAxisF(mtx, angle + car->spin, 0.0f, 1.0f, 0.0f);
        mtx[3][3] = 1.0f;
        slotCarDerby_DirToAngles(&car->dir, &rot.x);
        MtxRotate(dirMtx, rot.x, rot.y, rot.z);
        HuMtxCatF(mtx, dirMtx, mtx);
        slotCarDerby_MtxToRot(mtx, &car->rot);
        rate = car->speed / 7.0 * 2.5;
        slotCarDerby_MotionSpeedSet(obj->model[0], rate);
        if (((car->time + car->playerNo) & 3) == 0 && car->rollAngle != 0.0f) {
            slotCarDerby_CarEffectAdd(1, car);
        }
        head = slotCarDerby_CarHeads[obj->work[0]];
        if (head != (HmfNodeData *)-1 && car->spinTime == 0) {
            head->rot.x = car->headRot.x;
            head->rot.z = car->headRot.z;
            slotCarDerby_TrackPosGet(car->start, car->dist, car->speed * 12.0f + 1.0, &pos, &rot);
            pos.x -= car->pos.x;
            pos.y -= car->pos.y;
            pos.z -= car->pos.z;
            slotCarDerby_DirToAngles(&pos, &rot.x);
            angle = rot.y - car->rot.y;
            if (angle < 0.0) {
                angle += 360.0;
            }
            if (angle > 180.0) {
                angle -= 360.0;
            }
            head->rot.y = angle * 0.75;
            HuMtxTransF(head->mtx, head->basePos.x, head->basePos.y, head->basePos.z);
            MtxRotate(head->mtx, head->rot.x, head->rot.y, head->rot.z);
            MtxScale(head->mtx, head->scale.x, head->scale.y, head->scale.z);
        }
    }
    if (car->blink != 0) {
        HmfModelData[obj->model[0]].attr ^= 4;
        if (--car->blink == 0) {
            HmfModelData[obj->model[0]].attr |= 4;
            HmfModelData[obj->model[0]].motionAttr |= 1;
            car->state = CAR_GONE;
        }
    }
    obj->trans.x = car->pos.x * 10.0;
    obj->trans.y = car->pos.y * 10.0;
    obj->trans.z = car->pos.z * 10.0;
    obj->rot.x = car->rot.x;
    obj->rot.y = car->rot.y;
    obj->rot.z = car->rot.z;
}

// Turns the head of the driver to the point that is ahead.
void slotCarDerby_DriverHeadTurn(SlotCar *car, f32 ahead) {
    Vec pos;
    Vec dir;
    Vec rot;
    f32 angle;

    slotCarDerby_TrackPosGet(car->start, car->dist, ahead, &pos, &dir);
    slotCarDerby_DirToAngles(&car->dir, &pos.x);
    slotCarDerby_DirToAngles(&dir, &rot.x);
    car->headRot.y = pos.y;
    angle = rot.y - pos.y;
    if (angle < 0.0f) {
        angle += 360.0;
    }
    if (angle > 180.0) {
        angle -= 360.0;
    }
    car->headRot.z = angle * 0.3;
}

// A car in the race; power is 0 to 1.
void slotCarDerby_CarRace(omObjData *obj, f32 power) {
    Vec pos;
    Vec dir;
    SlotCar *car;
    f32 speed;
    f32 step;
    f32 dist;
    f32 pitch;
    f32 cur;
    f64 base;
    s32 limit;

    car = slotCarDerby_CarGet(obj);
    if (car->spinTime != 0) {
        power = 0.1f;
        car->spinTime--;
    }
    if (car->time == 0 && car->isStarted == 0) {
        car->isStarted = 1;
        if (power != 0.0f) {
            car->stall = 1;
            slotCarDerby_CarSoundPlay(car, 0x2D6);
        }
    }
    step = power * CAR_MAX_SPEED;
    cur = car->speed;
    if (car->speed < step) {
        speed = cur + CAR_MAX_SPEED * 0.02;
        if (speed > step) {
            speed = step;
        }
    } else if (cur > step) {
        base = cur;
        if (car->slide != 0) {
            speed = base - (f32)(20 - car->slide) / 10.0 * (CAR_MAX_SPEED * 0.06);
        } else {
            speed = car->speed - CAR_MAX_SPEED * 0.06;
        }
        if (speed < step) {
            speed = step;
        }
    } else {
        speed = car->speed;
    }
    car->speed = speed;
    step = speed;
    if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
        if (car->seNo < 0 && car->seWait == 0) {
            car->seNo = HuAudFXPlayPlayerChecked(0x2D8, car->playerNo);
        }
        if (car->seNo >= 0) {
            pitch = speed / CAR_MAX_SPEED - 0.2;
            if (pitch >= 0.0) {
                pitch = pitch / 0.8 * 1000.0 - 400.0;
            } else {
                pitch = pitch / 0.2 * 1400.0 - 400.0;
            }
            HuAudFXPitchSet(car->seNo, (s16)pitch);
        }
    }
    if (car->stall != 0) {
        speed = 0.0f;
        car->speed = speed;
        step = speed;
        if (++car->stall > 30) {
            car->stall = 0;
        }
    }
    dist = car->dist;
    car->dist = slotCarDerby_TrackPosGet(car->start, dist, step, &car->pos, &car->dir);
    if (car->flags & CAR_LAP_END) {
        if (slotCarDerby_GameMode == 0) {
            HmfModelData[obj->model[0]].attr ^= 4;
        }
    } else if (dist > slotCarDerby_TrackTotal * 0.9 && car->dist < slotCarDerby_TrackTotal * 0.1) {
        car->flags |= CAR_LAP_END;
        if (car->rank == 0) {
            car->rank = slotCarDerby_NextRank++;
            if (car->rank == 1) {
                slotCarDerby_GoalTime = 1;
                if (slotCarDerby_GameMode != 0) {
                    if (GwPlayer[obj->work[0]].group == 0) {
                        slotCarDerby_IsHumanWin = 1;
                    }
                } else if (!(GwPlayer[obj->work[0]].flags & 1)) {
                    slotCarDerby_IsHumanWin = 1;
                }
            }
        }
        car->overSpeed = 0;
        slotCarDerby_Game.viewTime = 60;
        slotCarDerby_NewRecordNum += slotCarDerby_RecordStop(car->playerNo, 1);
    }
    limit = slotCarDerby_TrackSpeedGet(car->dist + car->start) + slotCarDerby_PlaceSpeeds[car->place];
    if (limit > 100) {
        limit = 100;
    }
    speed = limit * CAR_MAX_SPEED / 100.0;
    if (speed < step && (!(car->flags & CAR_LAP_END) & (power != 0.0f))) {
        if (car->overSpeed == 0) {
            omVibrate(car->playerNo, 10, 0, 10);
            slotCarDerby_CarSoundPlay(car, 0x2D6);
        } else if ((car->overSpeed & 3) == 0) {
            omVibrate(car->playerNo, 2, 3, 10);
        }
        if (car->overSpeed++ > 25) {
            if (power > 0.0f) {
                car->spinTime = 40;
                car->spin = 0.0f;
            }
            car->overSpeed = 0;
            omVibrate(car->playerNo, 2, 2, 20);
            slotCarDerby_CarSoundPlay(car, 0x2DC);
        }
    } else {
        car->overSpeed = 0;
    }
    if (car->overSpeed > 7) {
        car->slide = car->overSpeed - 6;
    }
    if (car->slide != 0) {
        car->slide--;
        if (car->slide < 0) {
            car->slide = 0;
        }
    }
    car->flags |= CAR_ON_ROAD;
    if (car->spinTime == 0) {
        slotCarDerby_DriverHeadTurn(car, -car->speed * 16.0f);
        car->spin = 0.0f;
    } else {
        car->headRot.y = 0.0f;
        car->spin += 27.0;
        if (car->spin > 360.0f) {
            car->spin -= 360.0f;
        }
        if ((car->spinTime & 3) == 0) {
            slotCarDerby_CarEffectAdd(1, car);
        }
    }
    slotCarDerby_CameraPointAdd(&car->pos, 0.2f);
    speed = car->isHuman != 0 ? 80.0f : 20.0f;
    slotCarDerby_TrackPosGet(car->start, car->dist, speed, &pos, &dir);
    slotCarDerby_CameraPointAdd(&pos, 0.2f);
    if ((car->time & 0xF) == 0 && car->speed >= CAR_MAX_SPEED * 0.9) {
        slotCarDerby_CarEffectAdd(0, car);
    }
}

// A car after the race.
void slotCarDerby_CarGoal(omObjData *obj) {
    Vec rot;
    Vec nextDir;
    Vec nextRot;
    SlotCar *car;
    Vec3f *dir;
    Vec3f *pos;
    s16 seNo;

    car = slotCarDerby_CarGet(obj);
    (&HmfModelData[obj->model[0]])->attr &= ~4;
    car->speed += 0.14;
    if (car->speed > 5.6000000000000005) {
        car->speed = 5.6f;
    }
    seNo = car->seNo;
    if (seNo >= 0) {
        HuAudFXStop(seNo);
    }
    car->seNo = -1;
    pos = &car->pos;
    dir = &car->dir;
    car->dist = slotCarDerby_TrackPosGet(car->start, car->dist, car->speed, pos, dir);
    slotCarDerby_DriverHeadTurn(car, -car->speed * 16.0f);
    car->spin = 0.0f;
    if (car->rank == 1) {
        slotCarDerby_TrackPosGet(car->start, car->dist, car->speed * 10.0f, &rot, &nextDir);
        slotCarDerby_DirToAngles(&dir->x, &rot);
        slotCarDerby_DirToAngles(&nextDir, &nextRot);
        car->spin = nextRot.y - rot.y;
        slotCarDerby_CameraPointAdd(&pos->x, 0.5f);
        if (!(car->time & 0xF)) {
            slotCarDerby_CarEffectAdd(0, car);
        }
    }
    car->flags |= 0x10;
}

// A car that falls off the track.
void slotCarDerby_CarFall(omObjData *obj) {
    Vec rot;
    Vec pos;
    f32 height;
    SlotCar *car;
    s16 isFloor;
    s16 j;
    s16 i;

    car = slotCarDerby_CarGet(obj);
    if (car->time == 0 && car->isStarted == 0) {
        slotCarDerby_RecordStop(car->playerNo, 0);
        car->rank = 4;
        car->flags |= CAR_OUT;
        slotCarDerby_CarSoundPlay(car, 0x2D7);
        if (car->seNo >= 0) {
            HuAudFXStop(car->seNo);
        }
        car->seNo = car->unk78 = -1;
        omVibrate(car->playerNo, 30, 0, 30);
        CharFXPlayPlayer(0x45F, obj->work[0]);
        car->vel.x = car->dir.x * 8.0;
        car->vel.y = car->dir.y * 8.0 + 8.0;
        car->vel.z = car->dir.z * 8.0;
    }
    for (i = 0; i < 3; i++) {
        (&car->pos.x)[i] += (&car->vel.x)[i];
        (&rot.x)[i] = -(&car->vel.x)[i];
    }
    car->vel.y -= 1.0;
    if (car->vel.y < -20.0) {
        car->vel.y = -20.0f;
    }
    if (car->vel.y < 0.0f) {
        isFloor = slotCarDerby_TrackFloorGet(&car->pos.x, &height);
        if (isFloor != 0) {
            if (isFloor > 0) {
                car->pos.y = height;
                car->vel.y = 8.0f;
                rot.x = 30.0f;
                rot.y = guRandom() % 90;
                rot.z = 0.0f;
                pos.y = car->pos.y;
                for (j = 0; j < 3; j++) {
                    pos.x = car->pos.x + cosdf(rot.y) * 20.0f * 0.5;
                    pos.z = car->pos.z + sindf(rot.y) * 20.0f * 0.5;
                    slotCarDerby_EffectAdd(1, &pos, &rot);
                    rot.y = fmod(rot.y + 120.0, 360.0);
                }
            }
        } else if (car->blink == 0) {
            car->blink = 30;
        }
    }
    car->rot.y = fmod(car->rot.y + 30.0, 360.0);
    car->rot.z = fmod(car->rot.z + 15.0, 360.0);
    car->flags &= ~CAR_ON_ROAD;
    if (car->blink == 0) {
        slotCarDerby_CameraPointAdd(&car->pos.x, 0.2f);
    }
}

// A car that waits for the start.
void slotCarDerby_CarWait(omObjData *obj) {
    SlotCar *car;

    car = slotCarDerby_CarGet(obj);
    if (car->time == 0 && car->isStarted == 0) {
        slotCarDerby_TrackPosGet(car->start, 0.0f, 0.0f, &car->pos, &car->dir);
        car->flags |= CAR_ON_ROAD;
    }
    car->headRot.y = car->rot.y;
    car->headRot.x = car->headRot.z = 0.0f;
    if (car->seNo < 0) {
        car->seNo = HuAudFXPlayPlayerChecked(0x2D8, car->playerNo);
        HuAudFXPitchSet(car->seNo, -1800);
    }
}

// Returns the highest safe speed at a point of the track.
s32 slotCarDerby_TrackSpeedGet(f32 pos) {
    SlotCarCurve *curve;
    s32 type;

    if (pos >= 0.0f) {
        pos = fmod(pos, slotCarDerby_TrackTotal);
    } else {
        pos += slotCarDerby_TrackTotal;
    }
    curve = (slotCarDerby_CourseNo == 0) ? slotCarDerby_TrackCurves1 : slotCarDerby_TrackCurves2;
    type = 6;
    for (; curve->from != 255; curve++) {
        if (slotCarDerby_TrackDists[curve->from] <= pos && pos < slotCarDerby_TrackDists[curve->to]) {
            type = curve->type;
            break;
        }
    }
    return slotCarDerby_SpeedLevels[type] + 1;
}

// Finds the point that is step ahead of dist; returns its distance from the start.
f32 slotCarDerby_TrackPosGet(f32 start, f32 dist, f32 step, Vec3f *pos, Vec3f *dir) {
    f32 at;
    f32 sum;
    f32 prev;
    f32 part;
    f32 rate;
    s16 i;
    s16 j;

    dist += step;
    if (dist >= 0.0f) {
        dist = fmod(dist, slotCarDerby_TrackTotal);
    } else {
        dist += slotCarDerby_TrackTotal;
    }
    at = start + dist;
    if (at >= 0.0f) {
        at = fmod(at, slotCarDerby_TrackTotal);
    } else {
        at += slotCarDerby_TrackTotal;
    }
    sum = 0.0f;
    prev = 0.0f;
    for (i = 0; i < slotCarDerby_TrackPointNum; i++) {
        sum += slotCarDerby_TrackLengths[i];
        if (at <= sum) {
            break;
        }
        prev = sum;
    }
    if (i >= slotCarDerby_TrackPointNum) {
        i = 0;
        at -= slotCarDerby_TrackTotal;
        prev = 0.0f;
    }
    at -= prev;
    part = at / slotCarDerby_TrackLengths[i];
    rate = fabsf(part);
    if (rate >= 0.5) {
        rate -= 0.5;
    } else {
        rate += 0.5;
        i = (i != 0) ? i - 1 : slotCarDerby_TrackPointNum - 1;
    }
    j = (i < slotCarDerby_TrackPointNum - 1) ? i + 1 : 0;
    prev = slotCarDerby_TrackLengths[i] * 0.5;
    sum = prev + (slotCarDerby_TrackLengths[j] * 0.5);
    rate = slotCarDerby_CurveGet(rate, 0.0f, prev, sum) / sum;
    slotCarDerby_CurvePosGet(rate, &slotCarDerby_TrackCenters[i].x, &slotCarDerby_Track[j].x, &slotCarDerby_TrackCenters[j].x, &pos->x);
    slotCarDerby_CurveDirGet(rate, &slotCarDerby_TrackCenters[i].x, &slotCarDerby_Track[j].x, &slotCarDerby_TrackCenters[j].x, &dir->x);
    return dist;
}

// Finds the highest track piece under a point: 0 none, -1 all are above, 1 height is set.
s32 slotCarDerby_TrackFloorGet(f32 *pos, f32 *height) {
    Vec *middle;
    f32 *length;
    f32 x;
    f32 y;
    f32 z;
    f32 lowest;
    f32 size;
    s32 isFound;
    s32 i;

    lowest = 30000.0f;
    middle = &slotCarDerby_TrackCenters;
    length = slotCarDerby_TrackLengths;
    x = *pos++;
    y = *pos++;
    z = *pos;
    isFound = 0;
    for (i = 0; i < slotCarDerby_TrackPointNum; i++, middle++) {
        size = *length++ * 0.75;
        if (abs(middle->x - x) < size && abs(middle->z - z) < size) {
            isFound = 1;
            if (y <= middle->y && middle->y < lowest) {
                lowest = middle->y;
            }
        }
    }
    if (!isFound) {
        return 0;
    }
    if (lowest == 30000.0f) {
        return -1;
    }
    *height = lowest;
    return 1;
}

// A point of a curve through three points, one axis.
f32 slotCarDerby_CurveGet(f32 t, f32 a, f32 b, f32 c) {
    f32 inv = 1.0 - t;

    return inv * inv * a + 2.0 * (inv * t * b) + t * t * c;
}

// A point of a curve through three points.
void slotCarDerby_CurvePosGet(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out) {
    s32 i;

    for (i = 0; i < 3; i++) {
        *out++ = slotCarDerby_CurveGet(t, *p0++, *p1++, *p2++);
    }
}

// The direction of a curve, one axis.
f32 slotCarDerby_CurveSlopeGet(f32 t, f32 a, f32 b, f32 c) {
    return 2.0 * ((t - 1.0) * a + (1.0 - 2.0 * t) * b + t * c);
}

// The direction of a curve, with length 1.
void slotCarDerby_CurveDirGet(f32 t, f32 *a, f32 *b, f32 *c, f32 *out) {
    f32 v[3];
    f32 len;
    s32 i;

    for (i = 0; i < 3; i++) {
        v[i] = slotCarDerby_CurveSlopeGet(t, *a++, *b++, *c++);
    }
    len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len != 0.0f) {
        len = 1.0 / len;
        for (i = 0; i < 3; i++) {
            *out++ = len * v[i];
        }
    } else {
        *out++ = 0.0f;
        *out++ = 0.0f;
        *out = 1.0f;
    }
}

// Direction of a vector from 0 to 360.
f32 slotCarDerby_Atan2Deg(f32 x, f32 y) {
    f32 angle = atan2df(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

// Angles that point into a direction.
void slotCarDerby_DirToAngles(f32 *dir, f32 *out) {
    f32 xz = sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);

    *out++ = slotCarDerby_Atan2Deg(xz, -dir[1]);
    *out++ = slotCarDerby_Atan2Deg(dir[2], dir[0]);
    *out = 0.0f;
}

// Applies a matrix to a point.
void slotCarDerby_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

// Reads the angles of a matrix.
void slotCarDerby_MtxToRot(HuMtx4F mtx, Vec *rot) {
    f32 sinY;
    f32 cosY;

    rot->x = slotCarDerby_Atan2Deg(mtx[2][2], mtx[1][2]);
    rot->z = slotCarDerby_Atan2Deg(mtx[0][0], mtx[0][1]);
    sinY = -mtx[0][2];
    cosY = sqrtf(ABS(1.0 - sinY * sinY));
    if (rot->x > 90.0 && rot->x < 270.0 && rot->z > 90.0 && rot->z < 270.0) {
        rot->x = fmod(rot->x + 180.0, 360.0);
        rot->z = fmod(rot->z + 180.0, 360.0);
        cosY = -cosY;
    }
    rot->y = slotCarDerby_Atan2Deg(cosY, sinY);
}

// Places the camera at the start position of the course.
void slotCarDerby_CameraInit(void) {
    f32 *start[2] = { slotCarDerby_CameraStart1, slotCarDerby_CameraStart2 };
    f32 *src;
    s32 no;
    SlotCarView *view;
    f32 d;
    f32 sum;

    gCameraList->fov = 45.0f;
    gCameraList->near = 80.0f;
    gCameraList->far = 16000.0f;
    gCameraList->up.x = gCameraList->up.z = 0.0f;
    gCameraList->up.y = 1.0f;
    no = 0;
    view = &slotCarDerby_Views[no];
    src = start[slotCarDerby_CourseNo];
    slotCarDerby_Views[no].at[0] = view[1].at[0] = *src++;
    slotCarDerby_Views[no].at[1] = view[1].at[1] = *src++;
    slotCarDerby_Views[no].at[2] = view[1].at[2] = *src++;
    slotCarDerby_Views[no].eye[0] = view[1].eye[0] = *src++;
    slotCarDerby_Views[no].eye[1] = view[1].eye[1] = *src++;
    slotCarDerby_Views[no].eye[2] = view[1].eye[2] = *src;
    d = slotCarDerby_Views[no].eye[0] - slotCarDerby_Views[no].at[0];
    sum = d * d;
    d = slotCarDerby_Views[no].eye[1] - slotCarDerby_Views[no].at[1];
    sum += d * d;
    d = slotCarDerby_Views[no].eye[2] - slotCarDerby_Views[no].at[2];
    sum += d * d;
    view->dist = (&view[1])->dist = sqrtf(sum);
    slotCarDerby_CameraPointNum = 0;
}

// Adds a point that the camera has to show in this frame.
void slotCarDerby_CameraPointAdd(f32 *pos, f32 speed) {
    if (slotCarDerby_CameraPointNum < VIEW_POINT_MAX) {
        slotCarDerby_CameraPoints[slotCarDerby_CameraPointNum].pos[0] = *pos++;
        slotCarDerby_CameraPoints[slotCarDerby_CameraPointNum].pos[1] = *pos++;
        slotCarDerby_CameraPoints[slotCarDerby_CameraPointNum].pos[2] = *pos;
        slotCarDerby_CameraPoints[slotCarDerby_CameraPointNum].speed = speed;
        slotCarDerby_CameraPointNum++;
    }
}

// Unused in the game: the same with whole numbers, 100 for 1.0.
void slotCarDerby_CameraPointAddInt(s32 x, s32 y, s32 z, s32 speed) {
    Vec pos;

    pos.x = x * 0.01;
    pos.y = y * 0.01;
    pos.z = z * 0.01;
    slotCarDerby_CameraPointAdd(&pos.x, speed * 0.01);
}

// Moves the camera so that it shows all points.
void slotCarDerby_CameraMain(Vec *pos) {
    f32 max[3];
    f32 min[3];
    HuMtx4F mtx;
    Vec out;
    Vec up;
    SlotCarView *view;
    SlotCarView *shown;
    f32 *high;
    f32 *low;
    f32 speed;
    f32 dist;
    f32 value;
    f64 slope;
    s32 i;
    s32 j;

    speed = 0.0f;
    view = &slotCarDerby_Views[0];
    view->eye[0] = pos->x;
    view->eye[1] = pos->y;
    view->eye[2] = pos->z;
    up.x = up.z = speed;
    up.y = 1.0f;
    shown = view + 1;
    if (slotCarDerby_CameraPointNum != 0) {
        for (i = 0; i < 3; i++) {
            max[i] = -30000.0f;
            min[i] = 30000.0f;
        }
        for (i = 0; i < slotCarDerby_CameraPointNum; i++) {
            high = max;
            low = min;
            for (j = 0; j < 3; j++) {
                if (slotCarDerby_CameraPoints[i].pos[j] > *high) {
                    *high = slotCarDerby_CameraPoints[i].pos[j];
                }
                if (slotCarDerby_CameraPoints[i].pos[j] < *low) {
                    *low = slotCarDerby_CameraPoints[i].pos[j];
                }
                high++;
                low++;
            }
        }
        if (slotCarDerby_Game.state == DERBY_GAME_GOAL) {
            view->eye[1] = 300.0 - view->at[2] / 1.5;
        }
        for (i = 0; i < 3; i++) {
            view->at[i] = min[i] + (max[i] - min[i]) * 0.5;
            view->eye[i] -= view->at[i];
        }
        if (slotCarDerby_Game.state == DERBY_GAME_RACE) {
            view->eye[0] = 0.0f;
        }
        for (i = 0; i < slotCarDerby_CameraPointNum; i++) {
            for (j = 0; j < 3; j++) {
                slotCarDerby_CameraPoints[i].pos[j] -= view->at[j];
            }
        }
        HuGuLookAtF(mtx, view->eye[0], view->eye[1], view->eye[2], 0.0f, 0.0f, 0.0f, up.x, up.y, up.z);
        mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
        dist = 0.0f;
        slope = sindf(gCameraList->fov * 0.5) / cosdf(gCameraList->fov * 0.5);
        for (i = 0; i < slotCarDerby_CameraPointNum; i++) {
            slotCarDerby_MtxVecApply(mtx, slotCarDerby_CameraPoints[i].pos[0], slotCarDerby_CameraPoints[i].pos[1], slotCarDerby_CameraPoints[i].pos[2], &out.x);
            max[0] = fabs(fabs(out.x) / slope) + out.z;
            max[1] = fabs(fabs(out.y) / slope) + out.z;
            value = max[0] >= max[1] ? max[0] : max[1];
            max[2] = value;
            max[2] *= 1.0 - max[2] / 6000.0 * 0.3;
            if (max[2] > dist) {
                dist = max[2];
            }
        }
        dist *= 1.0 / 0.9;
        if (dist > 600.0) {
            dist = 600.0f;
        } else if (dist < 40.0) {
            dist = 40.0f;
        }
        view->dist = dist;
    } else {
        high = slotCarDerby_DefaultViews[slotCarDerby_CourseNo];
        view->at[0] = *high++;
        view->at[1] = *high++;
        view->at[2] = *high++;
        view->eye[0] = *high++;
        view->eye[1] = *high++;
        view->eye[2] = *high;
        value = view->eye[0] - view->at[0];
        speed = value * value;
        value = view->eye[1] - view->at[1];
        speed += value * value;
        value = view->eye[2] - view->at[2];
        speed += value * value;
        view->dist = sqrtf(speed);
        slotCarDerby_CameraFollowRate += 0.002;
        if (slotCarDerby_CameraFollowRate > 0.075) {
            slotCarDerby_CameraFollowRate = 0.075f;
        }
        speed = slotCarDerby_CameraFollowRate;
    }
    j = 0;
    for (i = 0; i < slotCarDerby_CameraPointNum; i++) {
        if (slotCarDerby_CameraPoints[i].speed != 0.0f) {
            speed += slotCarDerby_CameraPoints[i].speed;
        }
        j++;
    }
    if (j != 0) {
        speed /= j;
    }
    for (i = 0; i < 3; i++) {
        shown->at[i] = (view->at[i] - shown->at[i]) * speed + shown->at[i];
        shown->eye[i] = (view->eye[i] - shown->eye[i]) * speed + shown->eye[i];
    }
    shown->dist = (view->dist - shown->dist) * speed + shown->dist;
    CZoom = shown->dist * 10.0;
    slotCarDerby_DirToAngles((Vec *)shown->eye, &CRot.x);
    Center.x = shown->at[0] * 10.0;
    Center.y = shown->at[1] * 10.0;
    Center.z = shown->at[2] * 10.0;
    slotCarDerby_CameraPointNum = 0;
}

// Creates the balloons.
void slotCarDerby_BalloonCreate(void) {
    SlotCarBalloon *balloon;
    void *file;
    s32 anim;
    s32 group;
    s32 i;

    for (i = 0; i < BALLOON_NUM; i++) {
        slotCarDerby_Balloons[i].flags = 0;
    }
    file = DataRead(0x39001A);
    anim = SprAnimRead(file);
    DataClose(file);
    group = SprCreate(BALLOON_NUM, 0);
    balloon = slotCarDerby_Balloons;
    for (i = 0; i < BALLOON_NUM; i++, balloon++) {
        SprAnimSet(group, i, anim, 0);
        HuSprAnmModeSet(group, i, HUSPR_ANM_STOP);
        SprBankSet(group, i, i & 3);
        HuSprAlphaSet(group, i, 0xE8);
        SprAttrSet(group, i, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        balloon->flags = 0x8001;
        balloon->anim = anim;
        balloon->group = group;
        balloon->member = i;
    }
}

// Lets the balloons start at random places.
void slotCarDerby_BalloonStart(void) {
    SlotCarBalloon *balloon;
    s32 i;

    balloon = slotCarDerby_Balloons;
    for (i = 0; i < BALLOON_NUM; i++, balloon++) {
        if (balloon->flags != 0) {
            balloon->flags &= 1;
            balloon->pos.x = 160.0 - (f32)(RANDOM(256) - 128);
            balloon->pos.y = 200.0 - (f32)(RANDOM(64) - 32);
            balloon->velY = -(f32)(RANDOM(600) + 200) * 0.01;
            balloon->sway = (f32)RANDOM(300) * 0.01;
            balloon->scaleX = balloon->scaleY = balloon->scale = (f32)RANDOM(120) * 0.01 + 0.8;
            balloon->time = 0;
            balloon->angle = RANDOM(360);
            SprPosSet(balloon->group, balloon->member, balloon->pos.x, balloon->pos.y);
            SprScaleSet(balloon->group, balloon->member, balloon->scaleX, balloon->scaleY);
            SprAttrReset(balloon->group, balloon->member, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Moves the balloons.
void slotCarDerby_BalloonMain(void) {
    SlotCarBalloon *balloon;
    s32 i;

    balloon = slotCarDerby_Balloons;
    for (i = 0; i < BALLOON_NUM; i++, balloon++) {
        if (balloon->flags > 0) {
            balloon->pos.x += sindf(balloon->angle) * balloon->sway;
            balloon->pos.y += balloon->velY;
            balloon->scaleX = balloon->scaleY = balloon->scale;
            SprPosSet(balloon->group, balloon->member, balloon->pos.x, balloon->pos.y);
            SprScaleSet(balloon->group, balloon->member, balloon->scaleX, balloon->scaleY);
            balloon->angle = (balloon->angle + 2) % 360;
            if (balloon->pos.y < -100.0) {
                balloon->flags |= 0x8000;
                SprAttrSet(balloon->group, balloon->member, HUSPR_ATTR_DISPOFF);
            }
            balloon->time++;
        }
    }
}

// Creates the track.
void slotCarDerby_TrackModelInit(omObjData *obj) {
    s32 files[2][2] = { { 8, 9 }, { 10, 11 } };
    void *file;
    s16 anim;
    s16 group;

    obj->func_ptr = NULL;
    file = DataRead(0x390013);
    anim = SprAnimRead(file);
    DataClose(file);
    group = SprCreate(1, 0);
    SprAnimSet(group, 0, anim, 0);
    SprPosSet(group, 0, 160, 120);
    SprAttrSet(group, 0, HUSPR_ATTR_BACK);
    obj->model[0] = ModelRead(files[slotCarDerby_CourseNo][0] | 0x390000, 0x2B9);
    obj->model[1] = ModelRead(files[slotCarDerby_CourseNo][1] | 0x390000, 0x299);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
}

// Sets up a new race.
void slotCarDerby_RaceInit(void) {
    slotCarDerby_StageStateSet(DERBY_GAME_RESET);
    slotCarDerby_Game.state = DERBY_GAME_INTRO;
    slotCarDerby_Game.time = 0;
    slotCarDerby_Game.timeLeft = 3600;
    slotCarDerby_Game.lastPlace = 0;
    slotCarDerby_StageStateSet(DERBY_GAME_INTRO);
    slotCarDerby_TrackInit();
    slotCarDerby_CarClear();
    slotCarDerby_CameraInit();
    slotCarDerby_BalloonCreate();
    slotCarDerby_BalloonStart();
}

// Counts for each car how many cars are in front of it.
void slotCarDerby_PlaceUpdate(void) {
    SlotCar *car;
    SlotCar *other;
    s32 last;
    s32 i;
    s32 j;

    if ((slotCarDerby_Game.time & 0xF) == 0) {
        last = 0;
        car = slotCarDerby_Cars;
        for (i = 0; i < CAR_NUM; i++, car++) {
            car->place = 0;
            if ((car->flags & CAR_ACTIVE) && car->rank == 0) {
                other = slotCarDerby_Cars;
                for (j = 0; j < CAR_NUM; j++, other++) {
                    if ((other->flags & CAR_ACTIVE) && other->rank == 0 && car->dist < other->dist) {
                        car->place++;
                    }
                }
            }
            if (car->isHuman != 0 && car->place > last) {
                last = car->place;
            }
        }
        slotCarDerby_Game.lastPlace = last;
    }
}

// Runs the race; x, y and z are the position of the camera.
void slotCarDerby_RaceMain(s32 x, s32 y, s32 z) {
    s16 player[8];
    s16 carNo[8];
    Vec pos;
    s32 i;
    s32 j;
    SlotCar *car;
    s32 view;
    s16 carNum;
    s16 winner;
    s32 isOver;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    view = slotCarDerby_CourseNo * 3;
    switch (slotCarDerby_Game.state) {
        case DERBY_GAME_INTRO:
            if (slotCarDerby_Game.time == 1) {
                slotCarDerby_Game.viewTime = 0;
                slotCarDerby_ResultWait = 0;
                PlayMusic(61);
                MgHitEffInit();
                SetFadeInTypeAndTime(0, 16);
            }
            if (slotCarDerby_EngineSound < 0) {
                slotCarDerby_EngineSound = PlaySound(0x1BB);
                slotCarDerby_GoalTime = 0;
            }
            if (slotCarDerby_IntroRate > 0.0) {
                slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[view].pos, slotCarDerby_IntroViews[view].speed * slotCarDerby_IntroRate);
                slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[view + 1].pos, slotCarDerby_IntroViews[view + 1].speed * slotCarDerby_IntroRate);
            }
            pos.x = slotCarDerby_IntroViews[view + 2].pos[0];
            pos.y = slotCarDerby_IntroViews[view + 2].pos[1];
            pos.z = slotCarDerby_IntroViews[view + 2].pos[2];
            if (slotCarDerby_Game.time == 60) {
                slotCarDerby_IntroRate = 0.01f;
            } else if (slotCarDerby_Game.time > 80) {
                slotCarDerby_Game.state = DERBY_GAME_COUNTDOWN;
                slotCarDerby_Game.time = 0;
                slotCarDerby_Game.winner = -1;
                slotCarDerby_Game.countdown = 3;
                slotCarDerby_StageStateSet(1);
            }
            break;
        case DERBY_GAME_COUNTDOWN:
            slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[view].pos, slotCarDerby_IntroViews[view].speed * slotCarDerby_IntroRate);
            slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[view + 1].pos, slotCarDerby_IntroViews[view + 1].speed * slotCarDerby_IntroRate);
            pos.x = slotCarDerby_IntroViews[view + 2].pos[0];
            pos.y = slotCarDerby_IntroViews[view + 2].pos[1];
            pos.z = slotCarDerby_IntroViews[view + 2].pos[2];
            if (slotCarDerby_Game.time > 30) {
                slotCarDerby_Game.countdown--;
                slotCarDerby_Game.time = 0;
                if (slotCarDerby_Game.countdown == 0) {
                    slotCarDerby_Game.state = DERBY_GAME_RACE;
                    slotCarDerby_StageStateSet(slotCarDerby_Game.state);
                    slotCarDerby_Game.viewTime = 60;
                    slotCarDerby_Game.lastPlace = 0;
                    PlaySound(0x2D5);
                    PlayMusic(38);
                } else {
                    PlaySound(0x2D4);
                }
            }
            if (slotCarDerby_Game.countdown == 1 && slotCarDerby_Game.time == 0) {
                GMesCreate(13);
            }
            break;
        case DERBY_GAME_RACE:
            if (slotCarDerby_IsFadeOut != 0) {
                break;
            }
            slotCarDerby_Game.timeLeft--;
            if (slotCarDerby_Game.timeLeft <= 300) {
                if (slotCarDerby_Game.timeLeft == 300) {
                    GMesCreate(8, 300, 160, 32);
                }
                GMesTimerValueSet((slotCarDerby_Game.timeLeft + 29) / 30);
            }
            if (slotCarDerby_Game.viewTime != 0) {
                for (i = 0; i < 3; i++) {
                    slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[i + 6].pos, slotCarDerby_IntroViews[i + 6].speed);
                }
                if (slotCarDerby_GameMode == 0) {
                    slotCarDerby_Game.viewTime--;
                }
            }
            slotCarDerby_CarBump();
            slotCarDerby_PlaceUpdate();
            car = slotCarDerby_Cars;
            isOver = 0;
            carNum = 0;
            winner = -1;
            for (i = 0; i < 4; i++, car++) {
                if (car->flags & 1) {
                    if (car->rank != 0 || (car->flags & 0x40)) {
                        if (car->rank == 1) {
                            winner = i;
                        } else if (slotCarDerby_GameMode != 0) {
                            if (GwPlayer[car->obj->work[0]].group == 0) {
                                isOver = 1;
                            }
                        }
                    } else {
                        carNum++;
                    }
                }
            }
            if (isOver == 1) {
                carNum = 0;
            }
            if (winner >= 0) {
                slotCarDerby_Game.winner = winner;
                car = slotCarDerby_Cars;
                for (i = 0; i < 4; i++, car++) {
                    if ((car->flags & 1) && car->state == CAR_RACE) {
                        car->state = CAR_GOAL;
                        car->overSpeed = 0;
                        car->isStarted = 0;
                        car->time = 0;
                        if (car->rank == 1) {
                            GwPlayer[car->obj->work[0]].coins_mg += 10;
                        }
                    }
                }
                HuAudSeqFadeOut(90);
                if (slotCarDerby_GameMode == 0) {
                    PlaySound(0x1BD);
                    slotCarDerby_Game.state = DERBY_GAME_GOAL;
                } else {
                    slotCarDerby_Game.state = DERBY_GAME_NOBODY;
                    if (slotCarDerby_IsHumanWin == 0) {
                        GMesCreate(2);
                    }
                }
                slotCarDerby_Game.time = 0;
                slotCarDerby_StageStateSet(slotCarDerby_Game.state);
                if (slotCarDerby_Game.timeLeft <= 300) {
                    GMesTimerEnd();
                }
            } else if ((slotCarDerby_Game.timeLeft <= 0) | (carNum == 0)) {
                HuAudSeqFadeOut(90);
                slotCarDerby_Game.state = DERBY_GAME_NOBODY;
                slotCarDerby_Game.time = 0;
                GMesCreate(slotCarDerby_GameMode == 0 ? 17 : 2);
                for (j = 0; j < 4; j++) {
                    slotCarDerby_CarSoundPlay(&slotCarDerby_Cars[j], -1);
                    slotCarDerby_RecordStop(slotCarDerby_Cars[j].playerNo, 0);
                }
            }
            break;
        case DERBY_GAME_GOAL:
            if (slotCarDerby_IsFadeOut != 0) {
                break;
            }
            slotCarDerby_CarBump();
            if (slotCarDerby_ResultWait == 0) {
                if (GMesStatAllGet() == 2 || slotCarDerby_Game.time == 100) {
                    if (slotCarDerby_NewRecordNum != 0) {
                        slotCarDerby_ResultWait = 48;
                        PlayMusic(55);
                    } else {
                        slotCarDerby_ResultWait = 36;
                        PlayMusic(51);
                    }
                    for (j = 0; j < 4; j++) {
                        if (slotCarDerby_Cars[j].rank == 1) {
                            GMesCreate(4, GwPlayer[slotCarDerby_Cars[j].obj->work[0]].character);
                            break;
                        }
                    }
                    slotCarDerby_Game.time = 101;
                }
            } else {
                slotCarDerby_ResultWait--;
                if (slotCarDerby_ResultWait == 0) {
                    for (j = 0; j < 4; j++) {
                        if (slotCarDerby_Cars[j].rank == 1) {
                            break;
                        }
                    }
                    player[1] = slotCarDerby_Cars[j].obj->work[0];
                    carNo[1] = j;
                    CharFXPlay(0x451, GwPlayer[player[1]].character);
                    slotCarDerby_Game.state = DERBY_GAME_END;
                    slotCarDerby_Game.time = 233;
                }
            }
            if (slotCarDerby_Game.viewTime != 0) {
                for (i = 0; i < 3; i++) {
                    slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[i + 6].pos, slotCarDerby_IntroViews[i + 6].speed);
                }
                slotCarDerby_Game.viewTime--;
            }
            break;
        case DERBY_GAME_NOBODY:
            slotCarDerby_CarBump();
            for (i = 0; i < 3; i++) {
                slotCarDerby_CameraPointAdd(slotCarDerby_IntroViews[i + 6].pos, slotCarDerby_IntroViews[i + 6].speed);
            }
            if ((slotCarDerby_Game.time < 300 && GMesStatAllGet() == 2) || (slotCarDerby_GameMode != 0 && slotCarDerby_Game.time == 90)) {
                if (slotCarDerby_GameMode == 0) {
                    slotCarDerby_ResultWait = 90;
                    PlayMusic(52);
                    slotCarDerby_Game.time = 300;
                } else {
                    if (slotCarDerby_Game.time == 90) {
                        slotCarDerby_ResultWait = 10;
                    } else {
                        slotCarDerby_ResultWait = 60;
                    }
                    slotCarDerby_Game.time = 300;
                }
            }
            if (slotCarDerby_ResultWait != 0) {
                slotCarDerby_ResultWait--;
                if (slotCarDerby_ResultWait == 0) {
                    slotCarDerby_IsExitStart = 1;
                }
            }
            break;
        case DERBY_GAME_END:
            if (slotCarDerby_Game.time == 300) {
                slotCarDerby_IsExitStart = 1;
            }
            break;
    }
    slotCarDerby_Game.time++;
    if (slotCarDerby_IntroRate > 0.0 && slotCarDerby_IntroRate < 1.0) {
        slotCarDerby_IntroRate += 0.05;
    }
    if (slotCarDerby_EngineSound >= 0 && slotCarDerby_GoalTime > 0 && slotCarDerby_GoalTime < 16) {
        HuAudFXVolSet(slotCarDerby_EngineSound, slotCarDerby_GoalTime + 110);
        HuAudFXPitchSet(slotCarDerby_EngineSound, (s16)(slotCarDerby_GoalTime * 33));
        slotCarDerby_GoalTime++;
    }
    slotCarDerby_CameraMain(&pos);
    slotCarDerby_BalloonMain();
    if (omSysExitReq == 1) {
        slotCarDerby_IsExitStart = 1;
    }
}

// The end of the game.
void slotCarDerby_RaceEnd(void) {
    HuAudSeqStop();
    slotCarDerby_StageStateSet(DERBY_GAME_EXIT);
}

// Changes the state of the lights and the record; 6 frees the memory of the course.
void slotCarDerby_StageStateSet(s16 type) {
    slotCarDerby_StageState = type;
    if (type == 6) {
        slotCarDerby_FlatAnimClose();
        HuMemDirectFree(slotCarDerby_Signs);
        HuMemDirectFree(slotCarDerby_DigitSigns);
        HuMemDirectFree(slotCarDerby_Effects);
    }
}

// Stops the time; returns 1 for a new record.
s32 slotCarDerby_RecordStop(s32 playerNo, s16 isGoal) {
    if (isGoal != 0 && slotCarDerby_IsRecordStopped == 0) {
        slotCarDerby_IsRecordStopped = 1;
    }
    if (slotCarDerby_RaceTime < slotCarDerby_RecordTime && slotCarDerby_IsHumanWin != 0) {
        slotCarDerby_IsNewRecord = 1;
    }
    return slotCarDerby_IsNewRecord;
}
