// Staff scene: the take-off and the flight of the star, and the star with its trail that the other scenes use too.

#include "common.h"
#include "2A9CA0.h"
#include "2AD300.h"

s32 D_800FD930_StaffScene = 0;
s32 staffScene_TakeOffCamera[] = { 0, 0x43520000, 0xC4624000, 0xC0800000, 0, 0, 0x44C58000, 0x42340000 };
CameraData staffScene_FlyCamera = { { -580.0f, 680.0f, 1450.0f }, { -20.0f, 15.0f, 0.0f }, 200.0f, 45.0f };
FlyCameraGoal staffScene_FlyCameraGoal = { 5.0f, 980.0f, 2430.0f };
ScrollCommand staffScene_ScrollCmd = { 0, 0 };
FlyCommand staffScene_FlyCmd = { 0, 0 };
FallCommand staffScene_FallCmd = { 0, 0 };
s16 staffScene_GlitterCmd = 0;
s16 staffScene_GlitterState = 0;
s16 staffScene_SkyCmd = 0;
s16 staffScene_SkyState = 0;

SkySprPos staffScene_SkySprPosTbl[] = {
    { -80, 0 },
    { 80, 0 },
    { -80, 128 },
    { 80, 128 },
    { -80, 256 },
    { 80, 256 },
    { -80, 384 },
    { 80, 384 }
};

GlitterCenter staffScene_GlitterCenter = { 0.0f, 2000.0f, 0.0f };
FlyStartPos staffScene_FlyStartPos = { 0xC4910000, 0x43110000, 0x43898000 };
Vec3f staffScene_FlyFirstPos = { -940.0f, 145.0f, 580.0f };
Vec3f staffScene_FlyMiddlePos = { 0.0f, 620.0f, 0.0f };
Vec3f staffScene_FlyTopPos = { 0.0f, 2000.0f, 0.0f };
s32 D_800FD9F0_StaffScene[] = { 0, 0, 0, 0, 0, 0 };
f32 staffScene_CameraRise = 0.0f;
f32 staffScene_CameraTurnSpeed = 0.0f;

Vec3f staffScene_FlyPath[] = {
    { -940.00006f, 145.0f, 580.00006f },
    { -933.383f, 151.68309f, 594.67865f },
    { -926.10254f, 159.0376f, 610.83276f },
    { -918.1716f, 167.05272f, 628.43976f },
    { -909.60394f, 175.71754f, 647.47736f },
    { -900.4147f, 185.02122f, 667.924f },
    { -890.6204f, 194.95232f, 689.75757f },
    { -880.23895f, 205.49951f, 712.95667f },
    { -869.28894f, 216.65202f, 737.50214f },
    { -857.7896f, 228.39989f, 763.37695f },
    { -845.7653f, 240.72888f, 790.5557f },
    { -833.236f, 253.6306f, 819.0261f },
    { -820.2262f, 267.09296f, 848.7685f },
    { -806.76086f, 281.104f, 879.76373f },
    { -792.8655f, 295.652f, 911.99347f },
    { -778.5649f, 310.72556f, 945.44037f },
    { -763.884f, 326.3136f, 980.08734f },
    { -748.8469f, 342.40524f, 1015.9181f },
    { -733.4771f, 358.98972f, 1052.9156f },
    { -717.80225f, 376.05072f, 1091.0505f },
    { -701.8408f, 393.58072f, 1130.3125f },
    { -685.6124f, 411.56998f, 1170.685f },
    { -669.14215f, 430.00104f, 1212.1344f },
    { -652.445f, 448.86612f, 1254.6475f },
    { -635.5363f, 468.1561f, 1298.2075f },
    { -618.4356f, 487.85522f, 1342.7823f },
    { -601.15765f, 507.95184f, 1388.3477f },
    { -583.7127f, 528.4383f, 1434.8884f },
    { -566.08923f, 549.3024f, 1482.3732f },
    { -548.15125f, 570.5227f, 1530.722f },
    { -529.72345f, 592.0761f, 1579.8435f },
    { -510.62683f, 613.9396f, 1629.6466f },
    { -490.67093f, 636.0888f, 1680.036f },
    { -469.64978f, 658.493f, 1730.8986f },
    { -447.3315f, 681.11475f, 1782.1008f },
    { -423.44434f, 703.9115f, 1833.4899f },
    { -397.6774f, 726.8178f, 1884.8505f },
    { -369.64078f, 749.7612f, 1935.9375f },
    { -338.8789f, 772.62317f, 1986.3815f },
    { -304.8267f, 795.2418f, 2035.6879f },
    { -266.80643f, 817.37366f, 2083.1436f },
    { -224.01695f, 838.65875f, 2127.729f },
    { -175.66139f, 858.53485f, 2167.9304f },
    { -121.14273f, 876.20435f, 2201.692f },
    { -60.56759f, 890.6486f, 2226.5366f },
    { 4.79126f, 900.8865f, 2240.2786f },
    { 74.61189f, 906.494f, 2241.9292f },
    { 148.3109f, 907.226f, 2230.9832f },
    { 223.75671f, 903.3038f, 2208.3176f },
    { 299.97278f, 895.59937f, 2176.1309f },
    { 376.711f, 884.8455f, 2136.1624f },
    { 453.93555f, 871.561f, 2089.6055f },
    { 531.71136f, 856.1126f, 2037.2705f },
    { 610.08185f, 838.7783f, 1979.7538f },
    { 689.08386f, 819.77496f, 1917.4993f },
    { 768.7382f, 799.28f, 1850.851f },
    { 849.0504f, 777.44574f, 1780.0831f },
    { 930.00903f, 754.4087f, 1705.4207f },
    { 1011.58936f, 730.2966f, 1627.0514f },
    { 1093.7533f, 705.2337f, 1545.133f },
    { 1176.4491f, 679.34717f, 1459.8002f },
    { 1259.6173f, 652.7698f, 1371.158f },
    { 1343.1727f, 625.6528f, 1279.3003f },
    { 1427.0227f, 598.1685f, 1184.2817f },
    { 1511.0414f, 570.53345f, 1086.1324f },
    { 1595.0825f, 543.02765f, 984.8116f },
    { 1678.8809f, 516.0595f, 880.25366f },
    { 1761.9703f, 490.03702f, 772.20667f },
    { 1843.6615f, 465.36615f, 660.23206f },
    { 1922.9468f, 442.6008f, 543.8644f },
    { 1998.4977f, 422.45633f, 422.48352f },
    { 2068.5103f, 405.85706f, 295.43008f },
    { 2130.6638f, 393.91226f, 162.18185f },
    { 2182.3657f, 387.73492f, 22.664335f },
    { 2221.4988f, 388.0226f, -122.34207f },
    { 2247.5388f, 394.57272f, -271.32153f },
    { 2259.918f, 407.00256f, -422.73285f },
    { 2255.6917f, 425.72858f, -574.8623f },
    { 2231.635f, 451.14066f, -724.963f },
    { 2185.2354f, 483.24673f, -869.11066f },
    { 2115.7961f, 521.4069f, -1002.768f },
    { 2025.0885f, 564.3253f, -1122.0358f },
    { 1916.8208f, 610.4015f, -1224.8744f },
    { 1795.7374f, 657.8859f, -1312.0234f },
    { 1665.7639f, 705.288f, -1385.6526f },
    { 1529.3202f, 751.6347f, -1447.3322f },
    { 1387.977f, 796.2146f, -1498.07f },
    { 1242.8572f, 838.42645f, -1538.4462f },
    { 1094.8464f, 877.70233f, -1568.7196f },
    { 944.7139f, 913.464f, -1588.8958f },
    { 793.22314f, 945.0882f, -1598.7709f },
    { 641.1882f, 971.8919f, -1597.9741f },
    { 489.56143f, 993.1932f, -1586.0693f },
    { 339.45264f, 1009.04694f, -1563.2256f },
    { 191.9186f, 1019.9735f, -1529.9596f },
    { 47.938156f, 1026.476f, -1486.7003f },
    { -91.54808f, 1029.0269f, -1433.759f },
    { -225.54367f, 1028.069f, -1371.33f },
    { -352.9515f, 1024.0239f, -1299.482f },
    { -472.46887f, 1017.3053f, -1218.1783f },
    { -582.477f, 1008.3406f, -1127.3198f },
    { -680.9387f, 997.6008f, -1026.8171f },
    { -765.2754f, 985.6371f, -916.83685f },
    { -833.3058f, 972.8454f, -798.5782f },
    { -883.9584f, 959.3894f, -674.3521f },
    { -916.7706f, 945.43567f, -546.72034f },
    { -931.8184f, 931.1571f, -418.29095f },
    { -929.6457f, 916.7249f, -291.57645f },
    { -911.18134f, 902.3041f, -168.8993f },
    { -877.66974f, 888.0506f, -52.32994f },
    { -830.6267f, 874.1133f, 56.34018f },
    { -771.7945f, 860.62866f, 155.66895f },
    { -703.3255f, 847.69354f, 244.77061f },
    { -628.0448f, 835.27795f, 323.85733f },
    { -548.30347f, 823.30597f, 393.48984f },
    { -465.8444f, 811.6939f, 454.23267f },
    { -381.99075f, 800.35986f, 506.55093f },
    { -297.7304f, 789.21906f, 550.8025f },
    { -213.73738f, 778.1722f, 587.2323f },
    { -130.54016f, 767.1133f, 615.8762f },
    { -48.617096f, 755.9263f, 636.50916f },
    { 31.500395f, 744.48f, 648.5702f },
    { 109.03938f, 732.63f, 651.0506f },
    { 182.716f, 720.22974f, 642.3853f },
    { 250.38707f, 707.3288f, 621.384f },
    { 309.96143f, 694.3454f, 589.22577f },
    { 360.16083f, 681.7403f, 548.39886f },
    { 400.7695f, 669.85406f, 501.72983f },
    { 432.31216f, 658.88086f, 451.72415f },
    { 455.62125f, 648.90125f, 400.29785f },
    { 471.51535f, 639.9344f, 348.82126f },
    { 480.62805f, 631.9816f, 298.29117f },
    { 483.3342f, 625.05225f, 249.48604f },
    { 479.69186f, 619.1895f, 203.14288f },
    { 469.39194f, 614.5054f, 160.22133f },
    { 451.88608f, 611.20355f, 122.18942f },
    { 427.823f, 609.4175f, 90.66006f },
    { 399.39655f, 609.0034f, 66.19746f },
    { 369.03067f, 609.6203f, 48.0503f },
    { 338.45978f, 610.9141f, 34.851444f },
    { 308.67197f, 612.6134f, 25.29704f },
    { 280.16248f, 614.534f, 18.370886f },
    { 253.153f, 616.5561f, 13.335695f },
    { 227.7324f, 618.6014f, 9.66851f },
    { 203.91176f, 620.6193f, 6.995985f },
    { 181.66672f, 622.57666f, 5.050135f },
    { 160.94734f, 624.4527f, 3.63631f },
    { 141.69945f, 626.2339f, 2.612505f },
    { 123.85422f, 627.9132f, 1.87381f },
    { 107.34596f, 629.48694f, 1.342995f },
    { 92.10377f, 630.9546f, 0.96282f },
    { 78.055115f, 632.31775f, 0.69106f },
    { 65.1292f, 633.5793f, 0.496605f },
    { 53.253784f, 634.7435f, 0.356605f },
    { 42.3555f, 635.81537f, 0.25466f },
    { 32.365f, 636.8003f, 0.178745f },
    { 23.206175f, 637.7048f, 0.12046f },
    { 14.80736f, 638.5351f, 0.073825f },
    { 7.095335f, 639.298f, 0.03455f },
    { 0.0f, 640.0f, 0.0f }
};

Vec3f staffScene_CameraPerspective = { 45.0f, 80.0f, 8000.0f };
f32 staffScene_CameraAngleOld = 0.0f;
s32 staffScene_RandSeed = 0;

void Hu3DFogClear(void);

// The star rolls from side to side and takes off. The picture turns white.
void staffScene_TakeOffScene(void) {
    Vec3f move;
    Vec3f accel;
    s16 model[16];
    StarWork *player;
    SparkleKillWork *shadow;
    Vec3f *pos;
    f32 *tilt;
    f32 angle;
    f32 value;
    f32 scale;
    s16 id;
    s16 splashA;
    s16 splashB;
    s16 time;
    s32 i;

    for (i = 0; i < 16; i++) {
        model[i] = -1;
    }
    Hu3DBackClearSet(0);
    staffScene_CameraSet(staffScene_TakeOffCamera);
    Hu3DFogSet(0x36B, 0x3C0, 0, 0, 0x30);
    HuPrcVSleep();
    id = ModelRead(0x90035, 0x699);
    Hu3DMotionTimeSet(id, Hu3DModelMotionMaxTimeGet(id) - 1.0f);
    Hu3DMotionAttrChange(id, 1, 1);
    model[0] = id;
    id = LoadFormFile(0x210001, 0x689);
    Hu3DModelScaleSet(id, 2.3f, 0.7f, 2.3f);
    Hu3DModelPosSet(id, 0.0f, -100.0f, 0.0f);
    model[1] = id;
    splashA = id;
    id = Hu3DModelLink(id);
    Hu3DModelScaleSet(id, 2.0f, 0.7f, 2.0f);
    Hu3DModelPosSet(id, 0.0f, -100.0f, 0.0f);
    model[2] = id;
    splashB = id;
    player = staffScene_StarCreate();
    HuVecCopyXYZ(&player->pos, 0.0f, 320.0f, 0.0f);
    shadow = staffScene_SparkleCreate(player, 0);
    PlayMusic(4);
    SetFadeInTypeAndTime(0, 16);
    angle = 0.0f;
    tilt = &player->rot.z;
    time = 0x88;
    do {
        value = sindf(angle) * 30.0f;
        if (time != 0) {
            time--;
            angle += 6.0f;
        } else {
            angle += 4.0f;
            scale = value * *tilt;
            if (scale < 0.0f) {
                value = 0.0f;
            }
        }
        *tilt = value;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();
    } while (time != 0 || *tilt != 0.0f);
    shadow->command = 4;
    PlaySound(5);
    pos = &player->pos;
    HuVecCopyXYZ(&move, -10.0f, -14.0f, 15.0f);
    HuVecCopyXYZ(&accel, 0.7f, 1.0f, 0.0f);
    value = 2.3f;
    scale = 2.0f;
    time = 60;
    do {
        HuVecAdd(pos, pos, &move);
        HuVecAdd(&move, &move, &accel);
        if (move.x > 13.0f) {
            move.x = 13.0f;
        }
        value *= 0.94f;
        scale *= 0.94f;
        Hu3DModelScaleSet(splashA, value, 0.7f, value);
        Hu3DModelScaleSet(splashB, scale, 0.7f, scale);
        if (time == 20) {
            WipeColorSet(0xFF, 0xFF, 0xFF);
            InitFadeOut(0, 20);
        }
        HuPrcVSleep();
    } while (--time != 0);
    HuPrcSleep(20);
    Hu3DFogClear();
    staffScene_SparkleKill(shadow);
    staffScene_StarKill(player);
    for (i = 0; i < 16; i++) {
        if (model[i] > 0) {
            Hu3DModelKill(model[i]);
        }
    }
    HuPrcVSleep();
}

// Process: a model whose texture moves.
void staffScene_ScrollProc(void) {
    ScrollProcWork *work = HuPrcCurrentGet()->user_data;
    s16 modelId = LoadFormFile(0x9001A, 0x699);
    f32 x;
    f32 y;

    Hu3DModelVtxBufferCopy(modelId);
    Hu3DModelCameraSet(modelId, 1);
    x = y = 0.0f;
    work->state = 1;
    do {
        HuPrcVSleep();
        switch (work->command) {
            case 0:
                break;
            case 1:
                work->state = 0;
                break;
        }
        Hu3DModelTexScrollSet(modelId, x, y, 0x20, 0x20);
        y += 0.5f;
    } while (work->state != 0);
    Hu3DModelKill(modelId);
    work->state = -1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// The star flies through the sky.
void staffScene_FlyScene(void) {
    s16 unused[4]; // Never used. Only the size of the stack frame in the ROM asks for it.
    s16 models[16];
    s16 particles[8];
    Process *scrollProc;
    Process *flyProc;
    Process *fallProc;
    Process *glitterProc;
    Process *skyProc;
    f32 speedX;
    f32 speedY;
    f32 speedZ;
    s16 steps = 105;
    s16 delay;
    s32 i;

    speedX = (staffScene_FlyCameraGoal.x - staffScene_FlyCamera.center.x) / 105.0f;
    speedY = (staffScene_FlyCameraGoal.y - staffScene_FlyCamera.center.y) / 105.0f;
    speedZ = (staffScene_FlyCameraGoal.z - staffScene_FlyCamera.center.z) / 105.0f;
    Hu3DBackClearSet(1);
    for (i = 0; i < 16; i++) {
        models[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        particles[i] = -1;
    }
    delay = 18;
    staffScene_CameraSet(&staffScene_FlyCamera);
    scrollProc = omAddPrcObj(staffScene_ScrollProc, 0x3F00, 0x800, 0);
    scrollProc->user_data = &staffScene_ScrollCmd;
    flyProc = omAddPrcObj(staffScene_FlyProc, 0x3F00, 0x1000, 0);
    flyProc->user_data = &staffScene_FlyCmd;
    fallProc = omAddPrcObj(staffScene_FallProc, 0x3F00, 0x1000, 0);
    fallProc->user_data = &staffScene_FallCmd;
    glitterProc = omAddPrcObj(staffScene_GlitterProc, 0x3F00, 0x1000, 0);
    glitterProc->user_data = &staffScene_GlitterCmd;
    skyProc = omAddPrcObj(staffScene_SkyProc, 0x3F00, 0x800, 0);
    skyProc->user_data = &staffScene_SkyCmd;
    models[0] = ModelRead(0xF0000, 0x299);
    SetFadeInTypeAndTime(0, 8);
    PlaySound(0xB);
    HuPrcSleep(8);
    staffScene_FlyCmd.command = 3;
    HuPrcSleep(0);
    while (staffScene_FlyCmd.state != 4) {
        if (delay != 0) {
            delay--;
        } else if (steps != 0) {
            steps--;
            Center.x += speedX;
            Center.y += speedY;
            Center.z += speedZ;
        }
        HuPrcSleep(0);
    }
    staffScene_GlitterCmd = 2;
    while (staffScene_FlyCmd.state != 5) {
        HuPrcSleep(0);
    }
    do {
        HuPrcSleep(0);
        CRot.x += 3.0f;
    } while (CRot.x < 42.0f);
    CRot.x = 42.0f;
    PlaySound(8);
    staffScene_FallCmd.command = 4;
    HuPrcVSleep();
    while (staffScene_FallCmd.state == 4) {
        HuPrcVSleep();
    }
    HuPrcSleep(3);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 3);
    HuPrcSleep(3);
    PlaySound(0xE);
    PlaySound(0x11);
    staffScene_ScrollCmd.command = 1;
    staffScene_FlyCmd.command = -1;
    staffScene_FallCmd.command = 1;
    staffScene_GlitterCmd = 1;
    staffScene_SkyCmd = -1;
    while (staffScene_ScrollCmd.state != -1) {
        HuPrcSleep(0);
    }
    EndProcess(scrollProc);
    while (staffScene_FlyCmd.state != -1) {
        HuPrcSleep(0);
    }
    EndProcess(flyProc);
    while (staffScene_FallCmd.state != -1) {
        HuPrcSleep(0);
    }
    EndProcess(fallProc);
    while (staffScene_GlitterState >= 0) {
        HuPrcSleep(0);
    }
    EndProcess(glitterProc);
    while (staffScene_SkyState != -1) {
        HuPrcSleep(0);
    }
    EndProcess(skyProc);
    for (i = 0; i < 16; i++) {
        if (models[i] >= 0) {
            Hu3DModelKill(models[i]);
        }
    }
    for (i = 0; i < 8; i++) {
        if (particles[i] >= 0) {
            HmfSprKill(particles[i]);
        }
    }
    HuPrcVSleep();
}

// Keeps the background sprites at a fixed place of the 3D scene.
void staffScene_SkyProc(void) {
    s16 pos[2];
    s32 i = 0;
    SkyProcWork *work = HuPrcCurrentGet()->user_data;
    void *data;
    s16 group;
    s16 sprite;
    f32 x;
    f32 y;

    staffScene_ScreenPosGet(pos, 0, 0.0f, 2200.0f, 0.0f);
    data = DataReadTemp(0xF0006);
    sprite = SprAnimRead(data);
    FreeTemp(data);
    group = SprCreate(6, 0);
    for (; i < 6; i++) {
        SprAnimSet(group, i, sprite, 0);
        HuSprAnmModeSet(group, i, 0);
        SprAttrSet(group, i, 0x5000);
        SprPrioSet(group, i, 0xFFFF);
        SprPosSet(group, i, pos[0] + staffScene_SkySprPosTbl[i].x, pos[1] + staffScene_SkySprPosTbl[i].y);
    }
    work->state = 1;
    do {
        HuPrcVSleep();
        if (work->command != 0) {
            if (work->command == -1) {
                work->state = 0;
            }
            work->command = 0;
        }
        if (work->state == 0) {
            break;
        }
        if (work->state == 1) {
            staffScene_ScreenPosGet(pos, 0, 0.0f, 2300.0f, 0.0f);
            for (i = 0; i < 6; i++) {
                x = pos[0] + staffScene_SkySprPosTbl[i].x;
                y = pos[1] + staffScene_SkySprPosTbl[i].y;
                if (y > 320.0f) {
                    y -= 384.0f;
                } else if (y <= -192.0f) {
                    y += 384.0f;
                }
                SprPosSet(group, i, x, y);
            }
        }
    } while (work->state != 0);
    SprKill(group);
    SprAnimKill(sprite);
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// Process: 52 pieces of glitter around GlitterCenter.
void staffScene_GlitterProc(void) {
    GlitterData work[52];
    GlitterData *star;
    s16 *state;
    s16 model;
    s16 id;
    s16 count;
    s16 timer;
    f32 time;
    f32 scale;
    f32 x;
    f32 z;
    s32 i;

    id = -1;
    state = HuPrcCurrentGet()->user_data;
    time = 0.0f;
    for (star = work, i = 52; i != 0; i--, star++) {
        star->time = time;
        star->scale = 0.0f;
        star->pos.x = 0.0f;
        star->pos.y = 0.0f;
        star->pos.z = 0.0f;
        time += 2.4615386f;
        if (id < 0) {
            id = model = LoadFormFile(0xA0138, 0x699);
        } else {
            model = Hu3DModelLink(id);
        }
        star->model = model;
        Hu3DModelAttrChange(model, 4, 4);
        Hu3DMotionAttrChange(model, 2, 2);
        Hu3DModelCameraSet(model, 1);
    }
    id = 1;
    state[1] = id;
    do {
        switch (state[0]) {
            case 1:
                id = 0;
                break;
            case 2:
                timer = 64;
                state[1] = 2;
                break;
        }
        state[0] = 0;
        count = 0;
        if (state[1] == 2) {
            staffScene_GlitterCenter.y += 5.0f;
            if (--timer == 0) {
                id = 0;
            }
        }
        for (star = work, i = 0; i < 52; i++, star++) {
            model = star->model;
            if (star->time != 0) {
                star->time--;
                count++;
                scale = star->scale - 0.00546875f;
                star->scale = scale;
                time = 1.25f - rand8() / 510.0f;
                time *= scale;
                Hu3DModelScaleSet(model, time, time, time);
                star->pos.y -= 10.0f;
                Hu3DModelPosSet(model, star->pos.x, star->pos.y, star->pos.z);
            } else if (id != 0) {
                x = 2700.0f - staffScene_Rand() % 5400;
                z = 2700.0f - staffScene_Rand() % 5400;
                star->pos.x = x + staffScene_GlitterCenter.x;
                star->pos.z = z + staffScene_GlitterCenter.z;
                star->pos.y = (rand8() & 0x7F) - 64 + staffScene_GlitterCenter.y;
                Hu3DModelPosSet(model, star->pos.x, star->pos.y, star->pos.z);
                star->scale = scale = 1.0f;
                Hu3DModelScaleSet(model, scale, scale, scale);
                Hu3DModelAttrChange(model, 4, 0);
                star->time = 128;
            } else {
                Hu3DModelAttrChange(model, 4, 4);
            }
        }
        if (count == 0) {
            break;
        }
        HuPrcVSleep();
    } while (state[1] != 0);
    for (star = work, i = 52; i != 0; i--, star++) {
        if (star->model >= 0) {
            Hu3DModelKill(star->model);
        }
    }
    state[1] = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// Five stars fly to the middle again and again, ten times each.
void staffScene_FallProc(void) {
    StarWork *model[5];
    SparkleKillWork *effect[5];
    s16 count[5];
    s16 time[5];
    Vec2f speed[5];
    s16 *state;
    f32 delay;
    f32 step;
    f32 angle;
    s32 remaining;
    s32 i;
    s16 frames;

    state = HuPrcCurrentGet()->user_data;
    delay = 0.0f;
    step = 6.0f;
    for (i = 0; i < 5; i++) {
        count[i] = 0;
        time[i] = delay;
        delay += step;
        model[i] = staffScene_StarCreate();
        model[i]->command = 3;
        HmfModelObjAttrSet(model[i]->model, 0x20000000, 0x20000000);
        effect[i] = staffScene_SparkleCreate(model[i], 2);
    }
    state[1] = 3;
    do {
        HuPrcVSleep();
        if (state[0] != 0) {
            switch (state[0]) {
                case 1:
                    state[1] = 0;
                    state[0] = 0;
                    break;
                case 4:
                    state[1] = 4;
                    state[0] = 0;
                    break;
                default:
                    state[0] = 0;
                    break;
            }
        }
        if (state[1] == 1) {
            break;
        }
        switch (state[1]) {
            case 0:
                break;
            case 3:
                break;
            case 4:
                remaining = 5;
                for (i = 0; i < 5; i++) {
                    if (time[i] != 0) {
                        time[i]--;
                        if (count[i] != 0) {
                            if (fabs(model[i]->pos.x) < fabs(speed[i].x) || fabs(model[i]->pos.z) < fabs(speed[i].y)) {
                                time[i] = 0;
                                model[i]->pos.x = 0.0f;
                                model[i]->pos.z = 0.0f;
                            } else {
                                model[i]->pos.x -= speed[i].x;
                                model[i]->pos.z -= speed[i].y;
                                speed[i].x *= 1.1f;
                                speed[i].y *= 1.1f;
                            }
                        }
                    } else {
                        if (count[i] == 0) {
                            effect[i]->command = 4;
                            model[i]->command = 4;
                        } else if (count[i] == 10) {
                            effect[i]->command = 1;
                            model[i]->command = 1;
                            remaining--;
                            continue;
                        }
                        angle = staffScene_Rand() % 360;
                        model[i]->pos.x = sindf(angle) * 1500.0f;
                        model[i]->pos.z = cosdf(angle) * 1500.0f;
                        model[i]->pos.y = 2000.0f;
                        frames = 21;
                        count[i]++;
                        time[i] = frames;
                        speed[i].x = model[i]->pos.x / frames;
                        speed[i].y = model[i]->pos.z / time[i];
                    }
                }
                if (remaining == 0) {
                    state[1] = 0;
                }
                break;
        }
    } while (state[1] != 0);
    for (i = 0; i < 5; i++) {
        staffScene_SparkleKill(effect[i]);
        staffScene_StarKill(model[i]);
    }
    state[1] = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// Moves the star to a goal and waits until it is there.
void staffScene_StarMove(StarMoveWork *star, Vec3f *goal, s32 frames) {
    Vec3f *pos = &star->pos;
    f32 x = goal->x - star->pos.x;
    f32 y = goal->y - star->pos.y;
    f32 z = goal->z - star->pos.z;

    x /= frames;
    y /= frames;
    z /= frames;
    while (frames != 0) {
        pos->x += x;
        pos->y += y;
        pos->z += z;
        HuPrcVSleep();
        frames--;
    }
}

// Turns the camera to the star and keeps it within the radius.
void staffScene_CameraFollow(CameraFollowWork *star, f32 radius, s32 mode, f32 height, f32 speed) {
    f32 minSpeed;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 radius2;
    f32 dist3;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 diff;

    if (mode != 0) {
        minSpeed = 0.0f - speed;
        radius2 = radius * radius;
        dx = star->pos.x - Center.x;
        dy = star->pos.y - Center.y;
        dz = star->pos.z - Center.z;
        dist = dx * dx + dz * dz;
        if (mode >= 3) {
            dist3 = dist + dy * dy;
            if (dist3 > radius2) {
                scale = radius / kmc_sqrtf(dist3);
                Center.x = star->pos.x - dx * scale;
                Center.y = star->pos.y - dy * scale;
                Center.z = star->pos.z - dz * scale;
            }
            Center.y += height;
        }
        yaw = atan2df(dx, dz) - 180.0f;
        if (yaw > 360.0f) {
            yaw -= 360.0f;
        } else if (yaw < 0.0f) {
            yaw += 360.0f;
        }
        pitch = atan2df(dy, kmc_sqrtf(dist));
        diff = atan2df(0.0f - Center.x, 0.0f - Center.z) - 180.0f;
        if (diff > 360.0f) {
            diff -= 360.0f;
        } else if (diff < 0.0f) {
            diff += 360.0f;
        }
        diff -= yaw;
        if (diff > 180.0f) {
            diff -= 360.0f;
        } else if (diff < -180.0f) {
            diff += 360.0f;
        }
        if (diff > 30.0f) {
            diff = 30.0f;
        } else if (diff < -30.0f) {
            diff = -30.0f;
        }
        yaw += diff;
        if (yaw > 360.0f) {
            yaw -= 360.0f;
        } else if (yaw < 0.0f) {
            yaw += 360.0f;
        }
        diff = yaw - CRot.y;
        if (diff > 180.0f) {
            diff -= 360.0f;
        } else if (diff < -180.0f) {
            diff += 360.0f;
        }
        if (diff > speed) {
            diff = speed;
        } else if (diff < minSpeed) {
            diff = minSpeed;
        }
        diff += CRot.y;
        if (diff > 360.0f) {
            diff -= 360.0f;
        } else if (diff < 0.0f) {
            diff += 360.0f;
        }
        CRot.y = diff;
        diff = pitch - CRot.x;
        if (diff > 180.0f) {
            diff -= 360.0f;
        } else if (diff < -180.0f) {
            diff += 360.0f;
        }
        if (diff > 1.0f) {
            diff = 1.0f;
        } else if (diff < -1.0f) {
            diff = -1.0f;
        }
        CRot.x += diff;
    }
}

// Moves the camera with the star.
void staffScene_CameraFlyMain(Vec3f *star, s32 *mode, s32 step) {
    switch (*mode) {
        case 0:
            if (step == 0) {
                staffScene_CameraRise = 0.0f;
            }
            if (star->y > 86.0f || step == 56) {
                staffScene_CameraTurnSpeed = 2.0f;
                *mode = 3;
            }
            break;

        case 2:
        case 3:
            if (step < 75) {
                break;
            }
            if (step < 100) {
                if (staffScene_CameraRise < 60.0f) {
                    staffScene_CameraRise += 2.5f;
                }
                break;
            }
            if (step == 100) {
                *mode = 2;
            }
            if (Center.y > 640.0f) {
                Center.y -= 10.0f;
            }
            break;
    }
    if (*mode != 0) {
        staffScene_CameraFollow((CameraFollowWork *) star, 450.0f, *mode, staffScene_CameraRise, staffScene_CameraTurnSpeed);
    }
}

// Moves the star along a path, and the camera with it.
void staffScene_StarPathMove(StarWork *star, Vec3f *path, s32 count, s32 frames) {
    s32 state = 0;
    Vec3f *pos = &star->pos;
    Vec3f *rot = &star->rot;
    s32 no = 0;
    s32 i;
    f32 x;
    f32 y;
    f32 z;

    while (count != 0) {
        i = frames;
        x = path->x - pos->x;
        y = path->y - pos->y;
        z = path->z - pos->z;
        x /= i;
        y /= i;
        z /= i;
        while (i != 0) {
            pos->x += x;
            pos->y += y;
            pos->z += z;
            staffScene_CameraFlyMain(star, &state, no);
            if (no > 0x2A) {
                rot->y += 24.0f;
                if (rot->y > 360.0f) {
                    rot->y -= 360.0f;
                }
            } else {
                rot->y = CRot.y;
            }
            i--;
            HuPrcVSleep();
        }
        count--;
        path++;
        no++;
    }
}

// Process: the star of the flight.
void staffScene_FlyProc(void) {
    StaffCommand *work;
    StaffModel *model;
    StaffEffect *effect;
    void *data;
    f32 size;
    f32 temp;
    s16 smoke;
    s16 cloud = -1;
    s16 motion;

    work = HuPrcCurrentGet()->user_data;
    model = staffScene_StarCreate();
    model->pos = *(Vec3f *) &staffScene_FlyStartPos;
    effect = staffScene_SparkleCreate((s32) model, 3);
    effect->command = 4;
    work->state = 2;
    do {
        HuPrcVSleep();
        if (work->command != 0) {
            switch (work->command) {
                default:
                    work->command = 0;
                    break;
                case -1:
                    work->state = 0;
                    work->command = 0;
                    break;
                case 3:
                    work->state = 3;
                    work->command = 0;
                    break;
            }
        }
        switch (work->state) {
            case 0:
            case 1:
            case 2:
                break;
            case 3:
                model->rot.y = CRot.y;
                PlaySound(0x1D);
                staffScene_StarMove((void *) model, &staffScene_FlyFirstPos, 12);
                staffScene_StarPathMove((void *) model, staffScene_FlyPath, 160, 3);
                while (fabs(temp = model->rot.y - CRot.y) > 8.0) {
                    HuPrcVSleep();
                    model->rot.y += 8.0f;
                    if (model->rot.y > 360.0f) {
                        model->rot.y -= 360.0f;
                    }
                }
                model->rot.y = CRot.y;
                work->state = 4;
                break;
            case 4:
                HuPrcSleep(15);
                PlaySound(0x1A);
                staffScene_StarMove((void *) model, &staffScene_FlyMiddlePos, 30);
                HmfModelObjAttrSet(model->model, 0x70000000, 0x70000000);
                work->state = 5;
            case 5:
                staffScene_StarMove((void *) model, &staffScene_FlyTopPos, 24);
                effect->command = 6;
                smoke = LoadFormFile(0xA0136, 0x6B9);
                Hu3DModelPosSet(smoke, model->pos.x, model->pos.y - 20.0f, model->pos.z);
                Hu3DModelRotSet(smoke, CRot.x + 90.0f, model->rot.y, model->rot.z);
                PlaySound(0x18);
                for (size = 3.0f; size < 5.0f; size += 0.4f) {
                    Hu3DModelScaleSet(smoke, size, size, size);
                    HuPrcVSleep();
                }
                Hu3DModelKill(smoke);
                cloud = LoadFormFile(0xA0139, 0x6A9);
                data = DataReadTemp(0xA013A);
                motion = HmfAnimCreate(HmfModelData[cloud].hmf, data, 0, "m1e_020_IA44");
                FreeTemp(data);
                Hu3DModelRemakeStatic(cloud);
                Hu3DModelPosSet(cloud, model->pos.x, model->pos.y, model->pos.z);
                for (size = 0.0f; size < 3.0f; size += 0.5f) {
                    Hu3DModelScaleSet(cloud, size, size, size);
                    Hu3DModelPosSet(cloud, model->pos.x, model->pos.y - size * 96.0f, model->pos.z);
                    HuPrcVSleep();
                }
                for (temp = 1.0f; size >= 2.0f; size -= 0.5f, temp -= 0.5f) {
                    Hu3DModelScaleSet(cloud, size, size, size);
                    Hu3DModelPosSet(cloud, model->pos.x, model->pos.y - size * 96.0f, model->pos.z);
                    model->scale.x = temp;
                    model->scale.y = temp;
                    model->scale.z = temp;
                    HuPrcVSleep();
                }
                work->state = 6;
            case 6:
                if (size < 6.0f) {
                    size += 0.04f;
                }
                temp = (1.125f - rand8() / 1024.0f) * size;
                Hu3DModelScaleSet(cloud, temp, temp, temp);
                Hu3DModelPosSet(cloud, model->pos.x, model->pos.y - temp * 96.0f, model->pos.z);
                break;
        }
    } while (work->state != 0);
    if (cloud >= 0) {
        HmfAnimKill2(motion);
        Hu3DModelKill(cloud);
    }
    staffScene_SparkleKill((void *) effect);
    staffScene_StarKill((void *) model);
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}

void staffScene_CameraInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, staffScene_CameraPerspective.x, staffScene_CameraPerspective.y, staffScene_CameraPerspective.z);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, staffScene_CameraMain), 0xA0);
}

void staffScene_CameraSet(void *camera) {
    CameraData *p = camera;

    Center = p->center;
    CRot = p->rot;
    CZoom = p->zoom;
    staffScene_CameraPerspective.x = p->angle;
}

void staffScene_CameraMain(omObjData *obj) {
    if (staffScene_CameraAngleOld != staffScene_CameraPerspective.x) {
        Hu3DCamSetPerspective(0, staffScene_CameraPerspective.x, staffScene_CameraPerspective.y, staffScene_CameraPerspective.z);
        staffScene_CameraAngleOld = staffScene_CameraPerspective.x;
    }
    omOutView(obj);
}

// Screen position of a point in the 3D scene.
void staffScene_ScreenPosGet(s16 *out, s16 cameraNo, f32 posX, f32 posY, f32 posZ) {
    u16 work[2][4][4];
    HuCamera *camera = &gCameraList[cameraNo];
    Mtx *view = &camera->mtxs[Hu3DCamBufNo].lookAtMtx;
    Vp *viewport;
    Mtx *mtx = (Mtx *) work;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f64 dist;

    guTranslate(mtx, posX, posY, posZ);
    guMtxCatL(mtx, view, mtx);
    x = ((work[0][3][0] << 16) | work[1][3][0]) >> 16;
    y = ((work[0][3][1] << 16) | work[1][3][1]) >> 16;
    z = ((work[0][3][2] << 16) | work[1][3][2]) >> 16;
    angle = gCameraList[cameraNo].fov * 0.008726646259971648;
    dist = fabsf(z * sinf(angle) / cosf(angle));
    if (dist != 0.0) {
        viewport = &camera->viewports[Hu3DCamBufNo];
        out[0] = viewport->vp.vscale[0] / 4.0 * x / dist / 1.3333334f + viewport->vp.vtrans[0] / 4.0;
        out[1] = viewport->vp.vscale[1] / 4.0 * -y / dist + viewport->vp.vtrans[1] / 4.0;
    }
}

// Process: draws the star at the position of its work.
void staffScene_StarMain(void) {
    StarWork *work = HuPrcCurrentGet()->user_data;
    s16 modelId = work->model;

    work->state = 2;
    do {
        switch (work->command) {
            case 1:
                work->state = 0;
                break;
            case 2:
                work->state = 2;
                break;
            case 3:
                Hu3DModelAttrChange(modelId, 4, 4);
                work->state = 2;
                break;
            case 4:
                Hu3DModelAttrChange(modelId, 4, 0);
                work->state = 2;
                break;
        }
        work->command = 0;
        Hu3DModelPosSet(modelId, work->pos.x, work->pos.y, work->pos.z);
        Hu3DModelScaleSet(modelId, work->scale.x, work->scale.y, work->scale.z);
        Hu3DModelRotSet(modelId, work->rot.x, work->rot.y, work->rot.z);
        HuPrcVSleep();
    } while (work->state != 0);
    Hu3DModelKill(modelId);
    work->state = -1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Loads the star and starts its process.
void *staffScene_StarCreate(void) {
    Process *process;
    s16 model;
    StarCreateWork *star;

    star = HuMemAllocTag(0x30, 0x7918);
    memset(star, 0, 0x30);
    model = LoadFormFile(0xA008A, 0x6A9);
    Hu3DModelAttrChange(model, 4, 4);
    Hu3DMotionAttrChange(model, 2, 2);
    Hu3DModelCameraSet(model, 1);
    star->model = model;
    star->posX = 0;
    star->posY = 0;
    star->posZ = 0;
    star->rotX = 0;
    star->rotY = 0;
    star->rotZ = 0;
    star->scaleX = 1.0f;
    star->scaleY = 1.0f;
    star->scaleZ = 1.0f;
    process = omAddPrcObj(staffScene_StarMain, 0x3F00, 0x400, 0);
    star->process = process;
    process->user_data = star;
    star->command = 4;
    return star;
}

void staffScene_StarKill(StarKillWork *star) {
    star->command = 1;
    if (star->state != -1) {
        do {
            HuPrcVSleep();
        } while (star->state != -1);
    }
    EndProcess(star->process);
    HuMemFree(star);
}

// Process: sparks that fly off the star.
void staffScene_SparkleMain(void) {
    StaffEffect *work = HuPrcCurrentGet()->user_data;
    StaffParticle *particles;
    StaffParticle *particle;
    Vec3f *pos;
    Vec3f *scale;
    s32 count;
    s32 life;
    f32 speed;
    f32 time;
    f32 size;
    f32 stepY;
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    s16 model;
    s16 id;
    s16 active;
    s16 state;
    s16 alive;

    switch (work->type) {
        case 1:
        case 2:
            count = 8;
            speed = -8.0f;
            life = 8;
            break;
        case 0:
            count = 16;
            speed = -5.0f;
            life = 16;
            break;
        case 3:
            count = 16;
            speed = -4.0f;
            life = 48;
            break;
    }
    particles = HuMemAllocTag(count * sizeof(StaffParticle), 0x7918);
    pos = &work->model->pos;
    scale = &work->model->scale;
    for (particle = particles, time = 0.0f, i = 0; i < count; i++, particle++) {
        particle->time = time;
        time += (f32) life / count;
        particle->angle = 0.0f;
        particle->pos.x = 0.0f;
        particle->pos.y = 0.0f;
        particle->pos.z = 0.0f;
        if (i != 0) {
            id = Hu3DModelLink(model);
        } else {
            id = LoadFormFile(0xA0138, 0x699);
            model = id;
        }
        particle->model = id;
        Hu3DModelAttrChange(id, 4, 4);
        Hu3DMotionAttrChange(id, 2, 2);
        Hu3DModelCameraSet(id, 1);
    }
    state = 0;
    active = 1;
    work->state = 1;
    do {
        switch (work->command) {
            case 1:
                work->state = 0;
            case 2:
                active = 0;
                state = 0;
                break;
            case 3:
                work->state = 1;
                break;
            case 5:
                for (particle = particles, i = 0; i < count; i++, particle++) {
                    if (particle->model >= 0) {
                        Hu3DModelAttrChange(particle->model, 4, 4);
                    }
                }
                work->state = 1;
                break;
            case 6:
                active = 0;
                state = 1;
                break;
            case 7:
                for (particle = particles, time = 0.0f, i = 0; i < count; i++, particle++) {
                    particle->time = time;
                    time += (f32) life / count;
                }
                active = 1;
                work->state = 2;
                break;
            case 4:
                work->state = 2;
                break;
        }
        work->command = 0;
        if (work->state >= 2) {
            stepY = speed * scale->x;
            alive = 0;
            for (particle = particles, i = 0; i < count; i++, particle++) {
                model = particle->model;
                if (particle->time != 0) {
                    size = cosdf(particle->angle) * scale->x;
                    particle->angle += 90.0f / life;
                    Hu3DModelScaleSet(model, size, size, size);
                    particle->pos.y += stepY;
                    Hu3DModelPosSet(model, particle->pos.x, particle->pos.y, particle->pos.z);
                    particle->time--;
                    alive++;
                } else if (active != 0) {
                    time = (s32) (staffScene_Rand() % 200 - 100) * 0.5f;
                    x = time * scale->x;
                    time = (s32) (staffScene_Rand() % 200 - 100) * 0.5f;
                    z = time * scale->z;
                    time = (s32) (staffScene_Rand() % 200 - 100) * 0.5f;
                    time -= 30.0f;
                    y = time * scale->y;
                    particle->pos.x = x + pos->x;
                    particle->pos.y = y + pos->y;
                    particle->pos.z = z + pos->z;
                    Hu3DModelPosSet(model, particle->pos.x, particle->pos.y, particle->pos.z);
                    size = scale->x;
                    Hu3DModelScaleSet(model, size, size, size);
                    particle->time = life - 1;
                    particle->angle = 0.0f;
                    Hu3DModelAttrChange(model, 4, 0);
                } else {
                    Hu3DModelAttrChange(model, 4, 4);
                }
            }
            if (alive == 0 && !active) {
                work->state = state;
                if (state != 0) {
                    active = 1;
                }
            }
        } else if (active == 0) {
            work->state = 0;
        }
        HuPrcVSleep();
    } while (work->state != 0);
    for (particle = particles, i = 0; i < count; i++, particle++) {
        if (particle->model >= 0) {
            Hu3DModelKill(particle->model);
        }
    }
    HuMemFree(particles);
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// The trail of small lights that a star leaves.
void *staffScene_SparkleCreate(s32 star, s16 type) {
    Process *process;
    SparkleCreateWork *sparkle;

    sparkle = HuMemAllocTag(0x1C, 0x7918);
    memset(sparkle, 0, 0x1C);
    sparkle->type = type;
    sparkle->star = star;
    process = omAddPrcObj(staffScene_SparkleMain, 0x3F00, 0x800, 0);
    sparkle->process = process;
    process->user_data = sparkle;
    return sparkle;
}

void staffScene_SparkleKill(SparkleKillWork *sparkle) {
    sparkle->command = 1;
    if (sparkle->state != -1) {
        do {
            HuPrcVSleep();
        } while (sparkle->state != -1);
    }
    EndProcess(sparkle->process);
    HuMemFree(sparkle);
}

// Next random number. A seed of 0 gives a new start value.
u32 staffScene_RandNext(u32 param) {
    s32 rand2, rand3;

    if (param == 0) {
        param = rand8();
        param = param ^ osGetCount();
        param ^= 0xD826BC89;
    }

    rand2 = param / 0x1F31D;
    rand3 = param - (rand2 * 0x1F31D);
    param = rand2 * 0xB14;
    param =  param - rand3 * 0x41A7;
    return param;
}

u32 staffScene_Rand(void) {
    return staffScene_RandSeed = staffScene_RandNext(staffScene_RandSeed);
}
