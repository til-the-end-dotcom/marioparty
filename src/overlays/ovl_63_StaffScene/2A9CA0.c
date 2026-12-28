// Staff scene: the staff list and the end picture.

#include "common.h"

u32 strlen(const char *);
#include "2A9CA0.h"

char *staffScene_StaffTitle = "MARIOPARTY STAFF";
CameraData staffScene_StaffCamera = { { 0.0f, 300.0f, -500.0f }, { 0.0f, 0.0f, 0.0f }, 1580.0f, 45.0f };
StarCommand staffScene_StarCmd = { 0, 0 };
s16 staffScene_BackCmd = 0;
s16 staffScene_BackState = 0;

char *staffScene_FinalMes = "WE ARE THE SUPER STAR\xC4";
CameraData staffScene_EndCamera = { { 0.0f, 340.0f, -450.0f }, { 0.0f, 0.0f, 0.0f }, 1580.0f, 45.0f };
EndStarCommand staffScene_EndStarCmd = { 0, 0 };
s16 staffScene_CastCmd = 0;
s16 staffScene_CastState = 0;

void staffScene_TakeOffScene(void);
void staffScene_FlyScene(void);
void staffScene_StaffScene(void);
void staffScene_EndScene(void);

char *staffScene_TheEndMes = "THE END";
Vec3f staffScene_StarStartPos = { 0.0f, 340.0f, 800.0f };
Vec3f staffScene_StarBackPos = { 0.0f, 380.0f, -200.0f };
Vec3f staffScene_StarFrontPos = { 0.0f, 300.0f, 1000.0f };
Vec3f staffScene_EndStarBackPos = { 0.0f, 500.0f, 0.0f };
Vec3f staffScene_EndStarStartPos = { 0.0f, 340.0f, 1000.0f };
Vec3f staffScene_StarLeavePos = { -1700.0f, 2100.0f, -8200.0f };
s32 D_800FD384_StaffScene[] = { 0, 0, 0 };
f32 staffScene_StarSwingAngle = 0.0f;

StarScaleKey staffScene_StarScaleKeyTbl[] = {
    { 1.1f, 2 },
    { 0.9f, 3 },
    { 1.05f, 4 },
    { 0.98f, 4 },
    { 1.0f, 2 },
    { 0.0f, 0 }
};

s16 staffScene_StaffNames1[] = { 989, 0 };
s16 staffScene_StaffNames2[] = { 993, 0 };
s16 staffScene_StaffNames3[] = { 994, 990, 991, 0 };
s16 staffScene_StaffNames4[] = { 992, 0 };
s16 staffScene_StaffNames5[] = { 995, 996, 997, 0 };
s16 staffScene_StaffNames6[] = { 998, 999, 1000, 1001, 1002, 1003, 1004, 1005, 1006, 0 };
s16 staffScene_StaffNames7[] = { 1007, 0 };
s16 staffScene_StaffNames8[] = { 1008, 1009, 1010, 0 };
s16 staffScene_StaffNames9[] = { 1011, 1012, 1013, 1014, 1015, 1016, 1017, 1018, 1019, 1020, 1021, 1022, 1023, 1024, 1025, 1026 };
s16 staffScene_StaffNames10[] = { 1027, 1028 };
s16 staffScene_StaffNames11[] = { 1029, 0 };
s16 staffScene_StaffNames12[] = { 1030, 0 };
s16 staffScene_StaffNames13[] = { 1031, 0 };
s16 staffScene_StaffNames14[] = { 1032, 0 };
s16 staffScene_StaffNames15[] = { 1033, 1034 };
s16 staffScene_StaffNames16[] = { 1035, 1036 };
s16 staffScene_StaffNames17[] = { 1037, 1038, 1039, 1040 };
s16 staffScene_StaffNames18[] = { 1041, 1042 };
s16 staffScene_StaffNames19[] = { 1043, 1044, 1045, 0 };
s16 staffScene_StaffNames20[] = { 1046, 0 };
s16 staffScene_StaffNames21[] = { 1047, 0 };
s16 staffScene_StaffNames22[] = { 1048, 0 };
s16 staffScene_StaffNames23[] = { 1049, 1050, 1051, 1052, 1053, 1054, 1055, 1056, 1057, 1058, 1059, 1060, 1073, 0 };
s16 staffScene_StaffNames24[] = { 1061, 0 };
s16 staffScene_StaffNames25[] = { 1062, 0 };
s16 staffScene_StaffNames26[] = { 1063, 1064, 1065, 0 };
s16 staffScene_StaffNames27[] = { 1066, 1067 };
s16 staffScene_StaffNames28[] = { 1068, 1069 };
s16 staffScene_StaffNames29[] = { 1071, 1072, 1070, 0 };
s16 staffScene_LineCount1[] = { 4, 4, 4, 4, 4, 0 };
s16 staffScene_LineCount2[] = { 3, 3, 3, 0 };
s16 staffScene_LineCount3[] = { 2, 3, 3, 4, 4, 0 };
s16 staffScene_LineCount4[] = { 4, 3, 2, 4 };

StaffEntry staffScene_StaffTbl[] = {
    { (s32) staffScene_StaffNames1, 1, { 0, 0 }, (s32) staffScene_LineCount1, { 5, 18, 0, 0 }, (s32) staffScene_StaffNames2 },
    { 0x10000, 32783, { -44, -104 }, 0x52D0000, { -128, 15, -45, -52 }, 0x30000 },
    { (s32) staffScene_LineCount1, 1299, { 0, 0 }, (s32) staffScene_StaffNames4, { 0, 1, 0, 0 }, (s32) staffScene_LineCount1 },
    { 0x5140000, 32783, { -45, -40 }, 0x30000, { -128, 15, -44, -104 }, 0x5150000 },
    { (s32) staffScene_StaffNames6, 9, { 0, 0 }, (s32) staffScene_LineCount2, { 5, 22, 0, 0 }, (s32) staffScene_StaffNames7 },
    { 0x10000, 32783, { -44, -104 }, 0x5170000, { -128, 15, -45, -8 }, 0x30000 },
    { (s32) staffScene_LineCount1, 1304, { 0, 0 }, (s32) staffScene_StaffNames9, { 0, 16, 0, 0 }, (s32) staffScene_LineCount3 },
    { 0x5190000, 32783, { -44, 32 }, 0x20000, { -128, 15, -44, -104 }, 0x51A0000 },
    { (s32) staffScene_StaffNames11, 1, { 0, 0 }, (s32) staffScene_LineCount1, { 5, 27, 0, 0 }, (s32) staffScene_StaffNames12 },
    { 0x10000, 32783, { -44, -104 }, 0x51C0000, { -128, 15, -44, 44 }, 0x10000 },
    { (s32) staffScene_LineCount1, 1309, { 0, 0 }, (s32) staffScene_StaffNames14, { 0, 1, 0, 0 }, (s32) staffScene_LineCount1 },
    { 0x51E0000, 32783, { -44, 52 }, 0x20000, { -128, 15, -44, -104 }, 0x51F0000 },
    { (s32) staffScene_StaffNames16, 2, { 0, 0 }, (s32) staffScene_LineCount1, { 5, 32, 0, 0 }, (s32) staffScene_StaffNames29 },
    { 0x30000, 32783, { -44, -104 }, 0x52E0000, { -128, 15, -44, 60 }, 0x40000 },
    { (s32) staffScene_LineCount1, 1313, { 0, 0 }, (s32) staffScene_StaffNames18, { 0, 2, 0, 0 }, (s32) staffScene_LineCount1 },
    { 0x5220000, 32783, { -44, 72 }, 0x30000, { -128, 15, -44, -104 }, 0x5230000 },
    { (s32) staffScene_StaffNames20, 1, { 0, 0 }, (s32) staffScene_LineCount1, { 5, 36, 0, 0 }, (s32) staffScene_StaffNames21 },
    { 0x10000, 32783, { -44, -104 }, 0x5250000, { -128, 15, -44, 88 }, 0x10000 },
    { (s32) staffScene_LineCount1, 1318, { 0, 0 }, (s32) staffScene_StaffNames23, { 0, 13, 0, 0 }, (s32) staffScene_LineCount4 },
    { 0x5270000, 32783, { -44, 120 }, 0x10000, { -128, 15, -44, -104 }, 0x5280000 },
    { (s32) staffScene_StaffNames25, 1, { 0, 0 }, (s32) staffScene_LineCount1, { 5, 41, 0, 0 }, (s32) staffScene_StaffNames26 },
    { 0x30000, 32783, { -44, -104 }, 0x52A0000, { -128, 15, -44, -120 }, 0x20000 },
    { (s32) staffScene_LineCount1, 1323, { 0, 0 }, (s32) staffScene_StaffNames28, { 0, 2, 0, 0 }, (s32) staffScene_LineCount1 },
    { 0x52C0000, 0, { 0, 0 }, 0, { 0, 0, 0, 0 }, 0 }
};

// The figures that fly past next to the names.
CastData staffScene_CastTbl[] = {
    { 0, 45, 0.0f, 0x1009F, 0x1000F },
    { 0, 45, 0.0f, 0x2009F, 0x2000F },
    { 0, 45, 0.0f, 0x6009F, 0x6000F },
    { 0, 45, 0.0f, 0x3009F, 0x3000F },
    { 0, 45, 0.0f, 0x4009F, 0x4000F },
    { 0, 45, 0.0f, 0x5009F, 0x5000F },
    { 1, 69, 0.0f, 0x70000, 0x70004 },
    { 0, 45, 0.0f, 0xA0072, -1 },
    { 0, 69, 0.0f, 0xA00F4, 0xA0073 },
    { 0, 45, 80.0f, 0xF0002, -1 },
    { 0, 60, 0.0f, 0xA0068, 0xA006A },
    { 0, 45, 0.0f, 0xF0004, -1 },
    { 0, 45, 0.0f, 0xF0003, -1 },
    { 2, 45, 0.0f, 0xF0003, -1 },
    { 0, 45, 0.0f, 0x90053, 0x90055 },
    { 0, 45, 0.0f, 0xF0005, -1 },
    { 4, 75, 0.0f, 105, 104 },
    { 0, 45, 0.0f, 0xA009E, -1 },
    { 0, 45, 0.0f, 73, 74 },
    { 0, 45, 0.0f, 79, -1 },
    { 1, 45, 10.0f, 0xA00AF, -1 },
    { 0, 45, 0.0f, 0xA00CA, -1 },
    { 0, 45, 0.0f, 0xA00C9, -1 },
    { 0, 45, 0.0f, 106, -1 },
    { 0, 45, 0.0f, 0xA00CF, -1 },
    { 1, 45, 110.0f, 0xA00D4, -1 },
    { 0, 69, 0.0f, 0xA00E6, 0xA00E8 },
    { 0, 45, 80.0f, 0xA00D7, -1 },
    { -1, 0, 0.0f, 0, -1 }
};

Vec3f staffScene_CastPosTbl[] = {
    { 35.0f, 95.0f, 310.0f },
    { -40.0f, 95.0f, 305.0f },
    { 125.0f, 95.0f, 375.0f },
    { 200.0f, 55.0f, 380.0f },
    { -135.0f, 90.0f, 300.0f },
    { -195.0f, 60.0f, 355.0f },
    { 255.0f, 125.0f, 0.0f },
    { 340.0f, 90.0f, -10.0f },
    { -260.0f, 235.0f, 95.0f },
    { 0.0f, 125.0f, -295.0f },
    { -135.0f, 125.0f, -70.0f },
    { 120.0f, 130.0f, 80.0f }
};

// Entries of CastTbl that stand together in the end picture.
s16 staffScene_CastNoTbl[] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 8, 11, 0, 0, 0, 0 };
void (*staffScene_SceneTbl[])(void) = { staffScene_TakeOffScene, staffScene_FlyScene, staffScene_StaffScene, staffScene_EndScene };

// Shows the title before the names.
void staffScene_StaffTitleShow(void) {
    GAMEMES text;
    s16 mesId;
    s32 length;
    s32 alpha;
    s32 i;
    s32 time;

    HuPrcSleep(30);
    mesId = GMesFontMesCreate(&text, staffScene_StaffTitle, 0, -1, -1);
    SprPosSet(text.strGId[mesId], 0, 0xA0, 0x78);
    time = 0;
    length = strlen(staffScene_StaffTitle) + 1;
    for (alpha = 0; alpha < 0x100; alpha += 3, time++) {
        for (i = 1; i < length; i++) {
            HuSprAlphaSet(text.strGId[mesId], i, alpha);
        }
        if (time == 45) {
            PlayMusic(5);
        }
        HuPrcSleep(0);
    }
    HuPrcSleep(30);
    HuPrcSleep(30);
    for (alpha = 0xFF; alpha > 0; alpha -= 3) {
        for (i = 1; i < length; i++) {
            HuSprAlphaSet(text.strGId[mesId], i, alpha);
        }
        HuPrcSleep(0);
    }
    GMesKillAllSpr(&text);
    HuPrcSleep(2);
}

// The star in front of a moving background, with the title and the names.
void staffScene_StaffScene(void) {
    Process *starProc;
    Process *backProc;

    Hu3DBackClearSet(0);
    staffScene_CameraSet(&staffScene_StaffCamera);
    starProc = omAddPrcObj(staffScene_StarProc, 0x3F00, 0x1000, 0);
    omPrcSetStatBit(starProc, 0xA0);
    starProc->user_data = &staffScene_StarCmd;
    backProc = omAddPrcObj(staffScene_BackProc, 0x3F00, 0x1000, 0);
    omPrcSetStatBit(backProc, 0xA0);
    backProc->user_data = &staffScene_BackCmd;
    SetFadeInTypeAndTime(0, 3);
    HuPrcSleep(3);
    staffScene_StarCmd.command = 4;
    HuPrcVSleep();
    if (staffScene_StarCmd.state != 3) {
        do {
            HuPrcVSleep();
        } while (staffScene_StarCmd.state != 3);
    }
    staffScene_StaffTitleShow();
    staffScene_StaffExec();
    staffScene_StarCmd.command = 5;
    if (staffScene_StarCmd.state != 7) {
        do {
            HuPrcVSleep();
        } while (staffScene_StarCmd.state != 7);
    }
    WipeColorSet(0xFF, 0xFF, 0xE0);
    InitFadeOut(0, 3);
    HuPrcSleep(3);
    staffScene_StarCmd.command = 1;
    staffScene_BackCmd = 1;
    if (staffScene_StarCmd.state >= 0) {
        do {
            HuPrcSleep(0);
        } while (staffScene_StarCmd.state >= 0);
    }
    EndProcess(starProc);
    if (staffScene_BackState >= 0) {
        do {
            HuPrcSleep(0);
        } while (staffScene_BackState >= 0);
    }
    EndProcess(backProc);
    HuPrcSleep(0);
}

// The letters of the last message fade in one after the other.
void staffScene_FinalMesShow(s16 *castCommand) {
    GAMEMES mes;
    s16 *alpha;
    s16 *cur;
    s16 id;
    s32 length;
    s32 started;
    s32 value;
    s32 i;

    HuPrcSleep(15);
    id = GMesFontMesCreate(&mes, staffScene_FinalMes, 1, -1, -1);
    SprPosSet(mes.strGId[id], 0, 0xA0, 0x28);
    length = strlen(staffScene_FinalMes) + 1;
    alpha = HuMemAllocTag(length * sizeof(s16), 0x7918);
    value = 9;
    for (i = 1, cur = alpha; i < length; i++, cur++, value -= 18) {
        SprScaleSet(mes.strGId[id], i, 0.56f, 1.5f);
        HuSprAlphaSet(mes.strGId[id], i, 0);
        *cur = value;
    }
    started = 1;
    do {
        value = 0;
        cur = alpha;
        if (started != 0 && *alpha > 0x80) {
            started = 0;
            PlaySound(0x86);
        }
        for (i = 1; i < length; i++, cur++) {
            if (*cur > 0 && *cur < 0x108) {
                if (*cur > 0xFF) {
                    *cur = 0xFF;
                }
                HuSprAlphaSet(mes.strGId[id], i, *cur);
                value++;
            }
            *cur += 9;
        }
        HuPrcSleep(0);
    } while (value != 0);
    *castCommand = 2;
    HuPrcSleep(30);
    for (value = 0xFF; value > 0; value -= 9) {
        for (i = 1; i < length; i++) {
            HuSprAlphaSet(mes.strGId[id], i, value);
        }
        HuPrcSleep(0);
    }
    GMesKillAllSpr(&mes);
    HuMemFree(alpha);
    HuPrcSleep(0);
}

// All figures stand together, the star flies away, and THE END stays for up to 30 seconds.
void staffScene_EndScene(void) {
    GAMEMES font;
    Process *models;
    Process *camera;
    void *data;
    s32 length;
    s32 i;
    s32 j;
    f32 height;
    s16 x;
    s16 y;
    f32 scale;
    s16 sprite;
    s16 group;
    s16 model;
    s16 picture;
    s16 message;
    s16 row;
    s16 count;

    Hu3DBackClearSet(0);
    staffScene_CameraSet(&staffScene_EndCamera);
    data = DataReadTemp(0xF0006);
    sprite = SprAnimRead(data);
    FreeTemp(data);
    group = SprCreate(6, 0);
    i = 0;
    x = 80;
    for (count = 0; count < 2; count++) {
        y = -64;
        for (row = 0; row < 3; row++) {
            SprAnimSet(group, i, sprite, 0);
            HuSprAnmModeSet(group, i, 0);
            SprAttrSet(group, i, 0x5000);
            SprPrioSet(group, i, 0xFFFF);
            SprPosSet(group, i, x, y);
            y += 128;
            i++;
        }
        x += 160;
    }
    models = omAddPrcObj(staffScene_CastProc, 0x3F00, 0x1000, 0);
    omPrcSetStatBit(models, 0xA0);
    models->user_data = &staffScene_CastCmd;
    camera = omAddPrcObj(staffScene_EndStarProc, 0x3F00, 0x1000, 0);
    omPrcSetStatBit(camera, 0xA0);
    camera->user_data = &staffScene_EndStarCmd;
    HuPrcVSleep();
    model = LoadFormFile(0xA00E0, 0x6B9);
    Hu3DModelScaleSet(model, 7.0f, 7.0f, 7.0f);
    Hu3DModelRotSet(model, 8.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, 1);
    SetFadeInTypeAndTime(0, 3);
    HuPrcSleep(1);
    staffScene_EndStarCmd.command = 4;
    HuPrcVSleep();
    while (staffScene_EndStarCmd.state != 3) {
        HuPrcVSleep();
    }
    staffScene_FinalMesShow(&staffScene_CastCmd);
    staffScene_EndStarCmd.command = 5;
    HuPrcVSleep();
    while (staffScene_EndStarCmd.state != 6) {
        HuPrcVSleep();
    }
    staffScene_CastCmd = 3;
    height = 0.0f;
    while (staffScene_EndStarCmd.state != 7) {
        height -= 5.0f;
        Hu3DModelPosSet(model, 0.0f, height, 0.0f);
        HuPrcVSleep();
    }
    staffScene_EndStarCmd.command = 1;
    picture = MBSprSlotCreate(0xA0161, 10, 96, 56);
    MBSprSlotColorSet(picture, 255, 255, 255);
    PlaySound(0x4E);
    for (scale = 0.0f; scale < 2.0f; scale += 0.5f) {
        MBSprSlotScaleSet(picture, scale, scale);
        HuPrcVSleep();
    }
    staffScene_CastCmd = -1;
    for (; scale > 0.0f; scale -= 0.5f) {
        MBSprSlotScaleSet(picture, scale, scale);
        HuPrcVSleep();
    }
    if (picture >= 0) {
        MBSprSlotKill(picture);
    }
    HuPrcSleep(1);
    message = GMesFontMesCreate(&font, staffScene_TheEndMes, 1, -1, -1);
    SprPosSet(font.strGId[message], 0, 160, 120);
    length = strlen(staffScene_TheEndMes) + 1;
    for (j = 0; j < 255; j += 4) {
        for (i = 1; i < length; i++) {
            HuSprAlphaSet(font.strGId[message], i, j);
        }
        HuPrcSleep(0);
    }
    for (i = 1; i < length; i++) {
        HuSprAlphaSet(font.strGId[message], i, 255);
    }
    for (i = 1800; i != 0; i--) {
        count = 0;
        for (j = 0; j < 4; j++) {
            if (HuGetPadInserted(j) != 0 && (ContBtnTrg[j] & 0xF000)) {
                count++;
                break;
            }
        }
        if (count) {
            break;
        }
        HuPrcSleep(0);
    }
    WipeColorSet(0, 0, 0);
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    HuAudSeqFadeOut(40);
    staffScene_EndStarCmd.command = 1;
    SprKill(group);
    SprAnimKill(sprite);
    Hu3DModelKill(model);
    GMesKillAllSpr(&font);
    while (staffScene_EndStarCmd.state >= 0) {
        HuPrcSleep(0);
    }
    EndProcess(camera);
    while (staffScene_CastState != -1) {
        HuPrcSleep(0);
    }
    EndProcess(models);
    HuPrcSleep(0);
}

// Swings the star. With stopF it returns 1 as soon as the star is upright.
s32 staffScene_StarSwing(StarSwingWork *star, s32 stopF) {
    s16 result;
    f32 *rotZ;
    f32 angle;
    f32 swing;

    rotZ = (u8 *) star + 0x24;
    if ((stopF == 0) || (result = 1, (star->rotZ != 0.0f))) {
        swing = sindf(staffScene_StarSwingAngle) * 30.0f;
        angle = staffScene_StarSwingAngle + 6.0f;
        staffScene_StarSwingAngle = angle;
        if (angle > 360.0f) {
            staffScene_StarSwingAngle = angle - 360.0f;
        }
        if ((stopF != 0) && ((swing * *rotZ) < 0.0f)) {
            staffScene_StarSwingAngle = 0.0f;
            *rotZ = 0.0f;
            return 1;
        }
        *rotZ = swing;
        result = 0;
        return result;
    }
    return result;
}

// The star pulses and flies to the back.
void staffScene_StarFlyBack(StarFlyBackWork *star) {
    StarScaleKey *key = staffScene_StarScaleKeyTbl;
    Vec3f *scale = &star->scale;
    Vec3f *pos;
    f32 *angleX;
    f32 *angleY;
    f32 step;
    f32 speedY;
    f32 speedZ;
    f32 accel;
    f32 accelX;
    f32 turn;
    f32 time;
    s32 i;

    while (key->time != 0) {
        step = key->scale - scale->x;
        step /= key->time;
        for (i = key->time; i != 0; i--) {
            if (i == 1) {
                scale->x = key->scale;
                scale->y = key->scale;
                scale->z = key->scale;
            } else {
                scale->x = step + scale->x;
                scale->y = step + scale->y;
                scale->z = step + scale->z;
            }
            HuPrcVSleep();
        }
        key++;
    }
    HuPrcSleep(6);
    pos = &star->pos;
    step = 3600.0f;
    turn = staffScene_StarBackPos.y - star->pos.y;
    speedY = -10.0f;
    turn = turn * 2.0f / step;
    time = 60.0f;
    accel = turn - -0.33333334f;
    speedZ = (staffScene_StarBackPos.z - star->pos.z) / time;
    step = -12.0f;
    accelX = 0.4f;
    turn = 24.0f;
    angleY = &star->rot.y;
    angleX = &star->rot.x;
    for (i = 60; i != 0; i--) {
        pos->x = step + pos->x;
        step += accelX;
        pos->y = speedY + pos->y;
        speedY += accel;
        pos->z = speedZ + pos->z;
        *angleY -= turn;
        if (*angleY < 0.0f) {
            *angleY += 360.0f;
        }
        if (i < 5) {
            *angleX -= 4.0f;
        }
        HuPrcVSleep();
    }
    *pos = staffScene_StarBackPos;
    *angleY = 0.0f;
    HuPrcSleep(2);
}

// The star flies past the camera.
void staffScene_StarFlyFront(StarWork *star) {
    Vec3f *pos;
    f32 *angle;
    f32 *tilt;
    f32 dist;
    f32 time;
    f32 accelX;
    f32 speedX;
    f32 speedY;
    f32 speedZ;
    f32 accelY;
    s32 i;

    HuPrcSleep(2);
    pos = &star->pos;
    time = 3600.0f;
    dist = staffScene_StarFrontPos.y - star->pos.y;
    speedY = 5.0f;
    dist = 2.0f * dist / time;
    time = 60.0f;
    accelY = dist - 2.0f * speedY / time;
    dist = staffScene_StarFrontPos.z;
    speedZ = (dist - star->pos.z) / time;
    speedX = -12.0f;
    accelX = 0.4f;
    angle = &star->rot.y;
    tilt = &star->rot.x;
    i = 60;
    while (i != 0) {
        if (*tilt < 0.0f) {
            *tilt += 4.0f;
            if (*tilt > 0.0f) {
                *tilt = 0.0f;
            }
        }
        pos->x += speedX;
        speedX += accelX;
        pos->y += speedY;
        speedY += accelY;
        pos->z += speedZ;
        *angle = atan2df(0.0f - pos->x, 500.0f - pos->z);
        HuPrcVSleep();
        i--;
    }
    *pos = staffScene_StarFrontPos;
    *angle = 180.0f;
}

// Process: the star of the first scene.
void staffScene_StarProc(void) {
    StarProcWork *work = HuPrcCurrentGet()->user_data;
    StarWork *model;
    s16 *shadow;

    model = staffScene_StarCreate();
    model->pos = staffScene_StarStartPos;
    shadow = staffScene_SparkleCreate(model, 0);
    shadow[11] = 4;
    work->state = 0;
    while (1) {
        HuPrcVSleep();
        if (work->command != 0) {
            work->state = work->command;
            work->command = 0;
        }
        if (work->state == 1) {
            break;
        }
        switch (work->state) {
            case 0:
                break;
            case 4:
                model->rot.x = 0.0f;
                staffScene_StarFlyBack(model);
                work->state = 3;
                break;
            case 3:
                model->rot.x = -20.0f;
                staffScene_StarSwing(model, 0);
                break;
            case 5:
                if (staffScene_StarSwing(model, 1) != 0) {
                    work->state = 6;
                }
                break;
            case 6:
                staffScene_StarFlyFront(model);
                work->state = 7;
                break;
            case 7:
                break;
        }
    }
    staffScene_SparkleKill(shadow);
    staffScene_StarKill(model);
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// The star comes back to EndStarBackPos.
void staffScene_EndStarFlyBack(StarWork *star) {
    Vec3f *pos;
    f32 *angle;
    f32 dist;
    f32 accelX;
    f32 speedX;
    f32 speedY;
    f32 speedZ;
    f32 accelY;
    f32 time;
    s32 i;

    HuPrcSleep(2);
    pos = &star->pos;
    time = 3600.0f;
    dist = staffScene_EndStarBackPos.y - star->pos.y;
    speedY = 5.0f;
    dist = 2.0f * dist / time;
    time = 60.0f;
    accelY = dist - 2.0f * speedY / time;
    dist = staffScene_EndStarBackPos.z;
    speedZ = (dist - star->pos.z) / time;
    speedX = 12.0f;
    accelX = -0.4f;
    angle = &star->rot.y;
    i = 60;
    while (i != 0) {
        pos->x += speedX;
        speedX += accelX;
        pos->y += speedY;
        speedY += accelY;
        pos->z += speedZ;
        *angle = atan2df(0.0f - pos->x, 500.0f - pos->z);
        HuPrcVSleep();
        i--;
    }
    *pos = staffScene_EndStarBackPos;
    *angle = 0.0f;
}

// The star flies away for good.
void staffScene_EndStarLeave(StarWork *star) {
    Vec3f *pos = &star->pos;
    f32 *angle;
    f32 distX;
    f32 distY;
    f32 distZ;
    f32 speedX;
    f32 speedY;
    f32 speedZ;
    f32 accelX;
    f32 accelY;
    f32 accelZ;
    s32 i;

    distY = staffScene_StarLeavePos.y - star->pos.y;
    speedY = -25.0f;
    distY = 2.0f * distY / 3600.0f;
    accelY = distY - 2.0f * speedY / 60.0f;
    distX = staffScene_StarLeavePos.x - star->pos.x;
    speedX = 35.0f;
    distX = 2.0f * distX / 3600.0f;
    accelX = distX - 2.0f * speedX / 60.0f;
    distZ = staffScene_StarLeavePos.z - star->pos.z;
    speedZ = -12.0f;
    distZ = 2.0f * distZ / 3600.0f;
    accelZ = distZ - 2.0f * speedZ / 60.0f;
    angle = &star->rot.y;
    i = 60;
    while (i != 0) {
        pos->x += speedX;
        speedX += accelX;
        pos->y += speedY;
        speedY += accelY;
        pos->z += speedZ;
        speedZ += accelZ;
        *angle += 10.0f;
        if (*angle > 360.0f) {
            *angle -= 360.0f;
        }
        i--;
        HuPrcVSleep();
    }
}

// Process: the star of the last scene.
void staffScene_EndStarProc(void) {
    StarProcWork *work = HuPrcCurrentGet()->user_data;
    StarWork *model = staffScene_StarCreate();
    SparkleCommandWork *shadow;
    StarWork *target;
    Vec3f *pos;
    s32 time;

    model->pos = staffScene_EndStarStartPos;
    model->rot.y = 180.0f;
    shadow = staffScene_SparkleCreate(model, 0);
    shadow->command = 4;
    work->state = 0;
    while (1) {
        HuPrcVSleep();
        target = model;
        if (work->command != 0) {
            work->state = work->command;
            work->command = 0;
        }
        if (work->state == 1) {
            break;
        }
        switch (work->state) {
            case 0:
                break;
            case 4:
                staffScene_EndStarFlyBack(target);
                shadow->command = 6;
                work->state = 3;
                break;
            case 5:
                shadow->command = 7;
                pos = &target->pos;
                time = 90;
                work->state = 6;
            case 3:
                staffScene_StarSwing(target, 0);
                break;
            case 6:
                staffScene_StarSwing(target, 1);
                if (time != 0) {
                    time--;
                    pos->z -= 12.0f;
                    Center.z -= 12.0f;
                } else {
                    PlaySound(0x4C);
                    staffScene_EndStarLeave(target);
                    work->state = 7;
                }
                break;
        }
    }
    staffScene_SparkleKill(shadow);
    staffScene_StarKill(target);
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// Background picture that scrolls down.
void staffScene_BackProc(void) {
    s16 pos[6][2];
    s16 *work = HuPrcCurrentGet()->user_data;
    void *data;
    s16 image;
    s16 group;
    s32 i;
    s16 x;
    s16 y;
    s16 column;
    s16 row;

    data = DataReadTemp(0xF0006);
    image = SprAnimRead(data);
    FreeTemp(data);
    group = SprCreate(6, 0);
    i = 0;
    for (x = 0x50, column = 0; column < 2; column++, x += 0xA0) {
        for (y = -0x40, row = 0; row < 3; row++) {
            SprAnimSet(group, i, image, 0);
            HuSprAnmModeSet(group, i, 0);
            SprAttrSet(group, i, 0x5000);
            SprPrioSet(group, i, 0xFFFF);
            pos[i][0] = x;
            pos[i][1] = y;
            SprPosSet(group, i, x, y);
            y += 0x80;
            i++;
        }
    }
    while (work[0] != 1) {
        for (i = 0; i < 6; i++) {
            pos[i][1] += 2;
            if (pos[i][1] > 0x140) {
                pos[i][1] -= 0x180;
            }
            SprPosSet(group, i, pos[i][0], pos[i][1]);
        }
        HuPrcVSleep();
    }
    SprKill(group);
    SprAnimKill(image);
    work[1] = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// Moves the title of a staff group in and out. The corner changes from group to group.
void staffScene_TitleProc(void) {
    GAMEMES text;
    TitleProcWork *work = HuPrcCurrentGet()->user_data;
    void *mes;
    s32 x;
    s32 y;
    s32 endX;
    s32 endY;
    s32 speedX;
    s32 speedY;
    s32 width;
    s32 i;
    s16 length;
    s16 mesId;
    s16 group;
    s16 next;
    f32 scale;

    group = SprCreate(1, 0);
    SprAnimSet(group, 0, work->image, 0);
    HuSprAnmModeSet(group, 0, 0);
    SprAttrSet(group, 0, 0x100C);
    SprPrioSet(group, 0, 0x1000);
    SprPosSet(group, 0, 400, 0);
    SprScaleSet(group, 0, 0.5f, 0.5f);
    mesId = -1;
    work->state = 1;
    do {
        switch (work->command) {
            case -1:
                work->state = 0;
                work->command = 0;
                break;
            default:
                work->command = 0;
                break;
            case 1:
                mes = HuStrRead(*work->mes);
                mesId = GMesFontMesCreate(&text, mes, 0, 0, -1);
                length = HuWinStrLen(mes);
                HuStrFree(mes);
                width = length * 16;
                if (width >= 272) {
                    scale = 272.0f / width;
                    width = 264;
                    for (i = 1; i < length + 1; i++) {
                        SprScaleSet(text.strGId[mesId], i, scale, 1.0f);
                    }
                }
                SprPosSet(text.strGId[mesId], 0, 320, 0);
                switch (work->side) {
                    case 0:
                        y = 248;
                        x = 312 - width;
                        speedX = 0;
                        speedY = -6;
                        endX = x;
                        endY = 32;
                        break;
                    case 1:
                        y = 32;
                        x = 352;
                        speedX = -6;
                        speedY = 0;
                        endX = 48;
                        endY = 32;
                        break;
                    case 2:
                        y = -16;
                        x = 48;
                        speedX = 0;
                        speedY = 6;
                        endX = 48;
                        endY = 208;
                        break;
                    case 3:
                        y = 208;
                        x = -32 - width;
                        speedX = 6;
                        speedY = 0;
                        endX = 312 - width;
                        endY = 208;
                        break;
                }
                next = 3;
                work->state = 2;
                work->command = 0;
                break;
            case 2:
                switch (work->side) {
                    case 0:
                        endY = -16;
                        speedY = -8;
                        break;
                    case 1:
                        endX = -32 - width;
                        speedX = -8;
                        break;
                    case 2:
                        endY = 256;
                        speedY = 8;
                        break;
                    case 3:
                        endX = 352;
                        speedX = 8;
                        break;
                }
                next = 4;
                work->state = 2;
                work->command = 0;
                break;
        }
        switch (work->state) {
            case 2:
                if (endX != x || endY != y) {
                    if (speedX != 0) {
                        s32 dist = endX - x;

                        x += speedX;
                        if (dist * (endX - x) < 0) {
                            x = endX;
                        }
                    }
                    if (speedY != 0) {
                        s32 dist = endY - y;

                        y += speedY;
                        if (dist * (endY - y) < 0) {
                            y = endY;
                        }
                    }
                    SprPosSet(text.strGId[mesId], 0, x, y);
                    SprPosSet(group, 0, x - 16, y);
                }
                if (endX == x && endY == y) {
                    work->state = next;
                }
                break;
            case 3:
                break;
            case 4:
                SprPosSet(group, 0, 400, 0);
                GMesKillAllSpr(&text);
                mesId = -1;
                work->state = 1;
                break;
        }
        HuPrcVSleep();
    } while (work->state != 0);
    SprKill(group);
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// Moves up to four names in and out. The last name of one list has a mark in front of it.
void staffScene_NameProc(void) {
    StaffLines lines;
    s16 back;
    s16 done;
    s16 *strings;
    s16 *counts;
    s16 count;
    s16 next;
    s16 width;
    s16 wait;
    s32 stepX;
    s32 stepY;
    s32 endX;
    s32 endY;
    s16 image;
    s16 mark;
    s16 marked;
    StaffText *work = HuPrcCurrentGet()->user_data;
    void *data;
    s32 x;
    s32 y;
    s32 dist;
    s16 length;
    s32 i;

    back = SprCreate(4, 0);
    for (i = 0; i < 4; i++) {
        SprAnimSet(back, i, work->image, 0);
        HuSprAnmModeSet(back, i, 0);
        SprAttrSet(back, i, 0x100C);
        SprPrioSet(back, i, 0x1000);
        SprPosSet(back, i, 400, 0);
        SprScaleSet(back, i, 0.5f, 0.5f);
        lines.ids[i] = HuWinCreate(320, 240, 264, 32, 0, 0);
        lines.windows[i] = HuWinPtrGet(lines.ids[i]);
        lines.windows[i]->speed = lines.windows[i]->charTime = 0;
        lines.windows[i]->spaceX = 4;
        SprAttrSet(lines.windows[i]->sprGrp, 0, 0x8000);
        HuWinMesPalFirstSet(lines.ids[i], 40, 200, 255);
    }
    data = DataReadTemp(0xF0007);
    image = SprAnimRead(data);
    FreeTemp(data);
    mark = -1;
    marked = 0;
    work->state = 1;
    do {
        switch (work->command) {
            case 1:
                strings = work->strings;
                counts = work->counts;
                done = 0;
                work->state = 2;
                if (strings == staffScene_StaffNames23) {
                    marked = 1;
                }
                break;
            case 2:
                work->state = 3;
                break;
            case -1:
                work->state = 0;
                break;
        }
        work->command = 0;
        switch (work->state) {
            case 2:
                if (done < work->total) {
                    width = 0;
                    for (i = 0; i < *counts && done < work->total; i++, done++) {
                        HuWinPageClear(lines.windows[i]);
                        LoadStringIntoWindow(lines.ids[i], *strings, 0, 0);
                        strings++;
                        SprPosSet(lines.windows[i]->sprGrp, 0, 320, 0);
                        length = HuWinStrLen(lines.windows[i]->stringPtr) + 1;
                        length *= lines.windows[i]->spaceX;
                        length += HuWinMesWidthGet(lines.windows[i]->stringPtr, 0);
                        length += 8;
                        lines.widths[i] = length;
                        if (width < length) {
                            width = length;
                        }
                    }
                    if (marked && done == work->total) {
                        i--;
                        mark = SprCreate(1, 0);
                        SprAnimSet(mark, 0, image, 0);
                        HuSprAnmModeSet(mark, 0, 0);
                        SprAttrSet(mark, 0, 0x100C);
                        SprPrioSet(mark, 0, 0x1000);
                        SprPosSet(mark, 0, 400, 0);
                        i++;
                    }
                    counts++;
                    count = i;
                    switch (work->corner) {
                        case 0:
                            y = 224 - count * 16;
                            x = 352;
                            stepX = -6;
                            stepY = 0;
                            endX = 48;
                            endY = y;
                            break;
                        case 1:
                            y = -16;
                            x = 308 - width;
                            stepX = 0;
                            stepY = 6;
                            endX = x;
                            endY = 224 - count * 16;
                            break;
                        case 2:
                            y = 24;
                            x = -32 - width;
                            stepX = 6;
                            stepY = 0;
                            endX = 308 - width;
                            endY = 24;
                            break;
                        case 3:
                            y = 248;
                            x = 48;
                            stepX = 0;
                            stepY = -6;
                            endX = 48;
                            endY = 24;
                            break;
                    }
                    wait = 90;
                    work->state = 3;
                    next = done < work->total ? 4 : 5;
                } else {
                    work->state = 1;
                }
                break;
            case 3:
                if ((endX != x) | (endY != y)) {
                    if (stepX != 0) {
                        dist = endX - x;
                        x += stepX;
                        dist *= endX - x;
                        if (dist < 0) {
                            x = endX;
                        }
                    }
                    if (stepY != 0) {
                        dist = endY - y;
                        y += stepY;
                        dist *= endY - y;
                        if (dist < 0) {
                            y = endY;
                        }
                    }
                    for (i = 0; i < count; i++) {
                        dist = i * 16;
                        SprPosSet(lines.windows[i]->sprGrp, 0, x, y + dist);
                        SprPosSet(back, i, x - 10, y + (s16) (dist + 4));
                        if ((mark >= 0) & (i == 3)) {
                            SprPosSet(lines.windows[i]->sprGrp, 0, x + 37, y + dist);
                            SprPosSet(mark, 0, x + 16, y + (s16) (dist + 6));
                        }
                    }
                }
                if ((endX == x) & (endY == y)) {
                    work->state = next;
                    if ((next == 1) & (mark >= 0)) {
                        HuWinScaleSet(lines.ids[3], 1.0f, 1.0f);
                        SprKill(mark);
                        mark = -1;
                        marked = 0;
                    }
                }
                break;
            case 4:
            case 5:
                if (wait != 0) {
                    wait--;
                } else {
                    switch (work->corner) {
                        case 0:
                            endX = -32 - width;
                            stepX = -8;
                            break;
                        case 1:
                            endY = 256;
                            stepY = 8;
                            break;
                        case 2:
                            endX = 352;
                            stepX = 8;
                            break;
                        case 3:
                            endY = -64;
                            stepY = -8;
                            break;
                    }
                    if (done < work->total) {
                        work->state = 3;
                        next = 2;
                    } else {
                        next = work->state = 1;
                    }
                }
                break;
        }
        HuPrcVSleep();
    } while (work->state != 0);
    SprAnimKill(image);
    if (mark >= 0) {
        SprKill(mark);
    }
    SprKill(back);
    HuWinAllKill();
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// Shows the names one after another.
void staffScene_StaffExec(void) {
    TitleWork title;
    NameWork names;
    NameWork cast;
    void *data;
    Process *titleProc;
    Process *nameProc;
    Process *castProc;
    StaffEntry *entry;
    s16 index;
    s16 sprite;

    data = DataReadTemp(0xA0014);
    sprite = SprAnimRead(data);
    FreeTemp(data);
    title.image = sprite;
    names.image = sprite;
    titleProc = omAddPrcObj(staffScene_TitleProc, 0x3F08, 0x800, 0);
    titleProc->user_data = &title;
    title.command = 0;
    omPrcSetStatBit(titleProc, 0xA0);
    nameProc = omAddPrcObj(staffScene_NameProc, 0x3F08, 0x800, 0);
    nameProc->user_data = &names;
    names.command = 0;
    omPrcSetStatBit(nameProc, 0xA0);
    castProc = omAddPrcObj(staffScene_CastShowProc, 0x3F08, 0x800, 0);
    castProc->user_data = &cast;
    cast.command = 0;
    omPrcSetStatBit(castProc, 0xA0);
    HuPrcVSleep();
    index = 0;
    for (entry = staffScene_StaffTbl; entry->strings != 0;) {
        title.mes = (s32 *) entry->pad_0C;
        title.corner = index;
        title.command = 1;
        while (title.state != 3) {
            HuPrcVSleep();
        }
        names.total = entry->total;
        names.strings = entry->strings;
        names.lineCounts = entry->lineCounts;
        names.corner = index;
        names.command = 1;
        do {
            HuPrcVSleep();
        } while (names.state != 5);
        cast.corner = index;
        cast.command = 1;
        do {
            HuPrcVSleep();
        } while (cast.state != 4);
        cast.command = 2;
        names.command = 2;
        do {
            HuPrcVSleep();
        } while (names.state != 1);
        title.command = 2;
        do {
            HuPrcVSleep();
        } while (title.state != 1);
        index++;
        if (index >= 4) {
            index = 0;
        }
        entry = (StaffEntry *) &entry->next;
        if (entry->strings == 0) {
            break;
        }
        HuPrcSleep(30);
    }
    title.command = -1;
    names.command = -1;
    cast.command = -1;
    while (title.state != -1) {
        HuPrcVSleep();
    }
    while (names.state != -1) {
        HuPrcVSleep();
    }
    while (cast.state != -1) {
        HuPrcVSleep();
    }
    EndProcess(titleProc);
    EndProcess(nameProc);
    EndProcess(castProc);
    SprAnimKill(sprite);
}

s32 LoadFormBinary(u8* arg0, u32 arg1);
void DataCloseTemp(void *file);

// Loads the next figure and lets it fly past.
void staffScene_CastShowProc(void) {
    StaffPicture effect;
    Vec3f offset;
    Vec3f target;
    Vec3f step;
    StaffShow *work = HuPrcCurrentGet()->user_data;
    CastData *entry;
    void *data;
    Vec3f *pos;
    s16 light;
    s16 model;
    s16 motion;
    s16 delay;
    s16 next;
    s16 time;
    s32 passed;

    light = LoadFormFile(0xF0001, 0x6B9);
    Hu3DModelAttrChange(light, 4, 4);
    effect.scale.x = 1.0f;
    effect.scale.y = 1.0f;
    effect.scale.z = 1.0f;
    effect.rot.x = 0.0f;
    effect.rot.y = 0.0f;
    effect.rot.z = 0.0f;
    pos = &effect.pos;
    entry = staffScene_CastTbl;
    work->state = 1;
    do {
        switch (work->command) {
            case -1:
                work->state = 0;
                work->command = 0;
                break;
            case 1:
                if (entry->type < 0) {
                    entry = staffScene_CastTbl;
                }
                data = DataReadTemp(entry->file);
                HuPrcVSleep();
                model = LoadFormBinary(data, 0x68D);
                Hu3DMotionAttrChange(model, 2, 2);
                FreeTemp(data);
                if (entry->motFile >= 0) {
                    HuPrcVSleep();
                    data = DataReadTemp(entry->motFile);
                    HuPrcVSleep();
                    motion = LoadFormBinary(data, 0x1D);
                    FreeTemp(data);
                    delay = entry->motDelay;
                } else {
                    motion = -1;
                }
                offset.x = 0.0f;
                offset.y = entry->offsetY;
                offset.z = 0.0f;
                switch (entry->type) {
                    case 1:
                        Hu3DModelScaleSet(model, 0.7f, 0.7f, 0.7f);
                        break;
                    case 2: {
                        HmfModel *hmf = &HmfModelData[model];

                        data = DataReadTemp(0x90041);
                        HmfAnimCreate(hmf->hmf, data, 0, "coin_DEF");
                        DataCloseTemp(data);
                        Hu3DModelRemakeStatic(model);
                        break;
                    }
                    case 3:
                        break;
                    case 4:
                        Hu3DModelScaleSet(model, 0.5f, 0.5f, 0.5f);
                        break;
                    case 5:
                        break;
                }
                switch (work->corner) {
                    case 0:
                        pos->x = -1100.0f;
                        pos->y = 780.0f;
                        pos->z = -780.0f;
                        target.x = 400.0f;
                        target.y = 40.0f;
                        target.z = 680.0f;
                        break;
                    case 1:
                        pos->x = -1100.0f;
                        pos->y = -250.0f;
                        pos->z = -780.0f;
                        target.x = 400.0f;
                        target.y = 330.0f;
                        target.z = 680.0f;
                        break;
                    case 2:
                        pos->x = 1100.0f;
                        pos->y = -250.0f;
                        pos->z = -780.0f;
                        target.x = -400.0f;
                        target.y = 330.0f;
                        target.z = 680.0f;
                        break;
                    case 3:
                        pos->x = 1100.0f;
                        pos->y = 780.0f;
                        pos->z = -780.0f;
                        target.x = -400.0f;
                        target.y = 40.0f;
                        target.z = 680.0f;
                        break;
                }
                step.x = (target.x - pos->x) * (1.0f / 120.0f);
                step.y = (target.y - pos->y) * (1.0f / 120.0f);
                step.z = (target.z - pos->z) * (1.0f / 120.0f);
                Hu3DModelAttrChange(model, 4, 0);
                Hu3DModelAttrChange(light, 4, 0);
                work->state = 2;
                work->command = 0;
                next = 3;
                time = 0;
                entry++;
                break;
            case 2:
                work->state = 1;
                break;
        }
        switch (work->state) {
            case 2:
                time++;
                if (target.x == pos->x && target.y == pos->y && target.z == pos->z) {
                    work->state = next;
                } else {
                    if (motion >= 0) {
                        if (time == delay) {
                            Hu3DMotionCopy(model, motion);
                        }
                    }
                    if (target.x != pos->x) {
                        passed = 0;
                        if (pos->x < target.x) {
                            passed = 1;
                        }
                        pos->x += step.x;
                        if (pos->x < target.x) {
                            passed ^= 1;
                        }
                        if (passed) {
                            pos->x = target.x;
                        }
                    }
                    if (target.y != pos->y) {
                        passed = 0;
                        if (pos->y < target.y) {
                            passed = 1;
                        }
                        pos->y += step.y;
                        if (pos->y < target.y) {
                            passed ^= 1;
                        }
                        if (passed) {
                            pos->y = target.y;
                        }
                    }
                    if (target.z != pos->z) {
                        passed = 0;
                        if (pos->z < target.z) {
                            passed = 1;
                        }
                        pos->z += step.z;
                        if (pos->z < target.z) {
                            passed ^= 1;
                        }
                        if (passed) {
                            pos->z = target.z;
                        }
                    }
                    Hu3DModelPosSet(model, pos->x + offset.x, pos->y + offset.y, pos->z + offset.z);
                    Hu3DModelPosSet(light, pos->x, pos->y, pos->z);
                }
                break;
            case 3:
                Hu3DModelAttrChange(light, 4, 4);
                Hu3DModelKill(model);
                if (motion >= 0) {
                    Hu3DModelKill(motion);
                }
                work->state = 4;
                break;
            case 4:
                break;
        }
        HuPrcVSleep();
    } while (work->state != 0);
    Hu3DModelKill(light);
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}

// Process: loads and moves the characters.
void staffScene_CastProc(void) {
    CastModels models;
    CastProcWork *work = HuPrcCurrentGet()->user_data;
    CastData *entry;
    void *data;
    s16 model;
    s32 i;

    for (i = 0; i < 12; i++) {
        entry = &staffScene_CastTbl[staffScene_CastNoTbl[i]];
        data = DataReadTemp(entry->file);
        model = LoadFormBinary(data, 0x6A9);
        Hu3DMotionAttrChange(model, 2, 2);
        Hu3DModelPosSet(model, staffScene_CastPosTbl[i].x, staffScene_CastPosTbl[i].y, staffScene_CastPosTbl[i].z);
        models.y[i] = staffScene_CastPosTbl[i].y;
        if (i == 9) {
            Hu3DModelScaleSet(model, 1.5f, 1.5f, 1.5f);
        }
        FreeTemp(data);
        models.model[i] = model;
        if ((entry->motFile < 0) | (i >= 6)) {
            models.motion[i] = -1;
        } else {
            data = DataReadTemp(entry->motFile);
            models.motion[i] = LoadFormBinary(data, 0x1D);
            FreeTemp(data);
        }
    }
    work->state = 1;
    do {
        if (work->command != 0) {
            switch (work->command) {
                case -1:
                    work->state = 0;
                    break;
                case 2:
                    work->state = 2;
                    break;
                case 3:
                    work->state = 3;
                    break;
            }
            work->command = 0;
        }
        switch (work->state) {
            case 1:
                break;
            case 3:
                for (i = 0; i < 12; i++) {
                    models.y[i] -= 5.0f;
                    Hu3DModelPosSet(models.model[i], staffScene_CastPosTbl[i].x, models.y[i], staffScene_CastPosTbl[i].z);
                }
                break;
            case 2:
                PlaySound(0x96);
                for (i = 0; i < 6; i++) {
                    Hu3DMotionCopy(models.model[i], models.motion[i]);
                }
                work->state = 1;
                break;
        }
        HuPrcVSleep();
    } while (work->state != 0);
    for (i = 0; i < 12; i++) {
        Hu3DModelKill(models.model[i]);
        if (models.motion[i] >= 0) {
            Hu3DModelKill(models.motion[i]);
        }
    }
    work->state = -1;
    while (1) {
        HuPrcVSleep();
    }
}
