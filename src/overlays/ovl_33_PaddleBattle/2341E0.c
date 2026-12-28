// Paddle Battle: one player sits on the right side of a boat, the three others on the left side. All of them paddle by
// turning the stick, and the stronger side steers the boat against the other side's bank. A hit costs that side coins.

#include "common.h"

typedef struct { s16 start; s16 end; } SeRange;
typedef struct { s16 start; s16 end; } SafeRange;
typedef struct { s16 animNo; s16 bank; s16 scale; s16 time; s16 flags; s16 unk_0A; } EffInfo;
typedef struct { f32 x; f32 z; } RockPos;
typedef struct { Vec scale; Vec rot; Vec pos; } MistData;

s16 paddleBattle_VoiceWait = 0;
// Parts of the river where the sound of the rapids plays.
SeRange paddleBattle_RapidRangeTbl[] = { { 280, 380 }, { 650, 760 }, { 1400, 1600 } };
f32 paddleBattle_VolumeRate = 0.0f;
// Never used.
s32 paddleBattle_UnusedTbl[] = { 0, 0, 0 };

// Points of the right bank.
Vec paddleBattle_RiverRightTbl[] = {
    { 912.725f, 0.0f, 5.335f },
    { 1038.345f, 0.0f, -196.63f },
    { 1154.99f, 0.0f, -394.11f },
    { 1213.315f, 0.0f, -609.54f },
    { 1154.99f, 0.0f, -802.53f },
    { 1033.845f, 0.0f, -1000.01f },
    { 782.605f, 0.0f, -1197.49f },
    { 517.91f, 0.0f, -1403.945f },
    { 481.965f, 0.0f, -1601.425f },
    { 517.855f, 0.0f, -1803.39f },
    { 773.625f, 0.0f, -2000.87f },
    { 1024.865f, 0.0f, -2189.37f },
    { 1168.43f, 0.0f, -2404.805f },
    { 1226.75f, 0.0f, -2597.795f },
    { 1280.585f, 0.0f, -2799.76f },
    { 1226.75f, -150.735f, -2997.24f },
    { 1168.425f, -150.735f, -3208.185f },
    { 1029.25f, -150.735f, -3401.175f },
    { 773.525f, -150.735f, -3598.655f },
    { 513.31f, -150.735f, -3800.62f },
    { 257.585f, -150.735f, -4002.585f },
    { 190.26f, -150.735f, -4204.555f },
    { 257.555f, -150.735f, -4402.035f },
    { 517.77f, -150.735f, -4599.51f },
    { 773.475f, -150.735f, -4801.48f },
    { 1024.83f, -150.735f, -4998.96f },
    { 1168.395f, -150.735f, -5200.925f },
    { 1298.5f, -150.735f, -5407.38f },
    { 1356.825f, -150.735f, -5600.37f },
    { 1419.705f, -150.735f, -5793.36f },
    { 1352.405f, -397.47f, -5990.84f },
    { 1298.57f, -397.47f, -6192.81f },
    { 1163.975f, -397.47f, -6403.75f },
    { 1033.87f, -397.47f, -6592.255f },
    { 778.05f, -397.47f, -6803.195f },
    { 508.865f, -397.47f, -7000.675f },
    { 262.11f, -397.47f, -7207.13f },
    { -2.585f, -397.47f, -7400.12f },
    { -74.52f, -397.47f, -7597.6f },
    { 1.75f, -397.47f, -7795.08f },
    { 261.96f, -397.47f, -7997.045f },
    { 513.235f, -397.47f, -8199.015f },
    { 773.445f, -397.47f, -8409.955f },
    { 1029.175f, -397.47f, -8607.435f },
    { 1024.685f, -397.47f, -8800.425f },
    { 773.425f, -397.47f, -9006.88f },
    { 517.695f, -397.47f, -9199.875f },
    { 463.86f, -397.47f, -9406.33f },
    { 522.21f, -397.47f, -9603.805f },
    { 777.935f, -397.47f, -9805.775f },
    { 1024.69f, -397.47f, -10007.74f },
    { 1028.675f, -397.46f, -10591.51f },
    { 878.045f, -397.46f, -11207.97f },
    { 542.23f, -397.46f, -11810.725f },
    { 193.035f, -397.46f, -12084.705f },
    { -252.21f, -397.46f, -12358.69f },
    { -827.345f, -397.46f, -12673.77f },
    { -1087.525f, -397.46f, -12797.06f },
    { -1272.395f, -397.46f, -13002.545f },
    { -1026.815f, -437.01f, -13358.58f },
    { -679.405f, -629.98f, -13609.135f },
    { -162.33f, -1096.7f, -13932.43f },
    { 71.97f, -1259.67f, -14077.915f },
    { 290.315f, -1451.055f, -14243.605f },
    { 464.02f, -1492.13f, -14445.665f },
    { 504.415f, -1492.13f, -14627.52f },
    { 500.375f, -1492.13f, -14817.46f },
    { 496.335f, -1507.225f, -15027.605f },
    { 495.765f, -1492.12f, -15328.37f },
    { 502.64f, -1507.225f, -15718.045f },
    { 495.765f, -1492.12f, -16154.0f },
    { 500.63f, -1507.235f, -16491.36f },
    { 495.765f, -1492.12f, -16845.74f },
    { 493.535f, -1507.225f, -17127.66f },
    { 495.765f, -1492.12f, -17459.385f },
    { 500.12f, -1507.225f, -17805.68f },
    { 495.765f, -1492.12f, -18184.6f },
    { 484.025f, -1507.235f, -18568.81f },
    { 500.05f, -1507.225f, -18867.53f },
    { 508.0f, -1492.12f, -19215.06f },
    { 535.385f, -1492.12f, -19400.0f },
    { 696.275f, -1507.235f, -19574.605f },
    { 898.27f, -1492.12f, -19797.27f },
    { 1220.075f, -1492.12f, -20009.605f }
};

// Points of the left bank.
Vec paddleBattle_RiverLeftTbl[] = {
    { -1181.755f, 0.0f, 9.975f },
    { -1029.11f, 0.0f, -191.81f },
    { -778.34f, 0.0f, -399.05f },
    { -702.02f, 0.0f, -595.38f },
    { -778.34f, 0.0f, -797.165f },
    { -1023.66f, 0.0f, -998.955f },
    { -1159.95f, 0.0f, -1200.74f },
    { -1241.72f, 0.0f, -1397.07f },
    { -1290.785f, 0.0f, -1598.855f },
    { -1241.46f, 0.0f, -1794.315f },
    { -1163.95f, 0.0f, -2001.09f },
    { -1027.38f, 0.0f, -2204.175f },
    { -772.705f, 0.0f, -2399.875f },
    { -510.645f, 0.0f, -2602.955f },
    { -428.22f, 0.0f, -2804.845f },
    { -515.475f, -161.775f, -3012.15f },
    { -766.325f, -161.775f, -3197.63f },
    { -1022.63f, -161.775f, -3404.935f },
    { -1153.505f, -161.775f, -3606.785f },
    { -1289.96f, -161.775f, -3803.18f },
    { -1360.855f, -161.775f, -4005.03f },
    { -1409.93f, -161.775f, -4195.965f },
    { -1360.855f, -161.775f, -4403.27f },
    { -1287.645f, -161.775f, -4591.16f },
    { -1148.765f, -161.775f, -4805.88f },
    { -1028.82f, -161.775f, -5007.97f },
    { -782.62f, -161.775f, -5197.43f },
    { -517.48f, -161.775f, -5399.52f },
    { -252.34f, -161.775f, -5595.29f },
    { -195.525f, -161.775f, -5803.695f },
    { -258.65f, -404.95f, -5999.47f },
    { -504.865f, -404.95f, -6201.56f },
    { -770.0f, -404.95f, -6397.335f },
    { -1035.14f, -404.95f, -6605.74f },
    { -1155.085f, -404.95f, -6807.83f },
    { -1287.655f, -404.95f, -7003.605f },
    { -1413.91f, -404.95f, -7199.375f },
    { -1489.665f, -404.95f, -7395.15f },
    { -1559.105f, -404.95f, -7603.555f },
    { -1470.76f, -404.95f, -7805.645f },
    { -1388.695f, -404.95f, -8014.05f },
    { -1300.315f, -404.95f, -8203.51f },
    { -1155.12f, -404.95f, -8399.28f },
    { -1035.175f, -404.95f, -8607.685f },
    { -896.295f, -404.95f, -8803.46f },
    { -776.35f, -404.95f, -8999.235f },
    { -511.07f, -404.95f, -9201.325f },
    { -460.565f, -404.95f, -9409.73f },
    { -517.38f, -404.95f, -9599.185f },
    { -769.895f, -404.95f, -9801.275f },
    { -1022.55f, -404.95f, -10003.365f },
    { -900.17f, -404.96f, -10686.45f },
    { -981.605f, -404.96f, -11187.675f },
    { -1215.63f, -404.96f, -11632.495f },
    { -1573.525f, -404.96f, -11906.625f },
    { -1994.115f, -404.96f, -12139.655f },
    { -2440.585f, -404.96f, -12401.82f },
    { -2722.325f, -404.96f, -12608.955f },
    { -3049.09f, -404.96f, -13003.815f },
    { -2524.91f, -468.065f, -13489.295f },
    { -2185.115f, -814.98f, -13741.745f },
    { -1919.82f, -1122.5f, -13955.36f },
    { -1699.82f, -1361.68f, -14133.37f },
    { -1482.83f, -1482.58f, -14340.51f },
    { -1295.185f, -1487.13f, -14547.65f },
    { -1091.36f, -1487.15f, -14777.445f },
    { -981.16f, -1495.705f, -14890.72f },
    { -767.63f, -1495.705f, -15097.86f },
    { -499.235f, -1493.615f, -15392.75f },
    { -499.235f, -1493.615f, -15728.29f },
    { -500.695f, -1493.615f, -16093.775f },
    { -500.695f, -1493.615f, -16470.346f },
    { -500.695f, -1493.615f, -16836.875f },
    { -509.86f, -1493.615f, -17148.47f },
    { -509.86f, -1493.615f, -17465.11f },
    { -509.82f, -1493.615f, -17791.97f },
    { -509.82f, -1493.615f, -18200.545f },
    { -509.44f, -1493.615f, -18584.734f },
    { -509.44f, -1493.615f, -18937.676f },
    { -498.725f, -1493.605f, -19208.205f },
    { -539.85f, -1493.605f, -19393.145f },
    { -656.25f, -1493.605f, -19598.63f },
    { -861.655f, -1493.605f, -19797.266f },
    { -1162.915f, -1493.605f, -19989.055f }
};

Vec *paddleBattle_RiverTbl[] = { paddleBattle_RiverRightTbl, paddleBattle_RiverLeftTbl };
s16 paddleBattle_RiverPointNum[] = { 84, 84 };
// Parts of the river where the banks do no harm.
SafeRange paddleBattle_SafeRangeTbl[] = { { 260, 400 }, { 630, 790 }, { 1390, 1600 }, { 1890, 2000 } };
// Directions of the stick for a turn, both ways round.
u8 paddleBattle_StickOrderTbl[2][10] = { { 3, 2, 1, 4, 3, 2, 1, 4, 3, 2 }, { 1, 2, 3, 4, 1, 2, 3, 4, 1, 2 } };

Vec paddleBattle_SeatPosTbl[] = {
    { 70.0f, 50.0f, 0.0f },
    { -70.0f, 50.0f, -120.0f },
    { -70.0f, 50.0f, 0.0f },
    { -70.0f, 50.0f, 120.0f }
};

u16 paddleBattle_PaddleInitNum = 0;
s16 paddleBattle_BankEnemyModel = -1;
s16 paddleBattle_BankEnemySeTbl[] = { 873, 872 };
EffInfo paddleBattle_EffInfoTbl[] = { { 0, 0, 60, 20, 16, 0 }, { 1, 0, 200, 15, 17, 0 } };
// Pictures of a turning coin. With 0x80 the picture is flipped.
u8 paddleBattle_CoinTurnTbl[] = { 0, 1, 2, 3, 130, 129, 0, 0 };
s16 paddleBattle_BoatPointAngle[] = { 40, -40, 180, 0 };

RockPos paddleBattle_RockPosTbl[] = {
    { 70.0f, 7660.0f },
    { 70.0f, 4825.0f },
    { -715.0f, 2285.0f },
    { -200.0f, -1400.0f }
};

MistData paddleBattle_MistTbl[] = {
    { { 1.0f, 1.588f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { -154.1f, -51.855f, -2947.36f } },
    { { 1.0f, 1.588f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 809.295f, -51.855f, -2947.36f } },
    { { 1.0f, 1.588f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 302.0f, -51.855f, -2956.67f } },
    { { 1.0f, 1.588f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 8.455f, -269.645f, -5982.185f } },
    { { 1.0f, 1.588f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 964.78f, -269.645f, -5982.185f } },
    { { 1.0f, 1.588f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 465.83f, -269.645f, -5988.125f } },
    { { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 78.805f, 0.0f } },
    { { 0.483f, 1.0f, 1.0f }, { 0.0f, 19.595f, 0.0f }, { 144.1f, 63.83f, -2123.215f } },
    { { 0.386f, 1.0f, 1.0f }, { 0.0f, -57.64f, 0.0f }, { -124.84f, 63.83f, -2192.445f } },
    { { 0.452f, 1.0f, 1.0f }, { 0.0f, -52.941f, 0.0f }, { -106.2f, -107.33f, -5010.79f } },
    { { 0.506f, 1.0f, 1.0f }, { 0.0f, 31.169f, 0.0f }, { 178.715f, -107.33f, -4970.85f } },
    { { 0.506f, 1.0f, 1.0f }, { 0.0f, 26.241f, 0.0f }, { -613.95f, -326.11f, -7516.535f } },
    { { 0.424f, 1.0f, 1.0f }, { 0.0f, -54.202f, 0.0f }, { -903.12f, -326.11f, -7566.92f } },
    { { 0.424f, 1.0f, 1.0f }, { 0.0f, -44.347f, 0.0f }, { -428.255f, -326.11f, -11257.12f } },
    { { 0.424f, 1.0f, 1.0f }, { 0.0f, 16.043f, 0.0f }, { -143.665f, -326.11f, -11183.44f } }
};

f32 paddleBattle_WaterScroll = 0.0f;
f32 paddleBattle_WaterScrollSlow = 0.0f;

char paddleBattle_WaterObjName[][8] = {
    "mizu00", "mizu01", "mizu02", "mizu03", "mizu04", "mizu05", "mizu06", "mizu07", "mizu08",
    "mizu09", "mizu10", "mizu11", "mizu12", "mizu13", "mizu14", "mizu15", "mizu16", "mizu17",
    "mizu18", "mizu19", "mizu20"
};

Vtx_t paddleBattle_MistVtx[] = {
    { { -400, 100, 0 }, 0, { 0, 0 }, { 0, 0, 0, 255 } },
    { { 400, 100, 0 }, 0, { 8192, 0 }, { 0, 0, 0, 255 } },
    { { 400, -100, 0 }, 0, { 8192, 2048 }, { 0, 0, 0, 255 } },
    { { -400, -100, 0 }, 0, { 0, 2048 }, { 0, 0, 0, 255 } }
};

void paddleBattle_RiverInit(void);
void paddleBattle_ObjInit(void);

// state: 0 = opening, 1 = game, 2 = finish message, 3 = result.
typedef struct { s16 state; s16 unk_02; s16 time; s16 count; } GameWork;
extern s16 paddleBattle_ExitF;
extern s16 paddleBattle_PlayerCoin[];
extern s16 paddleBattle_RiverSeR;
extern s16 paddleBattle_RiverSeL;
extern s16 paddleBattle_RapidSe;
// Played for Minigame Island.
extern s16 paddleBattle_IslandF;
extern GameWork paddleBattle_GameData;
extern u16 paddleBattle_CoinAdd[];
void paddleBattle_CameraInit(void);

extern s16 MgObjNum;
void paddleBattle_GameInit(omObjData *arg0);
// Starts the overlay: sets up the systems and creates the objects.
void paddleBattle_OvlEntry(void) {
    u8 cameraNo;
    s16 i;

    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    paddleBattle_IslandF = _CheckFlag(FLAG_ISLAND) != 0;
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    ScissorSet(cameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 50.0f, 80.0f, 4000.0f);
    Hu3DFogSet(0x3DD, 0x3E8, 0xF0, 0xF8, 0xFF);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x30, 0x30, 0x30);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 0.0f, -100.0f);
    HmfLightDirSet(2, 0.0f, 100.0f, 25.0f);
    paddleBattle_GameData.state = 0;
    paddleBattle_GameData.time = 0;
    paddleBattle_GameData.unk_02 = 0;
    paddleBattle_GameData.count = 0;
    mgPlayStat = 0;
    paddleBattle_RapidSe = -1;
    paddleBattle_RiverSeR = -1;
    paddleBattle_RiverSeL = -1;
    paddleBattle_CameraInit();
    paddleBattle_ExitF = 0;
    mgPlayStat = 1;
    for (i = 0; i < 4; i++) {
        paddleBattle_PlayerCoin[i] = GwPlayer[i].coins;
        paddleBattle_CoinAdd[i] = 0;
    }
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    omAddObj(0x20, 0, 0, -1, paddleBattle_GameInit);
    paddleBattle_RiverInit();
    paddleBattle_ObjInit();
}

void paddleBattle_GameMain(s32 arg0);

void paddleBattle_GameInit(omObjData *obj) {
    obj->func_ptr = paddleBattle_GameMain;
    omSetStatBit(obj, 0xA0);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "ＳＴＡＲＴ"
}

void paddleBattle_KillAll(void);

// Leaves the overlay when the fade is over.
void paddleBattle_ExitWait(s32 obj) {
    if (WipeStatGet() == 0) {
        paddleBattle_KillAll();
        omOvlReturnEx(1);
    }
}

// Returns -1 when the player does not have enough coins.
s16 paddleBattle_PlayerCoinAdd(s16 playerNo, s16 num) {
    playerNo &= 3;
    if (num < 0 && paddleBattle_PlayerCoin[playerNo] + num < 0) {
        return -1;
    }
    paddleBattle_PlayerCoin[playerNo] += num;
    paddleBattle_CoinAdd[playerNo] += num;
    return paddleBattle_PlayerCoin[playerNo];
}

// Number of the player on each seat. The first is the single player.
extern s8 paddleBattle_PlayerOrder[];
// Place on the river from 0 to 2000. In the other file x, y and z are BoatPos, BoatSpeed and BoatSide.
extern Vec paddleBattle_BoatPos;
extern u8 omAllPauseF;
typedef struct { omObjData *obj; char pad_04[0x60]; } PlayerObjWork;
extern PlayerObjWork paddleBattle_PlayerData[];
void paddleBattle_SoundMain(void);

// Runs the phases of the minigame.
void paddleBattle_GameMain(s32 obj) {
    s32 i;
    s32 exitF;
    s32 winF;

    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }
    switch (paddleBattle_GameData.state) {
        case 0:
            switch (paddleBattle_GameData.time) {
                case 2:
                    SetFadeInTypeAndTime(0, 16);
                    break;
                case 8:
                    PlayMusic(0x22);
                    break;
                case 30:
                    GMesCreate(0);
                    break;
                case 82:
                    paddleBattle_GameData.state = 1;
                    paddleBattle_GameData.time = -1;
                    mgPlayStat = 1;
                    paddleBattle_VoiceWait = 0;
                    break;
            }
            break;
        case 1:
            if (paddleBattle_BoatPos.x >= 1980.0f) {
                paddleBattle_GameData.state = 2;
                paddleBattle_GameData.time = -1;
                mgPlayStat = 2;
                GMesCreate(2);
                HuAudSeqFadeOut(0x5A);
            }
            if (++paddleBattle_GameData.count >= 0x7800) {
                paddleBattle_GameData.count -= 0x800;
            }
            break;
        case 2:
            if (GMesStatAllGet() == 2) {
                winF = (s16) paddleBattle_CoinAdd[paddleBattle_PlayerOrder[0]];
                for (i = 1; i < 4; i++) {
                    if ((s16) paddleBattle_CoinAdd[paddleBattle_PlayerOrder[i]] >= winF) {
                        break;
                    }
                }
                if (i >= 4) {
                    if (winF >= 10) {
                        paddleBattle_VoiceWait = 36;
                    }
                    winF = 1;
                } else {
                    winF = 0;
                }
                if (paddleBattle_IslandF == 0) {
                    PlayMusic(winF == 0 ? 0x36 : 0x32);
                }
                for (i = 0; i < 4; i++) {
                    paddleBattle_PlayerData[paddleBattle_PlayerOrder[i]].obj->work[3] = winF;
                    if (i == 0) {
                        winF = 1 - winF;
                        if ((s16) paddleBattle_CoinAdd[paddleBattle_PlayerOrder[i]] >= 0) winF = 0;
                    }
                    GwPlayer[i].coins_mg += paddleBattle_CoinAdd[i];
                }
                paddleBattle_GameData.state = 3;
                paddleBattle_GameData.time = -1;
                mgPlayStat = 3;
            }
            break;
        case 3:
            exitF = 0;
            if (paddleBattle_IslandF != 0) {
                exitF = paddleBattle_GameData.time == 60;
            } else {
                if (paddleBattle_GameData.time == 105) {
                    exitF = 1;
                }
                if (paddleBattle_VoiceWait != 0 && --paddleBattle_VoiceWait == 0) {
                    CharFXPlay(0x451, GwPlayer[paddleBattle_PlayerOrder[0]].character);
                }
            }
            if (exitF != 0) {
                paddleBattle_ExitF = 1;
                InitFadeOut(0, 20);
                HuAudFXAllFadeOut(0x28);
            }
            break;
    }
    if (++paddleBattle_GameData.time >= 0x7800) {
        paddleBattle_GameData.time -= 0x800;
    }
    if (omSysExitReq == 1) {
        paddleBattle_ExitF = 1;
        if (paddleBattle_IslandF == 0) {
            HuAudSeqFadeOut(0x5A);
        }
    }
    if (paddleBattle_ExitF != 0) {
        paddleBattle_ExitWait(obj);
    }
    paddleBattle_SoundMain();
}

f32 paddleBattle_RiverWidthGet(f32 arg0);
void HuAudFXVolSet(s16 channel, s8 vol);

// Volume of the music and of the river, by the place of the boat.
void paddleBattle_SoundMain(void) {
    s32 volume;
    s32 i;
    f32 rate;
    f32 dist;

    if (paddleBattle_GameData.state == 1 && paddleBattle_GameData.time > 30) {
        paddleBattle_VolumeRate += 0.05;
        if (paddleBattle_VolumeRate > 1.0) {
            paddleBattle_VolumeRate = 1.0f;
        }
    } else {
        paddleBattle_VolumeRate -= 0.1;
        if (paddleBattle_VolumeRate < 0.0) {
            paddleBattle_VolumeRate = 0.0f;
        }
    }
    if (paddleBattle_VolumeRate > 0.0) {
        if (paddleBattle_RiverSeL < 0) {
            paddleBattle_RiverSeL = PlaySound(0x365);
            if (paddleBattle_RiverSeL >= 0) {
                HuAudFXVolSet(paddleBattle_RiverSeL, 0);
            }
        }
        if (paddleBattle_RiverSeR < 0) {
            paddleBattle_RiverSeR = PlaySound(0x366);
            if (paddleBattle_RiverSeR >= 0) {
                HuAudFXVolSet(paddleBattle_RiverSeR, 0);
            }
        }
    }
    switch (paddleBattle_GameData.time & 3) {
        case 0:
            rate = paddleBattle_RiverWidthGet(paddleBattle_BoatPos.x);
            dist = (0.35 - (0.5 - paddleBattle_BoatPos.z < 0.0 ? -(0.5 - paddleBattle_BoatPos.z) : 0.5 - paddleBattle_BoatPos.z)) * rate;
            volume = 127.0 - dist / 700.0 * 40.0;
            if (volume < 90) {
                volume = 90;
            } else if (volume > 127) {
                volume = 127;
            }
            volume = volume * paddleBattle_VolumeRate + (1.0 - paddleBattle_VolumeRate) * 127.0;
            HuAudSeqVolSet((s8) volume);
            break;
        case 1:
            volume = paddleBattle_BoatPos.z * 127.0f;
            if (volume > 127) {
                volume = 127;
            } else {
                volume = volume < 0 ? 0 : volume;
            }
            if (paddleBattle_RiverSeR >= 0) {
                HuAudFXVolSet(paddleBattle_RiverSeR, (s32) (volume * paddleBattle_VolumeRate));
            }
            volume = (1.0 - paddleBattle_BoatPos.z) * 127.0;
            if (volume > 127) {
                volume = 127;
            } else {
                volume = volume < 0 ? 0 : volume;
            }
            if (paddleBattle_RiverSeL >= 0) {
                HuAudFXVolSet(paddleBattle_RiverSeL, (s32) (volume * paddleBattle_VolumeRate));
            }
            break;
        case 2:
            rate = 0.0f;
            volume = paddleBattle_BoatPos.x;
            for (i = 0; i < 3; i++) {
                if (paddleBattle_RapidRangeTbl[i].start - 200 < volume && volume < paddleBattle_RapidRangeTbl[i].end + 200) {
                    rate = 1.0f;
                    if (volume <= paddleBattle_RapidRangeTbl[i].start) {
                        rate += (volume - paddleBattle_RapidRangeTbl[i].start) / 198.0;
                    } else if (volume >= paddleBattle_RapidRangeTbl[i].end) {
                        rate = rate - (volume - paddleBattle_RapidRangeTbl[i].end) / 198.0;
                    }
                    break;
                }
            }
            volume = rate * 127.0f;
            if (volume > 0) {
                if (paddleBattle_RapidSe < 0) {
                    paddleBattle_RapidSe = PlaySound(0x367);
                    if (paddleBattle_RapidSe < 0) {
                        break;
                    }
                }
                HuAudFXVolSet(paddleBattle_RapidSe, volume);
            } else {
                if (paddleBattle_RapidSe >= 0) {
                    HuAudFXStop(paddleBattle_RapidSe);
                }
                paddleBattle_RapidSe = -1;
            }
            break;
    }
}

void paddleBattle_RiverKill(void);

void paddleBattle_KillAll(void) {
    paddleBattle_RiverKill();
}

// Set, but never read.
extern s16 paddleBattle_UnusedValue;
// Set, but never read.
extern s16 paddleBattle_UnusedValue2;

void paddleBattle_CameraInit(void) {
    paddleBattle_UnusedValue2 = 0;
    paddleBattle_UnusedValue = 0;
    CZoom = 2000.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 0.0f;
}
