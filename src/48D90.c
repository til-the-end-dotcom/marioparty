// The guide with a message window, the roulette of the Bowser space, and the background picture of a board with its camera.
// Mario Party 2: the MBGuide, MBRoulette, MBBack and MBCamera functions.

#include "PR/os.h"
#include "engine/mallocblock.h"
#include "engine/data.h"
#include "engine/process.h"
#include "game/sprite.h"
#include "game/board.h"
#include "48D90.h"

// A tile of the background picture that is in memory
typedef struct MBBackTile {
    /* 0x00 */ u16 useF; // it is in the picture of this frame
    /* 0x02 */ s16 tileNo; // -1 = free
    /* 0x04 */ void* data; // the pixels
    /* 0x08 */ HuArchive* archive; // the packed data while the tile is being read
    /* 0x0C */ s32 size; // size of the packed data
    /* 0x10 */ u8* romAddr;
} MBBackTile; //sizeof 0x14

// How a background picture is cut, and the camera that fits it
typedef struct MBBackHeader {
    /* 0x00 */ s32 tileW;
    /* 0x04 */ s32 tileH;
    /* 0x08 */ s32 tileNumX;
    /* 0x0C */ s32 tileNumY;
    /* 0x10 */ f32 fov;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 posX, posY, posZ; // of the camera
    /* 0x24 */ f32 atX, atY, atZ;
    /* 0x30 */ f32 upX, upY, upZ;
} MBBackHeader; //sizeof 0x3C

// Start of the file with a background picture
typedef struct MBBackFileHead {
    /* 0x00 */ s32 ofsNum; // number of offsets that follow; the first one is the MBBackHeader, the others are the tiles
    /* 0x04 */ char pad_04[0x0C];
} MBBackFileHead; //sizeof 0x10

// Work memory of the decoder for the tiles
typedef struct MBBackHvqWork {
    /* 0x00 */ char data[0x2C0];
} MBBackHvqWork; //sizeof 0x2C0

extern MBBackHvqWork* mbBackHvqWork;

extern s32 mbBackFileNum;

extern u8* mbBackFileAddr; // bytestream

extern Addr* mbBackRomAddr;
extern s16 mbBackDirtyF;
extern s16 mbBackTileX;
extern s16 mbBackTileY;
extern s16 mbBackImageHalfW;
extern s16 mbBackImageHalfH;
extern s32 mbBackNo;
extern f32 mbCameraSpeed;
extern MBBackTile mbBackTiles[40];
void sMBGuideCameraSet();
extern MBBackTile *mbBackTileGrid[6][6]; // the tiles that are in the picture

extern OSMesgQueue mbBackDmaQueue;
extern OSMesg mbBackDmaMesg;
extern OSThread mbBackDmaThread;
extern OSThread mbBackDecodeThread;
extern s32 mbBackThreadPri;
extern OSMesgQueue mbBackDecodeQueue;
extern OSMesg mbBackDecodeMesg;
extern OSMesgQueue mbBackDoneQueue;
extern OSMesg mbBackDoneMesg;
extern OSMesgQueue mbBackSyncQueue;
extern OSMesg mbBackSyncMesg;

extern Process *mbBackCameraProc;
extern f32 mbCameraScrollDiv;
extern f32 mbCameraScale;
extern Vec2f mbBackScreenCenter;
extern Vec2f mbBackScrollPos; // offset coordinates?
extern Vec3f mbBackCameraPos;
extern Vec3f mbBackCameraAt;
extern Vec3f mbBackCameraUp;
extern Vec3f mbBackViewportScale;

void Hu3DLayerHookSet(s16 slot, void *func);
void MBBackDecodeStart(void);
void sMBBackScaleInit(void);
void MBBackTPLvlSet(s32);
void sMBBackDraw(Gfx **dl, s32 arg1, u8 camIndex);
void sMBBackTilePosSet(s16 x, s16 y);
extern void hvqMpsDecode1(void* code, u16* outbuf, u32 outbufWidth, u16* workbuf);
extern void hvqMpsInit1(void);

#define ROULETTE_MODE work[0]

extern omObjData *MBRouletteObj;

void sMBRoulettePointerCreate(void);
extern s16 MBRoulettePointerGroup;
extern s16 MBRoulettePointerAnim;


void MBRouletteInit(void);
extern s16 MBRoulettePanels[5][5];
extern s16 MBRouletteFlameGroup[2];
extern s16 MBRouletteFlameAnim;
extern s16 MBRouletteTitleAnim;
extern s16 MBRouletteTitleGroup;
extern s16 MBRouletteFrameAnim;
extern s16 MBRouletteFrameGroup;
extern s32 MBRouletteResultNo;

void MBRouletteKill(void);
void MBRoulettePointerKill(void);

void MBRouletteSpritesCreate(void);

void MBRouletteTickSoundPlay(void);
extern u32 nnRetraceCount;

extern Vec3f mbGuideCameraPos;
extern Vec3f mbGuideCameraAt;
extern Vec3f mbGuideCameraUp;
extern Vec3f mbGuideViewportScale;
extern Vec3f mbGuideViewportTrans;

typedef struct MBRouletteCurve {
    s8 time;
    s8 x;
} MBRouletteCurve;
extern s32 MBRouletteEventNo;
extern u8 MBRouletteItems[];

enum {
    BACK_DRAW = 0x1,
    BACK_SCROLL = 0x2, // the view still moves
    BACK_DECODE = 0x4, // the threads run
    BACK_INVERT = 0x8,
    BACK_FLIP = 0x10
};

#define BACK_TILE_H 48

#define BACK_TILE_W 64

#define BACK_GRID_NUM 6 // tiles that cover the view in each direction

void sMBBackTileDraw(Gfx **dl, u16 *data, s16 x, s16 y);

void HuWinDispOn(s16 id);

// Mario Party 2: MBGuideCameraCreate

extern s16 mbGuideOfsX;
extern s16 mbGuideOfsY;
void MBBackDecodeStop(void);
void MBCameraClose(void);
void sMBBackCameraProc(void);

s8 MBRouletteLastItem = -1;

Unk_800C4F14 MBRoulettePanelPosTbl[] = {
    { 352, 80, 200, 20 },
    { 352, 100, 200, 20 },
    { 352, 120, 200, 20 },
    { 352, 140, 200, 20 },
    { 352, 160, 200, 20 }
};

u8 MBRoulettePointerY = 94;
MBRouletteCurve MBRoulettePointerMoveTbl[] = { { 1, 0 }, { 9, 15 }, { 11, 8 }, { 13, 0 } };
u8 MBRouletteItemTbl[] = { 0, 1, 2, 3, 4, 5, 6, 0, 1, 2, 3, 4, 5, 6, 0, 1, 3, 4, 5, 6, 0, 1, 3, 4, 5, 6 };
u8 MBRouletteItemRareTbl[] = { 7, 8, 9 };
u32 MBRouletteTickSoundFrame = 0;
s32 D_800C4F6C = 0; // Unused in the game.
s32 *mbBackFileOfsTbl = NULL;
s32 *mbBackTileOfsTbl = NULL;
MBBackHeader *mbBackHeader = NULL;
u8 mbBackFadeAlpha = 255;

Gfx mbBackInitDL[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetPrimColor(0, 0, 0xFF, 0xFF, 0xFF, 0xFF),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPEndDisplayList()
};

// Set up the camera that draws the guide.
void sMBGuideCameraSet() {
    Hu3DCamSetPerspective(1, 40.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &mbGuideCameraPos, &mbGuideCameraAt, &mbGuideCameraUp);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &mbGuideViewportScale, &mbGuideViewportTrans);
}

// Keeps the camera of the guide set.
static void sMBGuideCameraProc(void) {
    while (1) {
        sMBGuideCameraSet();
        HuPrcVSleep();       
    }
}

// Make the guide model on its own camera, with a message window beside it.
MBGuide* MBGuideCreate(s16* ptr) {
    Process* process;
    MBGuide* guide;

    guide = MallocTemp(sizeof(MBGuide));
    if (guide != NULL) {
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            guide->obj = MBModelCreate(0x5D, ptr);
            HuVecCopyXYZ(&guide->obj->xScale, 0.5f, 0.5f, 0.5f);
            mbGuideOfsX = 0;
            mbGuideOfsY = 0;
        } else {
            guide->obj = MBModelCreate(0x88, NULL);
            HuVecCopyXYZ(&guide->obj->xScale, 0.3f, 0.3f, 0.3f);
            mbGuideOfsX = 0xA;
            mbGuideOfsY = -0xA;
        }
        
        Hu3DModelCameraSet(*guide->obj->omObj1->model, 2);
        process = omAddPrcObj(sMBGuideCameraProc, 0x4000U, 0, 0);
        guide->process = process;
        process->user_data = guide;
        guide->y = 0x69;
        
        mbGuideCameraPos.x = 0;
        mbGuideCameraPos.y = 0;
        mbGuideCameraPos.z = 600.0f;
        
        mbGuideCameraAt.x = 0;
        mbGuideCameraAt.y = 0;
        mbGuideCameraAt.z = 0;
        
        mbGuideCameraUp.x = 0;
        mbGuideCameraUp.y = 1.0f;
        mbGuideCameraUp.z = 0;
        
        mbGuideViewportScale.x = 1280.0f;
        mbGuideViewportScale.y = 960.0f;
        mbGuideViewportScale.z = 511.0f;
        
        mbGuideViewportTrans.x = (-100.0f - mbGuideOfsX) * 4.0f + 640.0f;
        mbGuideViewportTrans.y = (guide->y + mbGuideOfsY) * 4.0f + 480.0f;
        mbGuideViewportTrans.z = 511.5f;
        
        sMBGuideCameraSet();
        guide->winId = HuWinStyledCreate(0x4B, guide->y + 0x5A, 3);
        HuWinMesSpeedSet(guide->winId, 0);
    }
    return guide;
}

// Delete the guide's model, process and message window.
void MBGuideKill(MBGuide* guide) {
    if (guide != NULL) {
        MBModelKill(guide->obj);
        EndProcess(guide->process);
        HuWinStyledKill(guide->winId);
        FreeTemp(guide);
    }
}

// Move the guide and its window to this height on the screen.
void MBGuidePosSet(MBGuide *guide, s16 winY) {
    guide->y = winY;
    mbGuideViewportTrans.y = (winY + mbGuideOfsY) * 4.0f + 480.0f;
    HuWinPosSet(guide->winId, 75, guide->y + 90);
}

// Sound of the roulette of the board
void MBRouletteTickSoundPlay(void) {
    if (nnRetraceCount >= (MBRouletteTickSoundFrame + 4)) {
        PlaySound(0x3D);
        MBRouletteTickSoundFrame = nnRetraceCount;
    }
}

// The roulette comes in, runs until A is pressed and shows the result.
// Mario Party 2: koopaEvent_RouletteMain
void MBRouletteMain(omObjData *obj) {
    s16 *panel;
    s32 i;
    s32 result;

    switch (obj->work[0]) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < 5; i++) {
                panel = MBRoulettePanels[i];
                HuWinPosSet(panel[0], (s16)(panel[1] + panel[3] / 2 - (s32)obj->trans.y), panel[2] + panel[4] / 2);
            }
            if (MBRouletteFrameGroup != -1) {
                SprPosSet(MBRouletteFrameGroup, 0, MBRoulettePanels[0][1] - (s32)obj->trans.y + 100, MBRoulettePanels[0][2] + 50);
            }
            if (MBRouletteTitleGroup != -1) {
                SprPosSet(MBRouletteTitleGroup, 0, MBRoulettePanels[0][1] - (s32)obj->trans.y + 100, MBRoulettePanels[0][2] - 30);
            }
            for (i = 0; i < 2; i++) {
                if (MBRouletteFlameGroup[i] != -1) {
                    SprPosSet(MBRouletteFlameGroup[i], 0, MBRoulettePanels[0][1] - (s32)obj->trans.y + i * 200, MBRoulettePanels[0][2] - 40);
                }
            }
            if (obj->trans.y >= 288.0f) {
                MBRouletteTickSoundPlay();
                HuWinDispOn(MBRouletteWin);
                obj->work[0] = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->work[1] = 0;
                obj->work[2] = rand8() % 5;
                obj->work[3] = 0;
                obj->trans.z = 0.0f;
                i = rand8();
                if (i < 77) {
                    obj->rot.y = 0.0f;
                } else if (i < 115) {
                    obj->rot.y = 1.0f;
                } else if (i < 161) {
                    obj->rot.y = 2.0f;
                } else if (i < 187) {
                    obj->rot.y = 3.0f;
                } else if (i < 200) {
                    obj->rot.y = 4.0f;
                } else if (i < 226) {
                    obj->rot.y = -1.0f;
                } else if (i < 243) {
                    obj->rot.y = -2.0f;
                } else {
                    obj->rot.y = -3.0f;
                }
                i = rand8() & 8;
                if (i < 154) {
                    obj->mdlcnt = 20;
                } else if (i < 231) {
                    obj->mdlcnt = 14;
                } else {
                    obj->mdlcnt = 8;
                }
                obj->mtncnt = 0;
                i = obj->work[2] + (s32)obj->rot.y;
                if (i < 0) {
                    i += 5;
                }
                if (MBRouletteItems[i % 5] >= 7) {
                    if (obj->rot.y == 4.0f) {
                        obj->rot.y = 3.0f;
                    } else {
                        obj->rot.y += 1.0f;
                    }
                }
                sMBRoulettePointerCreate();
            }
            break;
        case 1:
            if (GwPlayer[MBRoulettePlayer].flags & 1) {
                obj->trans.z = 1.0f;
            } else if (ContBtnTrg[GwPlayer[MBRoulettePlayer].port] & 0x8000) {
                obj->trans.z = 1.0f;
            }
            if (obj->mtncnt != 0) {
                obj->scale.x = obj->mdlcnt / 100.0f;
            }
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->work[3] != 0 && obj->scale.x <= 0.08f) {
                    obj->work[3]--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->work[1]++;
                    obj->work[1] %= 5;
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80) {
                        obj->work[1] = 4;
                    }
                }
                MBRouletteTickSoundPlay();
            }
            for (i = 0; i < 5; i++) {
                panel = MBRoulettePanels[i];
                if (i == obj->work[1]) {
                    HuWinBGColSet(panel[0], 0, 200, 0);
                    HuWinBGTPLvlSet(panel[0], 0x100);
                    HuWinPriSet(panel[0], 9000);
                } else {
                    HuWinBGColSet(panel[0], 64, 64, 128);
                    HuWinBGTPLvlSet(panel[0], 0);
                    HuWinPriSet(panel[0], 10000);
                }
            }
            if (obj->work[1] == obj->work[2] || obj->scale.x < 1.0f) {
                if (obj->trans.z != 0.0f && obj->mtncnt == 0) {
                    obj->scale.x -= 0.02;
                }
            }
            if (obj->scale.x <= 0.08f || obj->mtncnt != 0) {
                if (obj->mtncnt == 0) {
                    obj->scale.x = 0.08f;
                }
                if (obj->work[1] == obj->work[2] && obj->work[3] == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    if ((obj->rot.y > 0.0f) ? (obj->rot.y <= 0.5f) : (0.0f - obj->rot.y <= 0.5f)) {
                        PlaySound(0x3E);
                        obj->work[0] = 2;
                        obj->work[3] = 60;
                        HuWinAttrChange(MBRoulettePanels[obj->work[1]][0], 0, 4);
                        LoadStringIntoWindow(MBRoulettePanels[obj->work[1]][0], MBRouletteItems[obj->work[1]] +0xBC, -2, 4);
                        HuWinMesColSet(MBRoulettePanels[obj->work[1]][0], 1);
                        HuWinMesPalFirstSet(MBRoulettePanels[obj->work[1]][0], 160, 160, 160);
                        HuWinBGColSet(MBRoulettePanels[obj->work[1]][0], 254, 255, 208);
                        HuWinMesSpeedSet(MBRoulettePanels[obj->work[1]][0], 0);
                    } else {
                        obj->mtncnt = 1;
                        if (obj->rot.y >= 0.5f) {
                            obj->rot.y -= 1.0f;
                            obj->work[2]++;
                            obj->work[2] %= 5;
                        } else {
                            obj->rot.y += 1.0f;
                            obj->scale.y = 1.0f;
                            obj->work[2]--;
                            if (obj->work[2] >= 0x80) {
                                obj->work[2] = 4;
                            }
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->work[3] == 0) {
                obj->work[0] = 4;
                MBRoulettePointerKill();
            } else {
                obj->work[3]--;
                obj->rot.z += 1.0f;
                if (obj->rot.z >= 13.0f) {
                    obj->rot.z -= 13.0f;
                }
            }
            break;
        case 3:
            break;
        case 4:
            obj->trans.y -= 32.0f;
            for (i = 0; i < 5; i++) {
                panel = MBRoulettePanels[i];
                HuWinPosSet(panel[0], (s16)(panel[1] + panel[3] / 2 - (s32)obj->trans.y), panel[2] + panel[4] / 2);
            }
            if (MBRouletteFrameGroup != -1) {
                SprPosSet(MBRouletteFrameGroup, 0, MBRoulettePanels[0][1] - (s32)obj->trans.y + 100, MBRoulettePanels[0][2] + 50);
            }
            if (MBRouletteTitleGroup != -1) {
                SprPosSet(MBRouletteTitleGroup, 0, MBRoulettePanels[0][1] - (s32)obj->trans.y + 100, MBRoulettePanels[0][2] - 30);
            }
            for (i = 0; i < 2; i++) {
                if (MBRouletteFlameGroup[i] != -1) {
                    SprPosSet(MBRouletteFlameGroup[i], 0, MBRoulettePanels[0][1] - (s32)obj->trans.y + i * 200, MBRoulettePanels[0][2] - 40);
                }
            }
            if (obj->trans.y <= 0.0f) {
                result = MBRouletteItems[obj->work[2]];
                MBRouletteResultNo = result;
                MBRouletteEventNo = result;
                MBRouletteLastItem = result;
                if (MBRouletteLastItem == 0 || MBRouletteLastItem == 3) {
                    MBRouletteLastItem = -1;
                }
                MBRouletteKill();
            }
            break;
    }
    if (MBRoulettePointerGroup != -1) {
        for (i = 0; !(obj->rot.z < (&MBRoulettePointerMoveTbl[i])->time); i++) {
        }
        SprPosSet(MBRoulettePointerGroup, 0, MBRoulettePointerMoveTbl[i].x + 50, MBRoulettePointerY + obj->work[1] * 20);
    }
}

// The result of the roulette, -1 while it still runs.
s32 MBRouletteResultGet(void) {
    return MBRouletteResultNo;
}

// The event the roulette chose.
s32 MBRouletteEventGet(void) {
    return MBRouletteEventNo;
}

// What the roulette does now, -1 if there is none.
s32 MBRouletteModeGet(void) {
    if (MBRouletteObj == NULL) {
        return -1;
    }
    return MBRouletteObj->ROULETTE_MODE;
}

// Clears the windows of the roulette.
// Mario Party 2: koopaEvent_RouletteInit
void MBRouletteInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(MBRoulettePanels); i++) {
        MBRoulettePanels[i][0] = -1;
    }

    MBRouletteObj = NULL;

    for (i = 0; i < ARRAY_COUNT(MBRouletteFlameGroup); i++) {
        MBRouletteFlameGroup[i] = -1;
    }

    MBRouletteFlameAnim = -1;
    MBRouletteTitleAnim = -1;
    MBRouletteTitleGroup = -1;
    MBRouletteFrameAnim = -1;
    MBRouletteFrameGroup = -1;
    MBRoulettePointerAnim = -1;
    MBRoulettePointerGroup = -1;
    MBRouletteResultNo = -1;
    MBRouletteWin = -1;
}

// Kills the sprite of the roulette
void MBRoulettePointerKill(void) {
    if (MBRoulettePointerGroup != -1) {
        SprKill(MBRoulettePointerGroup);
        MBRoulettePointerGroup = -1;
    }
    if (MBRoulettePointerAnim != -1) {
        SprAnimKill(MBRoulettePointerAnim);
        MBRoulettePointerAnim = -1;
    }
}

// Removes the roulette.
// Mario Party 2: koopaEvent_RouletteKill
void MBRouletteKill(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(MBRoulettePanels); i++) {
        s16 *temp = MBRoulettePanels[i];
        if (temp[0] != -1) {
            HuWinKill(temp[0]);
            temp[0] = -1;
        }
    }

    if (MBRouletteWin != -1) {
        HuWinKill(MBRouletteWin);
        MBRouletteWin = -1;
    }

    if (MBRouletteObj != NULL) {
        omDelObj(MBRouletteObj);
        MBRouletteObj = NULL;
    }

    if (MBRouletteFrameGroup != -1) {
        SprKill(MBRouletteFrameGroup);
        MBRouletteFrameGroup = -1;
    }

    if (MBRouletteFrameAnim != -1) {
        SprAnimKill(MBRouletteFrameAnim);
        MBRouletteFrameAnim = -1;
    }

    if (MBRouletteTitleGroup != -1) {
        SprKill(MBRouletteTitleGroup);
        MBRouletteTitleGroup = -1;
    }

    if (MBRouletteTitleAnim != -1) {
        SprAnimKill(MBRouletteTitleAnim);
        MBRouletteTitleAnim = -1;
    }

    for (i = 0; i < ARRAY_COUNT(MBRouletteFlameGroup); i++) {
        if (MBRouletteFlameGroup[i] != -1) {
            SprKill(MBRouletteFlameGroup[i]);
            MBRouletteFlameGroup[i] = -1;
        }
    }

    if (MBRouletteFlameAnim != -1) {
        SprAnimKill(MBRouletteFlameAnim);
        MBRouletteFlameAnim = -1;
    }

    MBRoulettePointerKill();
}

// Creates the frame, the title and the flames.
// Mario Party 2: koopaEvent_SpritesCreate
void MBRouletteSpritesCreate(void) {
    void *data;
    s32 i;

    if (MBRouletteFrameGroup == -1) {
        MBRouletteFrameGroup = SprCreate(1, 5);
        data = DataRead(0xA0023);
        MBRouletteFrameAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(MBRouletteFrameGroup, 0, MBRouletteFrameAnim, 0);
        SprPrioSet(MBRouletteFrameGroup, 0, 0x4770);
        SprAttrSet(MBRouletteFrameGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(MBRouletteFrameGroup, 0, MBRoulettePanels[0][1] + 100, MBRoulettePanels[0][2] + 50);
        HuSprColorSet(MBRouletteFrameGroup, 0, 0, 0, 0);
        MBRouletteTitleGroup = SprCreate(1, 5);
        data = DataRead(0xA0026);
        MBRouletteTitleAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(MBRouletteTitleGroup, 0, MBRouletteTitleAnim, 0);
        SprPrioSet(MBRouletteTitleGroup, 0, 0x4770);
        SprAttrSet(MBRouletteTitleGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(MBRouletteTitleGroup, 0, MBRoulettePanels[0][1] + 100, MBRoulettePanels[0][2] - 30);
        data = DataRead(0xA0162);
        MBRouletteFlameAnim = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < 2; i++) {
            MBRouletteFlameGroup[i] = SprCreate(1, 5);
            SprAnimSet(MBRouletteFlameGroup[i], 0, MBRouletteFlameAnim, 1);
            SprPrioSet(MBRouletteFlameGroup[i], 0, 0x4770);
            SprAttrSet(MBRouletteFlameGroup[i], 0, HUSPR_ATTR_XLU);
            SprPosSet(MBRouletteFlameGroup[i], 0, MBRoulettePanels[0][1] + i * 200, MBRoulettePanels[0][2] - 40);
            HuSprColorSet(MBRouletteFlameGroup[i], 0, 0xFF, 0, 0);
        }
    }
}

// Make the pointer of the roulette.
void sMBRoulettePointerCreate(void) {
    void *data;

    if (MBRoulettePointerGroup == -1) {
        MBRoulettePointerGroup = SprCreate(1, 5);
        data = DataRead(0xA0027);
        MBRoulettePointerAnim = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(MBRoulettePointerGroup, 0, MBRoulettePointerAnim, 0);
        SprPrioSet(MBRoulettePointerGroup, 0, 0x100);
        SprAttrSet(MBRoulettePointerGroup, 0, HUSPR_ATTR_XLU);
        SprPosSet(MBRoulettePointerGroup, 0, 0x32, MBRoulettePointerY);
    }
}

void HuWinDispOff(s16 arg0);

// Make the roulette of the Bowser space with five random events. Events that cost more coins than the players have are left out.
void MBRouletteCreate(s32 playerNo) {
    s16 *panel;
    s32 a;
    s32 b;
    omObjData *obj;
    s32 i;
    s32 j;
    Unk_800C4F14 *layout = MBRoulettePanelPosTbl;

    for (i = 0; i < 5; i++) {
        panel = MBRoulettePanels[i];
        panel[1] = layout[i].x;
        panel[2] = layout[i].y;
        panel[3] = layout[i].width;
        panel[4] = layout[i].height;
        panel[0] = HuWinCreate(panel[1] + panel[3] / 2, panel[2] + panel[4] / 2, panel[3], panel[4], 0, 0);
        HuWinColorTblSet(panel[0]);
        HuWinCenterPointSet(panel[0], panel[3] / 2, panel[4] / 2);
        HuWinBGTPLvlSet(panel[0], 0);
        while (1) {
            if (i == 4) {
                mbRouletteItemRare = MBRouletteItemRareTbl[rand8() % 3];
                break;
            }
            MBRouletteItems[i] = MBRouletteItemTbl[rand8() % 26];
            for (j = 0; j < i; j++) {
                if (MBRouletteItems[j] == MBRouletteItems[i]) {
                    break;
                }
            }
            if (j != i || MBRouletteItems[i] == MBRouletteLastItem) {
                continue;
            }
            switch (MBRouletteItems[i]) {
                case 3:
                    if (GwPlayer[playerNo].coins < 15) {
                        continue;
                    }
                    break;
                case 5:
                    for (a = 0; a < 4; a++) {
                        if (a == playerNo) {
                            if (GwPlayer[a].coins < 15) {
                                break;
                            }
                        } else {
                            if (GwPlayer[a].coins < 5) {
                                break;
                            }
                        }
                    }
                    if (a != 4) {
                        continue;
                    }
                    break;
            }
            break;
        }
    }
    for (i = 0; i < 10; i++) {
        do {
            a = rand8() % 5;
            b = rand8() % 5;
        } while (a == b);
        j = MBRouletteItems[a];
        MBRouletteItems[a] = MBRouletteItems[b];
        MBRouletteItems[b] = j;
    }
    for (i = 0; i < 5; i++) {
        panel = MBRoulettePanels[i];
        LoadStringIntoWindow(panel[0], (void *) (MBRouletteItems[i] + 0xBC), -2, 4);
        HuWinMesSpeedSet(panel[0], 0);
    }
    obj = MBRouletteObj = omAddObj(-0x8000, 0, 0, -1, MBRouletteMain);
    obj->work[0] = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    MBRouletteSpritesCreate();
    MBRoulettePlayer = playerNo;
    MBRouletteWin = HuWinCreate(123, 200, 130, 20, 0, 0);
    HuWinBGTPLvlSet(MBRouletteWin, 0);
    LoadStringIntoWindow(MBRouletteWin, (void *) 0xC7, -1, -1);
    HuWinMesSpeedSet(MBRouletteWin, 0);
    HuWinDispOff(MBRouletteWin);
}

// Let the roulette come in.
void MBRouletteStart(void) {
    MBRouletteObj->work[0] = 0;
}

// Open the background picture archive at romAddr: read its entry count and offset table and allocate a work buffer.
// Mario Party 2: MBBackDataInit
void LoadBackgroundData(Addr romAddr) {
    s32 size;
    s32* archive;
    s32* offsets;

    mbBackRomAddr = romAddr;
    archive = MallocTemp(0x10);
    dmaRead((u8*) romAddr, archive, 0x10);
    mbBackFileNum = *archive;
    FreeTemp(archive);
    size = mbBackFileNum * 4;
    offsets = MallocTemp(size);
    mbBackFileOfsTbl = offsets;
    dmaRead((u8*)romAddr + 4, offsets, size);
    mbBackHvqWork = MallocTemp(sizeof(MBBackHvqWork));
}

// Frees the background
void MBBackClose(void) {
    if (mbBackFileOfsTbl != NULL) {
        FreeTemp(mbBackFileOfsTbl);
        mbBackFileOfsTbl = NULL;
        FreeTemp(mbBackHvqWork);
    }
}

// Load a background's header and set up its tile tables. cameraF also sets up the camera over it.
// Mario Party 2: MBBackCreate
void LoadBackgroundIndex(s32 no) {
    MBBackFileHead* head;
    s32 size;

    mbBackNo = no;
    mbBackFileAddr = (u8*)((u8*)mbBackRomAddr + mbBackFileOfsTbl[no]);
    head = MallocTemp(sizeof(MBBackFileHead));
    dmaRead(&mbBackFileAddr[0], head, 0x10);
    no = head->ofsNum;
    FreeTemp(head);
    size = no * 4;
    mbBackTileOfsTbl = MallocTemp(size);
    dmaRead(&mbBackFileAddr[4], mbBackTileOfsTbl, size);
    mbBackHeader = MallocTemp(sizeof(MBBackHeader));
    dmaRead(&mbBackFileAddr[*mbBackTileOfsTbl], mbBackHeader, 0x3C);
    mbBackHeader->posX = mbBackHeader->posX * 5.0f;
    mbBackHeader->posY = mbBackHeader->posY * 5.0f;
    mbBackHeader->posZ = mbBackHeader->posZ * 5.0f;
    mbBackHeader->atX = mbBackHeader->atX * 5.0f;
    mbBackHeader->atY = mbBackHeader->atY * 5.0f;
    mbBackHeader->atZ = mbBackHeader->atZ * 5.0f;
    mbBackTileY = 0;
    mbBackTileX = 0;
    mbBackImageHalfW = (mbBackHeader->tileW * mbBackHeader->tileNumX) / 2;
    mbBackImageHalfH = (mbBackHeader->tileH * mbBackHeader->tileNumY) / 2;
    mbBackDirtyF = 1;
    Hu3DLayerHookSet(0, &sMBBackDraw);
    MBBackDecodeStart();
    MBBackDecodeFast();
    sMBBackScaleInit();
    MBCameraScrollDivSet(1.0f);
    MBBackTPLvlSet(0xFF);
    MBCameraSpeedSet(-1.0f);
}

// Frees the tiles of the background
void MBBackKill(void) {
    if (mbBackTileOfsTbl != NULL) {
        FreeTemp(mbBackTileOfsTbl);
        mbBackTileOfsTbl = NULL;
        FreeTemp(mbBackHeader);
        Hu3DLayerHookSet(0, NULL);
        MBBackDecodeStop();
        MBCameraClose();
    }
}

// Set how far the background is scrolled.
void sMBBackTilePosSet(s16 x, s16 y) {
    mbBackTileX = x;
    mbBackTileY = y;
}

// Keep a view position inside the picture. Returns which edges it hit.
u16 MBBackPosClamp(Vec2f* pos, f32 scale) {
    u16 ret = 0;

    if (pos->x <= ((-mbBackImageHalfW + 160.0f) / scale) + 160.0f) {
        pos->x =  ((-mbBackImageHalfW + 160.0f) / scale) + 160.0f;
        ret |= 1;
    }

    if (pos->x >= ((mbBackImageHalfW - 160.0f) / scale) + 160.0f) {
        pos->x =  ((mbBackImageHalfW - 160.0f) / scale) + 160.0f;
        ret |= 2;
    }

    if (pos->y <= ((-mbBackImageHalfH + 120.0f) / scale) + 120.0f) {
        pos->y =  ((-mbBackImageHalfH + 120.0f) / scale) + 120.0f;
        ret |= 4;
    }

    if (pos->y >= ((mbBackImageHalfH - 120.0f) / scale) + 120.0f) {
        pos->y =  ((mbBackImageHalfH - 120.0f) / scale) + 120.0f;
        ret |= 8;
    }

    return ret;
}

// Show or hide the background. Not called by any C code.
void MBBackDispSet(u16 onF) {
    s16 dirtyF;

    if (onF) {
        dirtyF = mbBackDirtyF | 1;
    } else {
        dirtyF = mbBackDirtyF & 0xFFFE;
    }
    mbBackDirtyF = dirtyF;
}

// Thread: copy compressed tiles from ROM and pass them to the decoder.
void sMBBackDmaThread(void) {
    MBBackTile* tile;

    while (TRUE) {
        osRecvMesg(&mbBackDmaQueue, (OSMesg) &tile, 1);
        if (tile == NULL) break;
        dmaRead(tile->romAddr, tile->archive, tile->size);
        osSendMesg(&mbBackDecodeQueue, tile, 0);
    }
    osSendMesg(&mbBackSyncQueue, (OSMesg) 1, 0);
    osDestroyThread(NULL);
}

// Thread: decode the tiles that were read.
void sMBBackDecodeThread(void) {
    MBBackTile* entry;

    hvqMpsInit1();
    while (TRUE) {
        osRecvMesg(&mbBackDecodeQueue, (OSMesg) &entry, 1);
        if (entry == NULL) break;
        hvqMpsDecode1(entry->archive, entry->data, 0x40, mbBackHvqWork);
        osSendMesg(&mbBackDoneQueue, entry, 0);
    }
    osSendMesg(&mbBackSyncQueue, (OSMesg )2, 0);
    osDestroyThread(0);
}

// Make the message queues and start the tile decode and DMA threads.
void sMBBackThreadCreate(void) {
    osCreateMesgQueue(&mbBackDmaQueue, &mbBackDmaMesg, 0x28);
    osCreateMesgQueue(&mbBackDecodeQueue, &mbBackDecodeMesg, 0x28);
    osCreateMesgQueue(&mbBackDoneQueue, &mbBackDoneMesg, 0x28);
    osCreateMesgQueue(&mbBackSyncQueue, &mbBackSyncMesg, 2);
    mbBackThreadPri = 1;
    osCreateThread(&mbBackDecodeThread, 0x64, (void*)&sMBBackDecodeThread, 0, &mbBackDecodeQueue, 1);
    osStartThread(&mbBackDecodeThread);
    osCreateThread(&mbBackDmaThread, 0x65, (void*)&sMBBackDmaThread, 0, &mbBackDecodeThread, 4);
    osStartThread(&mbBackDmaThread);
}

// Ask for the decode thread to run at priority 3 (faster tile loading).
void MBBackDecodeFast(void) {
    mbBackThreadPri = 3;
}

// Give the next background threads their other priority.
void MBBackThreadPriSet(void) {
    mbBackThreadPri = 1;
}

// Apply the decode thread priority.
void sMBBackDecodePriUpdate(void) {
    if (osGetThreadPri(&mbBackDecodeThread) != mbBackThreadPri) {
        osSetThreadPri(&mbBackDecodeThread, mbBackThreadPri);
    }
}

// Free tile data that is no longer used.
void sMBBackTileDataFree(void) {
    MBBackTile* mesg;
    while (osRecvMesg(&mbBackDoneQueue, (OSMesg) &mesg, 0) == 0) {
        if (mesg) {
            FreeTemp(mesg->archive);
            mesg->archive = NULL;
        }
    }
}

// Stop the background threads.
void sMBBackThreadKill(void) {
    HuArchive* pArchive;
    s32 i;
    MBBackTile* tile;

    osJamMesg(&mbBackDmaQueue, 0, 0);
    osJamMesg(&mbBackDecodeQueue, 0, 0);
    MBBackDecodeFast();
    sMBBackDecodePriUpdate();
    osRecvMesg(&mbBackSyncQueue, 0, 1);
    osRecvMesg(&mbBackSyncQueue, 0, 1);
    for (i = 0; i < 40; i++) {
        tile = &mbBackTiles[i];
        pArchive = tile->archive;
        if (pArchive != NULL) {
            FreeTemp(pArchive);
            tile->archive = NULL;
        }
    }
}

// Empty the tile cache and allocate a pixel buffer for each entry.
void sMBBackTileInit(void) {
    MBBackTile* entry;
    s32 i;

    entry = mbBackTiles;
    for(i = 0; i < 40; i++) {
        entry->useF = 0;
        entry->tileNo = -1;
        entry->data = HuMemAlloc(0x1800);
        entry->archive = NULL;
        entry++;
    }
    bzero(&mbBackTileGrid, sizeof(mbBackTileGrid));
}

// Mark all cached tiles as unused.
void sMBBackTileUseReset(void) {
    MBBackTile* tile;
    s32 i;

    tile = mbBackTiles;
    for(i = 0; i < 40; i++) {
        if ((tile->archive == NULL) &&
             (tile->useF == 0)) {
            tile->tileNo = -1;
        }
        tile->useF = 0;
        tile++;
    }
}

// Free the tile cache.
void sMBBackTileClose(void) {
    MBBackTile* tile;
    void* pData;
    s32 i;

    tile = mbBackTiles;
    for (i = 0; i < 40; i++) {
        tile->useF = 0;
        tile->tileNo = -1;
        pData = tile->data;
        if (pData != NULL) {
            HuMemFree(pData);
            tile->data = NULL;
        }
        tile++;
    }
}

// Set up the tile cache and threads and turn background drawing on.
void MBBackDecodeStart(void) {
    sMBBackTileInit();
    sMBBackThreadCreate();
    mbBackDirtyF |= 4;
}

// Stop the threads and free the tile cache.
void MBBackDecodeStop(void) {
    sMBBackThreadKill();
    sMBBackTileClose();
    mbBackDirtyF &= 0xFFFB;
}

// Get the number of the tile at a column and row.
u16 sMBBackTileNoGet(s32 col, s32 row) {
    return (mbBackHeader->tileNumY - row - 1) * mbBackHeader->tileNumX + col + 1;
}

/* Get size of table */
// Get the size of a tile in the archive.
u32 sMBBackTileSizeGet(u16 tileNo) {
    return mbBackTileOfsTbl[tileNo + 1] - mbBackTileOfsTbl[tileNo];
}

/* Get file bytes */
// Get the ROM address of a tile.
u8* sMBBackTileRomGet(u16 tileNo) {
    return mbBackFileAddr + mbBackTileOfsTbl[tileNo];
}

/* Find or create file object */
// Find a tile in the cache or queue it for loading.
MBBackTile* sMBBackTileGet(u16 tileNo) {
    MBBackTile* slot;
    MBBackTile* entry;
    s32 i;

    slot = NULL;
    for (entry = mbBackTiles, i = 0; i < 40; entry++, i++) {
        if (entry->tileNo == -1) {
            slot = entry;
        } else if (entry->tileNo == tileNo) {
            entry->useF = 1;
            return entry;
        }
    }

    if (slot) {
        u32 tblSize;
        slot->useF = 1;
        slot->tileNo = tileNo;
        slot->romAddr = sMBBackTileRomGet(tileNo);

        tblSize = sMBBackTileSizeGet(tileNo);
        slot->size = tblSize;
        slot->archive = MallocTemp(tblSize);
        osSendMesg(&mbBackDmaQueue, slot, 0);
    }
    return slot;
}

// Request the 6 x 6 tiles around the view.
void sMBBackTileUpdate(void) {
    s32 x;
    u32 y;
    s32 i, j;

    y = ((mbBackImageHalfH + mbBackTileY) - 0x78) / 48;
    for (i = 0; i < 6; y++, i++) {
        s32 temp = mbBackImageHalfW + mbBackTileX - 0xA0;
        if (temp < 0) {
            temp = mbBackImageHalfW + mbBackTileX - 0x61;
        }
        x = temp >> 6;
        for (j = 0; j < 6; x++, j++) {
            if (((((u32) x >> 0x1F) | (y >> 0x1F)) != 0) ||
                ((x < mbBackHeader->tileNumX) == 0) ||
                ((s32) y >= mbBackHeader->tileNumY)) {
                mbBackTileGrid[j][i] = NULL;
            } else {
                mbBackTileGrid[j][i] = sMBBackTileGet(sMBBackTileNoGet(x, y));
            }
        }
    }
}

void HuGfxLoadBlock(Gfx** arg0, s32 arg1, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);

// Draw a tile, in two halves because of the texture memory.
void sMBBackTileDraw(Gfx **dl, u16 *data, s16 x, s16 y) {
    s32 i;

    for (i = 0; i < 2; i++) {
        HuGfxLoadBlock(dl, &data[i * 0x40 * 0x18], 0, 2, 0x40, 0x18, 0, 0, 0x40, 0x18, 0, 2, 2, 0, 0, 0, 0);
        gSPScisTextureRectangle((*dl)++, x << 2, (y + i * 0x18) << 2, (x + 0x40) << 2, (y + (i + 1) * 0x18) << 2, 0, 0, 0, 1 << 10, 1 << 10);
    }
}

// Draws the background
void sMBBackDraw(Gfx **dl, s32 arg1, u8 camIndex) {
    s32 x;
    s32 y;
    s16 ofsX;
    s16 ofsY;
    s16 prof;
    s16 i;
    s16 j;

    if (camIndex == 0 && (mbBackDirtyF & BACK_DECODE)) {
        sMBBackTileDataFree();
        if (mbBackDirtyF & BACK_DRAW) {
            sMBBackTileUseReset();
            prof = HuProfGfxSampleStart(0, 0, 0);
            sMBBackTileUpdate();
            HuProfGfxSampleEnd(prof);
            y = mbBackImageHalfH + mbBackTileY - 120;
            ofsY = y % BACK_TILE_H;
            x = mbBackImageHalfW + mbBackTileX;
            y = x - 160;
            ofsX = y % BACK_TILE_W;
            gSPDisplayList((*dl)++, mbBackInitDL);
            gDPSetEnvColor((*dl)++, 255, 255, 255, mbBackFadeAlpha);
            if (mbBackFadeAlpha < 255) {
                if (mbBackDirtyF & BACK_INVERT) {
                    gDPSetCombineLERP((*dl)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT,
                                      ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
                } else {
                    gDPSetCombineLERP((*dl)++, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT,
                                      0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT);
                }
                gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
            } else {
                if (mbBackDirtyF & BACK_INVERT) {
                    gDPSetCombineLERP((*dl)++, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0,
                                      ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0);
                }
                gDPSetRenderMode((*dl)++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
            }
            for (i = 0; i < BACK_GRID_NUM; i++) {
                for (j = 0; j < BACK_GRID_NUM; j++) {
                    if (mbBackTileGrid[j][i] != NULL) {
                        sMBBackTileDraw(dl, mbBackTileGrid[j][i]->data, j * BACK_TILE_W - ofsX, i * BACK_TILE_H - ofsY);
                    }
                }
            }
            sMBBackDecodePriUpdate();
        }
    }
}

// Set the camera up from the background's header and start the camera process.
void sMBBackScaleInit(void) {
    f32 scale;
    Process *process;
    f32 *header = (f32*) mbBackHeader;

    scale = (mbBackHeader->tileH * mbBackHeader->tileNumY) / 240.0f;
    mbCameraScale = scale;
    mbBackCameraPos.x = header[6];
    mbBackCameraPos.y = header[7];
    mbBackCameraPos.z = header[8];
    mbBackCameraAt.x = header[9];
    mbBackCameraAt.y = header[10];
    mbBackCameraAt.z = header[11];
    mbBackCameraUp.x = header[12];
    mbBackCameraUp.y = header[13];
    mbBackCameraUp.z = header[14];
    mbBackViewportScale.x = scale * 640.0f;
    mbBackViewportScale.y = scale * 480.0f;
    mbBackViewportScale.z = 511.0f;
    mbBackScrollPos.x = 640.0f;
    mbBackScrollPos.y = 480.0f;
    mbBackScreenCenter.x = 159.5f;
    mbBackScreenCenter.y = 119.5f;
    mbCameraScrollDiv = 1.0f;
    process = omAddPrcObj(&sMBBackCameraProc, 0x1001, 0, 0);
    mbBackCameraProc = process;
    omPrcSetStatBit(process, 0x80);
    Hu3DCamSetPerspective(0, ((f32*)mbBackHeader)[4], 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(0, &mbBackCameraPos, &mbBackCameraAt, &mbBackCameraUp);
    Hu3DCamUpdateMtx(0);
}

// Stop the camera and zoom processes.
void MBBackScaleProcKill(void) {
    if (mbBackCameraProc) {
        EndProcess(mbBackCameraProc);
        mbBackCameraProc = NULL;
    }
}

// Stops the camera and zoom processes.
void MBCameraClose(void) {
    MBBackScaleProcKill();
}

// Every frame: set the camera of the board and scroll the background toward its target.
void sMBBackCameraProc(void) {
    Vec3f vec2;
    Vec2hu halfs;
    Vec3f vec;
    f32 speed;
    f32 near, far;

    while (TRUE) {
        f32 dist = HuVecDistance(&mbBackCameraPos, &mbBackCameraAt);
        if (dist < 5000.0f) {
            near = 80.0f;
            far = 8000.0f;
        } else if (dist < 15000.0f) {
            near = 1000.0f;
            far = 20000.0f;
        } else {
            near = 3000.0f;
            far = 28000.0f;
        }
        Hu3DCamSetPerspective(0, ((f32*)mbBackHeader)[4], near, far);
        Hu3DCamSetPositionOrientation(0, &mbBackCameraPos, &mbBackCameraAt, &mbBackCameraUp);
        Hu3DCamUpdateMtx(0);
        vec.x = ((((mbBackScreenCenter.x - 160.0f) * mbCameraScale * -4.0f) + 640.0f) - mbBackScrollPos.x) / mbCameraScrollDiv;
        vec.y = ((((mbBackScreenCenter.y - 120.0f) * mbCameraScale * -4.0f) + 480.0f) - mbBackScrollPos.y) / mbCameraScrollDiv;
        vec.z = 0;
        speed = HuVecGetLength3F(&vec) / 4.0f;
        if (speed <= 1.0f) {
            mbBackDirtyF = mbBackDirtyF & 0xFFFD;
            mbBackScrollPos.x = ((mbBackScreenCenter.x - 160.0f) * mbCameraScale * -4.0f) + 640.0f;
            mbBackScrollPos.y = ((mbBackScreenCenter.y - 120.0f) * mbCameraScale * -4.0f) + 480.0f;
        } else {
            mbBackDirtyF = mbBackDirtyF | 2;
            if ((mbCameraSpeed >= 0.0f) && (mbCameraSpeed < speed)) {
                MBVecNormalize((Vec3f* ) &vec);
                HuVecMulScalar((Vec3f* ) &vec, mbCameraSpeed * 4.0f, (Vec3f* ) &vec);
            }
            mbBackScrollPos.x += vec.x;
            mbBackScrollPos.y = mbBackScrollPos.y + vec.y;
        }
        halfs.x = (s32) (mbBackScrollPos.x / 4.0f);
        halfs.y = (s32) (mbBackScrollPos.y / 4.0f);
        vec2.x = ((s32) (mbBackScrollPos.x / 4.0f) << 0x10) >> 0xE;
        vec2.y = ((s32) (mbBackScrollPos.y / 4.0f) << 0x10) >> 0xE;
        vec2.z = 511.5f;
        CameraViewportSet(0, &mbBackViewportScale, &vec2);
        sMBBackTilePosSet( -halfs.x + 0xA0, -halfs.y + 0x78);
        HuPrcVSleep();
    }
}

// Set the scroll divisor: each frame the view covers 1/div of the way to its target.
void MBCameraScrollDivSet(f32 div) {
    mbCameraScrollDiv = div;
}

// The current scroll divisor.
f32 MBCameraScrollDivGet(void) {
    return mbCameraScrollDiv;
}

// Move the view to a position on the board. Returns which edges of the picture it hit.
u16 MBCameraPos3DSet(Vec3f* coords3D) {
    Convert3DTo2D(0, coords3D, &mbBackScreenCenter);
    return MBBackPosClamp(&mbBackScreenCenter, mbCameraScale);
}

// Move the view to a position, counted from the middle of the picture. Returns which edges it hit.
u16 MBCameraPos2DSet(Vec2f* pos) {
    mbBackScreenCenter.x = (pos->x / mbCameraScale) + 160.0f;
    mbBackScreenCenter.y = (pos->y / mbCameraScale) + 120.0f;
    return MBBackPosClamp(&mbBackScreenCenter, mbCameraScale);
}

// Get the middle of the view the camera moves to, counted from the middle of the picture.
void MBCameraPos3DGet(Vec2f* pos) {
    pos->x = (mbBackScreenCenter.x - 160.0f) * mbCameraScale;
    pos->y = (mbBackScreenCenter.y - 120.0f) * mbCameraScale;
}

// Get how far the picture is scrolled now, in pixels.
void MBCameraPos2DGet(Vec2f* pos) {
    pos->x = -((mbBackScrollPos.x / 4.0f) - 160.0f);
    pos->y = -((mbBackScrollPos.y / 4.0f) - 120.0f);
}

// Screen position of a board position.
void MBCamera3Dto2D(Vec3f* coords3D, Vec2f* offsetCoords2D) {
    Vec2f coords2D;
    Vec2f offset;

    Convert3DTo2D(0, coords3D, &coords2D);
    coords2D.x = ((coords2D.x - 160.0f) * mbCameraScale) + 160.0f;
    coords2D.y = ((coords2D.y - 120.0f) * mbCameraScale) + 120.0f;
    offset.x = (mbBackScrollPos.x / 4.0f) - 160.0f;
    offset.y = (mbBackScrollPos.y / 4.0f) - 120.0f;
    offsetCoords2D->x = coords2D.x + offset.x;
    offsetCoords2D->y = coords2D.y + offset.y;
}

// Set the background transparency.
void MBBackTPLvlSet(s32 alpha) {
    mbBackFadeAlpha = alpha;
}

// Draw the background with inverted colors, or normally. Not called by any C code.
void MBBackInvertSet(s16 flag) {
    if (flag) {
        mbBackDirtyF |= 8;
    } else {
        mbBackDirtyF &= 0xFFF7;
    }
}

// Limit how far the view scrolls per frame; a negative value means no limit.
void MBCameraSpeedSet(f32 speed) {
    mbCameraSpeed = speed;
}

// The current scroll speed limit.
f32 MBCameraSpeedGet(void) {
    return mbCameraSpeed;
}

// Nonzero while the view is still scrolling, zero once it has stopped.
s32 MBCameraStopCheck(void) {
    return mbBackDirtyF & 2;
}
