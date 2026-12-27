// Mario Bandstand: the tables of the three songs, the stage, the audience and the result.
#include "common.h"
#include "MarioBandstand.h"

extern s32 marioBandstand_ConductorNotes[];
extern s32 marioBandstand_Song1Ends1[];
extern s32 marioBandstand_Song1Ends2[];
extern s32 marioBandstand_Song1Ends3[];
extern s32 marioBandstand_Song1Ends4[];
extern s32 marioBandstand_SongStarts1;
extern s32 marioBandstand_Song1Starts2;
extern s32 marioBandstand_Song1Starts3;
extern s32 marioBandstand_Song1Starts4;
extern s32 marioBandstand_Song1Notes2[];
extern s32 marioBandstand_Song1Notes3[];
extern s32 marioBandstand_Song1Notes4[];
extern s32 marioBandstand_Song2Ends2[];
extern s32 marioBandstand_Song2Ends3[];
extern s32 marioBandstand_Song2Ends4[];
extern s32 marioBandstand_Song2Starts2;
extern s32 marioBandstand_Song2Starts3;
extern s32 marioBandstand_Song2Starts4;
extern s32 marioBandstand_Song2Notes2[];
extern s32 marioBandstand_Song2Notes3[];
extern s32 marioBandstand_Song2Notes4[];
extern s32 marioBandstand_Song3Ends2[];
extern s32 marioBandstand_Song3Ends3[];
extern s32 marioBandstand_Song3Ends4[];
extern s32 marioBandstand_Song3Starts2;
extern s32 marioBandstand_Song3Starts3;
extern s32 marioBandstand_Song3Starts4;
extern s32 marioBandstand_Song3Notes2[];
extern s32 marioBandstand_Song3Notes3[];
extern s32 marioBandstand_Song3Notes4[];

s32 marioBandstand_AudienceFiles[] = { 0x3A0017, 0x3A0018, 0x3A0019 };
s32 marioBandstand_ThrowFiles[] = { 0x2E0001, 17, 0, 0, 0 };

Vec marioBandstand_PlacePos[] = { // first the conductor
    { 0.0f, 54.5f, 225.0f },
    { 0.0f, 120.0f, -300.0f },
    { -200.0f, 80.0f, -147.0f },
    { 200.0f, 80.0f, -147.0f },
};

s32 marioBandstand_InstrumentFiles[] = { 0x3A000B, 0x3A0002, 0x3A000A, 0x3A0005 };

HelperMotion marioBandstand_HelperMotions[] = {
    { 0x3A000E, 0x3A000F, 0x3A0010 },
    { 0x3A0011, 0x3A0012, 0x3A0013 },
    { 0x3A0014, 0x3A0015, 0x3A0016 },
};

Vec marioBandstand_HelperPos[][2] = {
    {
        { -100.0f, 120.0f, -300.0f },
        { 100.0f, 120.0f, -300.0f },
    },
    {
        { -300.0f, 40.0f, 0.0f },
        { -100.0f, 40.0f, 0.0f },
    },
    {
        { 300.0f, 40.0f, 0.0f },
        { 100.0f, 40.0f, 0.0f },
    },
};

GroupPlace marioBandstand_Places[] = { // the place for each group
    { 0, 0 },
    { 0, 1 },
    { 0, 2 },
    { 0, 3 },
};

ComRate marioBandstand_ComRates[] = { // for each level
    { 2, 16, 32, 112, 96, 16 },
    { 1, 8, 32, 128, 112, 32 },
    { 0, 3, 16, 144, 128, 48 },
    { 0, 3, 16, 160, 144, 64 },
};

s32 D_800FCCEC_MarioBandstand = 0;
s8 marioBandstand_Song1Dirs[] = { 0, 2, 1, 3, 0, 2, 3, 1, 0, 3, 2, 1 };
s8 marioBandstand_Song2Dirs[] = { 0, 1, 2, 3, 0, 3, 2, 1, 0, 2, 1, 3 };
s8 marioBandstand_Song3Dirs[] = { 0, 3, 1, 2, 0, 1, 3, 2, 0, 1, 2, 3 };

s8 marioBandstand_BeatNos[] = { // for the numbers of the marks in the music, -1: no beat
    -1, -1, -1, -1, -1, 0, 1, 2, 3, -1, -1, -1, -1, 4, 5, 6, 7, -1, -1, -1, -1, 8, 9, 10, 11, -1, -1, -1, -1,
    0, 0, 0,
};

s32 marioBandstand_ConductorNotes[] = {
    0x50000, 0x60001, 0x70002, 0x80003, 0xD0004, 0xE0005, 0xF0006, 0x100007, 0x150008, 0x160009, 0x17000A,
    0x18000B,
};

s32 marioBandstand_Song1Ends1[] = { 0x41E0C1E, 0x141E0000 };
s32 marioBandstand_Song1Ends2[] = { 0x41E0F1E, 0x1D1E0000 };
s32 marioBandstand_Song1Ends3[] = { 0x41E0F1E, 0x1C1E0000 };
s32 marioBandstand_Song1Ends4[] = { 0x41E0D1E, 0x181E0000 };
s32 marioBandstand_SongStarts1 = 0x1091100;
s32 marioBandstand_Song1Starts2 = 0x1091700;
s32 marioBandstand_Song1Starts3 = 0x1091700;
s32 marioBandstand_Song1Starts4 = 0x1091300;

SongPart1 marioBandstand_Song1Parts[] = {
    { (s32) &marioBandstand_SongStarts1, marioBandstand_Song1Ends1 },
    { (s32) &marioBandstand_Song1Starts2, marioBandstand_Song1Ends2 },
    { (s32) &marioBandstand_Song1Starts3, marioBandstand_Song1Ends3 },
    { (s32) &marioBandstand_Song1Starts4, marioBandstand_Song1Ends4 },
};

s32 marioBandstand_Song1Notes2[] = {
    0x50397, 0x60399, 0x7039A, 0x8039E, 0x10039F, 0x1103A0, 0x1203A1, 0x1303A2, 0x1403A3, 0x1503A4, 0x1603A5,
    0x1E03A8, 0x1F03A9, 0x2003AA, 0x2103AB, 0x2203AC, 0x2303AD, 0x2403AE,
};

s32 marioBandstand_Song1Notes3[] = {
    0x50382, 0x60383, 0x70384, 0x80386, 0x100387, 0x110388, 0x120389, 0x13038A, 0x14038B, 0x15038C, 0x16038D,
    0x1D038E, 0x1E038F, 0x1F0391, 0x200394, 0x210395, 0x220396,
};

s32 marioBandstand_Song1Notes4[] = {
    0x5036A, 0x6036C, 0x7036E, 0x80370, 0xE0371, 0xF0373, 0x100375, 0x110376, 0x120377, 0x190378, 0x1A0379,
    0x1B037A, 0x1C037D, 0x1D0380, 0x1E0381,
};

NoteList marioBandstand_Song1Notes[] = {
    { marioBandstand_ConductorNotes, 0, 12 },
    { marioBandstand_Song1Notes2, 0, 18 },
    { marioBandstand_Song1Notes3, 0, 17 },
    { marioBandstand_Song1Notes4, 0, 15 },
};

s32 marioBandstand_Song2Ends2[] = { 0x41E0D1E, 0x191E0000 };
s32 marioBandstand_Song2Ends3[] = { 0x41E0D1E, 0x191E0000 };
s32 marioBandstand_Song2Ends4[] = { 0x41E0D1E, 0x191E0000 };
s32 marioBandstand_Song2Starts2 = 0x1091300;
s32 marioBandstand_Song2Starts3 = 0x1091300;
s32 marioBandstand_Song2Starts4 = 0x1091300;

SongPart2 marioBandstand_Song2Parts[] = {
    { (s32) &marioBandstand_SongStarts1, marioBandstand_Song1Ends1 },
    { (s32) &marioBandstand_Song2Starts2, marioBandstand_Song2Ends2 },
    { (s32) &marioBandstand_Song2Starts3, marioBandstand_Song2Ends3 },
    { (s32) &marioBandstand_Song2Starts4, marioBandstand_Song2Ends4 },
};

s32 marioBandstand_Song2Notes2[] = {
    0x503D8, 0x603DA, 0x703DB, 0x803DC, 0xE03DD, 0xF03DE, 0x1003DF, 0x1103E0, 0x1203E1, 0x1A03E2, 0x1B03E3,
    0x1C03E4, 0x1D03E5, 0x1E03E6, 0x1F03E7, 0x2003E8,
};

s32 marioBandstand_Song2Notes3[] = {
    0x503C8, 0x603C9, 0x703CA, 0x803CB, 0xE03CC, 0xF03CD, 0x1003CE, 0x1103CF, 0x1203D0, 0x1A03D1, 0x1B03D2,
    0x1C03D3, 0x1D03D4, 0x1E03D5, 0x1F03D6, 0x2003D7,
};

s32 marioBandstand_Song2Notes4[] = {
    0x503B1, 0x603B3, 0x703B5, 0x803B6, 0xE03B7, 0xF03B8, 0x1003BA, 0x1103BB, 0x1203BC, 0x1A03BD, 0x1B03BF,
    0x1C03C1, 0x1D03C3, 0x1E03C5, 0x1F03C6, 0x2003C7,
};

NoteList marioBandstand_Song2Notes[] = {
    { marioBandstand_ConductorNotes, 0, 12 },
    { marioBandstand_Song2Notes2, 0, 16 },
    { marioBandstand_Song2Notes3, 0, 16 },
    { marioBandstand_Song2Notes4, 0, 16 },
};

s32 D_800FCFC0_MarioBandstand = 0x107191E;
s32 marioBandstand_Song3Ends2[] = { 0x41E0D1E, 0x161E0000 };
s32 marioBandstand_Song3Ends3[] = { 0x61E121E, 0x1E1E0000 };
s32 marioBandstand_Song3Ends4[] = { 0x51E111E, 0x1D1E0000 };
s32 marioBandstand_Song3Starts2 = 0x1091300;
s32 marioBandstand_Song3Starts3 = 0x10D1900;
s32 marioBandstand_Song3Starts4 = 0x10B1900;

SongPart3 marioBandstand_Song3Parts[] = {
    { (s32) &marioBandstand_SongStarts1, marioBandstand_Song1Ends1 },
    { (s32) &marioBandstand_Song3Starts2, marioBandstand_Song3Ends2 },
    { (s32) &marioBandstand_Song3Starts3, marioBandstand_Song3Ends3 },
    { (s32) &marioBandstand_Song3Starts4, marioBandstand_Song3Ends4 },
};

s32 marioBandstand_Song3Notes2[] = {
    0x50409, 0x6040B, 0x7040C, 0x8040D, 0xE040E, 0xF040F, 0x100410, 0x110411, 0x120412, 0x170414, 0x180415,
    0x190418, 0x1A0419,
};

s32 marioBandstand_Song3Notes3[] = {
    0x70000, 0x803FA, 0x903FB, 0xA03FC, 0xB03FD, 0xC03FE, 0x1303FF, 0x140400, 0x150401, 0x160402, 0x170403,
    0x180404, 0x1F0000, 0x200405, 0x210406, 0x220000, 0x230407, 0x240408,
};

s32 marioBandstand_Song3Notes4[] = {
    0x603E9, 0x703EA, 0x803EB, 0x903EC, 0xA03ED, 0x1203EE, 0x1303EF, 0x1403F0, 0x1503F1, 0x1603F2, 0x1703F3,
    0x1803F4, 0x1E03F5, 0x1F03F6, 0x2003F7, 0x2103F8, 0x2203F9,
};

NoteList marioBandstand_Song3Notes[] = {
    { marioBandstand_ConductorNotes, 0, 12 },
    { marioBandstand_Song3Notes2, 0, 13 },
    { marioBandstand_Song3Notes3, 0, 18 },
    { marioBandstand_Song3Notes4, 0, 17 },
};

s32 marioBandstand_PauseWait = 0;

GuidePlace marioBandstand_GuidePos[] = {
    { 56, 28 },
    { 36, 48 },
    { 56, 68 },
    { 76, 48 },
    { 56, 48 },
};

BatonPlace marioBandstand_BatonPos[] = {
    { 56, 26 },
    { 34, 48 },
    { 56, 70 },
    { 78, 48 },
    { 56, 48 },
};

s32 marioBandstand_MarkFiles[] = { 0x3A0024, 0x3A0021, 0x3A0022, 0x3A0023, 0x3A0025 };
s32 marioBandstand_FaceFiles[] = { 0x3A001B, 0x3A001C, 0x3A001D, 0x3A001E, 0x3A001F, 0x3A0020 };

FacePlace marioBandstand_FacePos[] = {
    { 76, 68 },
    { 40, 182 },
    { 40, 199 },
    { 40, 216 },
};

s16 marioBandstand_RowY[] = { 182, 199, 216, 0 };
u16 marioBandstand_RowSprs[] = { 65535, 1, 2, 3 };
u16 marioBandstand_RowAnims[] = { 65535, 1, 2, 3 };
f32 marioBandstand_BatonX = 56.0f;
f32 marioBandstand_BatonY = 48.0f;

u8 marioBandstand_Song3MarkNos[] = { // the marks of the third part of song 3, which has notes without a mark
    0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x00, 0x01, 0x00, 0x02, 0x03,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

// Adds the stage and the things that the audience throws.
void marioBandstand_StageCreate(void) {
    marioBandstand_CurtainRate = 0.0f;
    marioBandstand_CurtainSpeed = -0.01f;
    marioBandstand_ThrowSoundNo = 0;
    marioBandstand_IsLightGrowing = 0;
    marioBandstand_StageObj.obj = omAddObj(4, 0x2A, 0, -1, marioBandstand_StageInit);
    marioBandstand_ThrowObj = omAddObj(8, 0x1C, 0, -1, marioBandstand_ThrowInit);
}

// Sound of a thrown thing that hits, with a random pitch.
void marioBandstand_ThrowSoundPlay(void) {
    s16 soundNo;
    s32 sound;

    if (marioBandstand_SongFlagGet(0x4000) == 0) {
        sound = 0x2E0;
        if (marioBandstand_ThrowSoundNo != 0) {
            sound = 0x2DF;
        }
        marioBandstand_ThrowSoundNo ^= 1;
        soundNo = PlaySound((s16) sound);
        if (soundNo >= 0) {
            sound = marioBandstand_RandNext() & 0x1FF;
            sound -= 0x100;
            HuAudFXPitchSet(soundNo, sound);
        }
    }
}

// Loads the 16 spectators and gives them different seats at random.
s32 marioBandstand_AudienceCreate(omObjData *obj, s32 modelNo) {
    s16 kinds[16];
    s16 rows[16];
    Spectator *seat;
    s32 i;
    u32 random;
    s32 kind;
    s16 no;

    marioBandstand_AudienceStart = modelNo;
    for (i = 0; i < 5; i++) {
        kinds[i] = 0;
        kinds[i + 5] = 1;
        kinds[i + 10] = 2;
    }
    random = marioBandstand_RandNext() & 1;
    kinds[15] = random;
    i = 0x40;
    do {
        i--;
        random = marioBandstand_RandNext();
        kind = random & 0xF;
        random >>= 12;
        random &= 0xF;
        no = kinds[kind];
        kinds[kind] = kinds[random];
        kinds[random] = no;
    } while (i != 0);
    seat = marioBandstand_Audience;
    for (i = 0; i < 16; i++, seat++) {
        kind = kinds[i];
        seat->sprModel = marioBandstand_SprModelAdd(obj, marioBandstand_AudienceFiles[kind], 0x289, 8, modelNo, kind);
        no = obj->model[modelNo];
        seat->model = no;
        if (kind == 2) {
            Hu3DModelScaleSet(no, 3.5f, 3.5f, 3.5f);
        } else {
            Hu3DModelScaleSet(no, 2.5f, 2.5f, 2.5f);
        }
        modelNo++;
        seat->state = 0;
    }
    no = 0;
    do {
        random = marioBandstand_RandNext();
        kind = random & 7;
        random >>= 7;
        random = random % 3;
        for (i = 0; i < no; i++) {
            if ((kinds[i] == kind) && (rows[i] == random)) {
                break;
            }
        }
        if (i >= no) {
            kinds[no] = kind;
            rows[no] = random;
            no++;
        }
    } while (no < 16);
    seat = marioBandstand_Audience;
    for (i = 0; i < 16; seat++, i++) {
        seat->x = (kinds[i] * 140) - 490;
        seat->y = -65;
        seat->z = (rows[i] * 100) + 460;
        Hu3DModelPosSet(seat->model, seat->x, seat->y, seat->z);
    }
    seat->moveX = 0;
    seat->moveY = 0;
    marioBandstand_AudienceEnd = modelNo;
    return modelNo;
}

// Shows the audience.
void marioBandstand_AudienceShow(void) {
    omObjData *obj;
    s32 i;

    obj = marioBandstand_StageObj.obj;
    if (obj != NULL) {
        i = marioBandstand_AudienceStart;
        while (i < marioBandstand_AudienceEnd) {
            Hu3DModelAttrChange(obj->model[i], 4, 0);
            i++;
        }
    }
}

// Hides the audience.
void marioBandstand_AudienceHide(void) {
    omObjData *obj;
    s32 i;

    obj = marioBandstand_StageObj.obj;
    if (obj != NULL) {
        i = marioBandstand_AudienceStart;
        while (i < marioBandstand_AudienceEnd) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
            i++;
        }
    }
}

// Loads the stage, the curtains and the audience.
void marioBandstand_StageInit(omObjData *obj) {
    typedef struct { s16 arm[2][2]; s16 unk_08; s16 unk_0A; s16 unk_0C; } StageModel;
    s32 i;
    s16 model;
    s16 blendModel;

    marioBandstand_IsWinnerCoinOn = 0;
    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = -1;
    }
    obj->model[0] = ModelRead(0x3A0000, 0x299);
    model = ModelRead(0x3A0001, 0x299);
    ((s16 *) marioBandstand_FrontModels)[6] = model;
    obj->model[1] = model;
    Hu3DModelPosSet(model, 0.0f, 580.0f, 360.0f);
    model = ModelRead(0x3A0006, 0x299);
    ((s16 *) marioBandstand_FrontModels)[4] = model;
    obj->model[2] = model;
    Hu3DModelPosSet(model, -600.0f, 0.0f, 380.0f);
    model = Hu3DModelLink(model);
    ((s16 *) marioBandstand_FrontModels)[5] = model;
    obj->model[3] = model;
    Hu3DModelPosSet(model, 600.0f, 0.0f, 380.0f);
    model = ModelRead(0x14000E, 0x699);
    ((s16 *) marioBandstand_FrontModels)[0] = model;
    obj->model[4] = model;
    blendModel = ModelRead(0x14000F, 0x699);
    ((s16 *) marioBandstand_FrontModels)[1] = blendModel;
    obj->model[5] = blendModel;
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelAttrChange(blendModel, 4, 4);
    Hu3DModelVtxBlend(model, blendModel, marioBandstand_CurtainRate);
    Hu3DModelRotSet(model, 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(model, -500.0f, 0.0f, 330.0f);
    model = Hu3DModelLink(((s16 *) marioBandstand_FrontModels)[0]);
    ((s16 *) marioBandstand_FrontModels)[2] = model;
    obj->model[6] = model;
    blendModel = Hu3DModelLink(((s16 *) marioBandstand_FrontModels)[1]);
    ((s16 *) marioBandstand_FrontModels)[3] = blendModel;
    obj->model[7] = blendModel;
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelAttrChange(blendModel, 4, 4);
    Hu3DModelVtxBlend(model, blendModel, marioBandstand_CurtainRate);
    Hu3DModelPosSet(model, 500.0f, 0.0f, 330.0f);
    marioBandstand_ModelNum = marioBandstand_AudienceCreate(obj, 8);
    obj->func_ptr = marioBandstand_StageMain;
}

// Moves the curtains, the audience and the things of the winners.
void marioBandstand_StageMain(omObjData *obj) {
    Spectator *seat;
    f32 rate;
    s32 isMoved;
    s32 i;

    if (marioBandstand_CurtainSpeed != 0.0f) {
        rate = marioBandstand_CurtainRate;
        if (rate > 1.0f) {
            rate = 1.0f;
        } else if (rate < 0.0f) {
            rate = 0.0f;
        }
        Hu3DModelVtxBlend(*(s16 *) &marioBandstand_FrontModels[0], marioBandstand_FrontModels[0].model2, rate);
        Hu3DModelVtxBlend(*(s16 *) &marioBandstand_FrontModels[1], marioBandstand_FrontModels[1].model2, rate);
        marioBandstand_CurtainRate += marioBandstand_CurtainSpeed;
        if (marioBandstand_CurtainRate > 1.04f) {
            marioBandstand_CurtainRate = 1.0f;
            marioBandstand_CurtainSpeed = 0.0f;
        } else if (marioBandstand_CurtainRate < -0.04f) {
            marioBandstand_CurtainRate = 0.0f;
            marioBandstand_CurtainSpeed = 0.0f;
        }
    }
    seat = marioBandstand_Audience;
    for (i = 0; i < 16; i++, seat++) {
        isMoved = 0;
        switch (seat->state) {
        case 1:
        start_a:
            seat->step = 0;
            seat->timer = (marioBandstand_RandNext() & 3) + 1;
            seat->state = 2;
            break;
        case 2:
            seat->timer--;
            switch (seat->step) {
            case 0:
                if (seat->timer == 0) {
                    seat->timer = 4;
                    seat->step = 1;
                }
                break;
            case 1:
                if (seat->timer != 0) {
                    seat->moveY += 3;
                    isMoved++;
                } else {
                    seat->timer = 4;
                    seat->step = 2;
                }
                break;
            case 2:
                if (seat->timer != 0) {
                    seat->moveY -= 3;
                    isMoved++;
                } else {
                    seat->timer = 4;
                    seat->step = 1;
                }
                break;
            }
            break;
        case 3:
        start_b:
            seat->step = 0;
            seat->timer = (marioBandstand_RandNext() & 7) + 1;
            seat->state = 4;
            break;
        case 4:
            seat->timer--;
            switch (seat->step) {
            case 0:
                if (seat->timer == 0) {
                    seat->timer = 5;
                    seat->step = 1;
                }
                break;
            case 1:
                if (seat->timer != 0) {
                    seat->moveX++;
                    isMoved++;
                } else {
                    seat->timer = 10;
                    seat->step = 2;
                }
                break;
            case 2:
                if (seat->timer != 0) {
                    seat->moveX--;
                    isMoved++;
                } else {
                    seat->timer = 10;
                    seat->step = 1;
                }
                break;
            }
            break;
        case 5:
            if ((seat->moveX != 0) || (seat->moveY != 0)) {
                if (seat->moveX < 0) {
                    seat->moveX++;
                } else if (seat->moveX > 0) {
                    seat->moveX--;
                }
                if (seat->moveY < 0) {
                    seat->moveY++;
                } else if (seat->moveY > 0) {
                    seat->moveY--;
                }
                isMoved++;
            } else {
                seat->state = 0;
            }
            break;
        case 6:
            if (rand8() & 1) {
                goto start_a;
            }
            goto start_b;
        }
        if (isMoved != 0) {
            Hu3DModelPosSet(*(s16 *) seat, seat->x + seat->moveX, seat->y + seat->moveY, seat->z);
        }
    }
    ((void (*)(omObjData *)) marioBandstand_WinnerCoinMain)(obj);
    ((void (*)(omObjData *)) marioBandstand_WinnerLightMain)(obj);
}

// Sets what the audience does: 1 jumps, 3 sways, 5 goes back to the seat, 6 one of the first two.
void marioBandstand_AudienceStateSet(s32 state) {
    Spectator *seat;
    s32 i;

    seat = marioBandstand_Audience;
    for (i = 0; i < 0x10; i++, seat++) {
        seat->state = state;
    }
    if (state == 6) {
        for (i = (marioBandstand_RandNext() & 3) + 3; i != 0; i--) {
            marioBandstand_ThrowStart(0.0f, 0.0f, 0.0f, 1);
        }
    }
}

// Changes the stage: 0 closes the curtain, 1 opens it, 2 hides the things in front, 3 shows them, 4 hides the audience, from 100 on the state of the
// audience.
void marioBandstand_StageSet(s32 kind) {
    s32 i;

    switch (kind) {
    case 0:
        marioBandstand_CurtainSpeed = -0.01f;
        break;
    case 1:
        marioBandstand_CurtainSpeed = 0.01f;
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrChange(marioBandstand_FrontModels[i].model, 4, 4);
        }
        Hu3DModelAttrChange(marioBandstand_FrontModel6, 4, 4);
        marioBandstand_AudienceHide();
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrChange(marioBandstand_FrontModels[i].model, 4, 0);
        }
        Hu3DModelAttrChange(marioBandstand_FrontModel6, 4, 0);
        marioBandstand_AudienceShow();
        break;
    case 4:
        marioBandstand_AudienceHide();
        break;
    }
    if (kind >= 0x64) {
        marioBandstand_AudienceStateSet(kind - 0x64);
    }
}

// Finds the players with the fewest mistakes and gives them the coins. There are none if all four are equally bad.
s32 marioBandstand_ResultSet(void) {
    omObjData *obj;
    f32 total;
    f32 min;
    f32 score;
    s32 *work;
    s32 value;
    s32 num;
    s32 i;

    total = 0.0f;
    num = 0;
    min = 32767.0f;
    for (i = 0; i < 4; i++) {
        obj = marioBandstand_PlayerObjs[i];
        work = obj->data;
        work = (s32 *) work[0x39];
        value = obj->work[0];
        score = 2.0f * ((f32) work[1] / marioBandstand_NoteNums[value]) + 0.5f;
        value = score;
        score = value;
        total += score;
        if (score < min) {
            min = score;
            marioBandstand_WinnerNos[0] = i;
            num = 1;
        } else if (min == score) {
            marioBandstand_WinnerNos[num] = i;
            num++;
        }
    }
    min /= 2.0f;
    total /= 2.0f;
    for (i = num; i < 4; i++) {
        marioBandstand_WinnerNos[i] = -1;
    }
    if (num == 4 && min >= 10.0f) {
        for (i = 0; i < 4; i++) {
            marioBandstand_WinnerNos[i] = -1;
        }
        num = 0;
    }
    marioBandstand_WinnerNum = num;
    for (i = 0; i < num; i++) {
        obj = marioBandstand_PlayerObjs[marioBandstand_WinnerNos[i]];
        work = obj->data;
        GwPlayer[((s8 *) work)[0x58]].coins_mg += 10;
    }
    return total;
}

// Lets the light under the winners grow.
void marioBandstand_WinnerLightMain(void) {
    f32 scale;
    s32 i;

    if (marioBandstand_IsLightGrowing != 0) {
        marioBandstand_LightScale += 0.065;
        if (marioBandstand_LightScale > 1.0f) {
            marioBandstand_IsLightGrowing = 0;
            return;
        }
        scale = marioBandstand_LightScale * 0.8f;
        for (i = 0; i < 4; i++) {
            if (marioBandstand_WinnerLights[i] >= 0) {
                Hu3DModelScaleSet(marioBandstand_WinnerLights[i], marioBandstand_LightScale, 0.6f, marioBandstand_LightScale);
                Hu3DModelScaleSet(marioBandstand_WinnerLights2[i], scale, 0.6f, scale);
            }
        }
    }
}

// Makes the light under the winners yellow.
void marioBandstand_WinnerLightColorSet(s16 modelId) {
    HmfData *obj;
    u8 *material;
    u8 *data;
    u8 *tex;
    s32 i;
    s32 num;
    s32 color;
    u32 alpha;

    obj = HmfModelData[modelId].hmf;
    num = obj->matNum;
    for (i = 0; i < num; i++) {
        material = (u8 *) obj->materials + i * 0xE;
        material[1] = 0xFB;
        material[5] = 0xFB;
        material[2] = 0xFF;
        material[6] = 0xFF;
        material[3] = 0x8E;
        material[7] = 0x8E;
        material[0xD] = 0xFF;
    }
    tex = ((u8 *(*)()) HuTexSearchByName)(obj, "18mt000_IA44");
    if (tex != NULL) {
        num = tex[0x1A] * tex[0x1B];
        data = *(u8 **) &tex[0x24];
        if ((*(s32 *) &tex[0x18] & 0xFFFF0000) == 0x03010000) {
            for (i = 0; i < num; i++, data++) {
                color = *data & 0xF0;
                alpha = (*data & 0xF) * 2;
                if (alpha >= 0x10) {
                    alpha = 0xF;
                }
                *data = alpha | color;
            }
        }
    }
}
