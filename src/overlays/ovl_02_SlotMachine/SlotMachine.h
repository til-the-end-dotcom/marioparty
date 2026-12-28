#ifndef _SLOTMACHINE_H_
#define _SLOTMACHINE_H_

#include "common.h"

#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn
#define SLOT_SPRITE_NUM 6
#define HUSPR_ATTR_BILERP 0x8 // smooth texture; bits 2 and 3 are the texture filter
#define HUSPR_ATTR_XLU 0x1000 // uses the alpha of the picture and of the sprite
#define SLOT_POS_FROM_MODEL 0x7F

 //sizeof 0x5C

/* another view of SlotObjWork */
typedef struct SlotObjView {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s16 time;
    /* 0x0C */ s32 unk0C; // only written
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ Vec scale;
    /* 0x34 */ char unk34[0xC];
    /* 0x40 */ s16 work[4][4];
} SlotObjView;

/* work data of the stage and of the player */
typedef struct SlotObjWork {
    /* 0x00 */ s16 isInit;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 unk04[2];
    /* 0x08 */ s16 state;
    /* 0x0C */ omObjData *obj;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec unk1C;
    /* 0x28 */ Vec unk28;
    /* 0x34 */ char unk34[0xC];
    /* 0x40 */ s16 unk40[4];
    /* 0x48 */ s16 unk48[4];
    /* 0x50 */ s16 unk50[4];
    /* 0x58 */ s16 unk58[4];
} SlotObjWork;

typedef struct SlotSprite {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 state;
    /* 0x03 */ u8 bank;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 scaleX;
    /* 0x1C */ f32 scaleY;
    /* 0x20 */ f32 rot;
    /* 0x24 */ f32 alpha;
    /* 0x28 */ f32 fromX;
    /* 0x2C */ f32 fromY;
    /* 0x30 */ f32 fromScaleX;
    /* 0x34 */ f32 fromScaleY;
    /* 0x38 */ s16 symbol;
    /* 0x3A */ s16 timer;
    /* 0x3C */ s16 step;
    /* 0x3E */ s16 delay;
    /* 0x40 */ s16 isStarted;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
} SlotSprite;

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

typedef enum SlotSpriteState {
    SLOT_SPRITE_APPEAR,
    SLOT_SPRITE_SHOW,
    SLOT_SPRITE_BURST,
    SLOT_SPRITE_VANISH
} SlotSpriteState;

 // sizeof 0x48

typedef struct SlotItemSprite {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 showKind;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 bank;
} SlotItemSprite;

 // sizeof 4

/* tens of pixels */
typedef struct SlotAppearPos {
    /* 0x00 */ s8 x;
    /* 0x01 */ s8 y;
} SlotAppearPos;

 // sizeof 2

typedef struct SlotAppearParam {
    /* 0x00 */ u8 num;
    /* 0x01 */ u8 alpha;
    /* 0x02 */ u8 scaleX;
    /* 0x03 */ u8 scaleY;
} SlotAppearParam;

extern s16 slotMachine_WorkNum;
extern SlotObjWork *slotMachine_Works[];
extern SlotSprite slotMachine_Sprites[];
extern s16 slotMachine_SpriteGrp;
extern s16 slotMachine_SpriteAnim;
extern s16 slotMachine_LastReelState;
extern s16 slotMachine_ReelState;
extern s16 slotMachine_ReachSymbol;
extern s16 slotMachine_WonSymbol;
extern s16 slotMachine_IsSymbolShown;
extern s16 slotMachine_BurstTimer;
extern s16 slotMachine_IsSymbolGone; // -1 when the third reel is different
extern s16 slotMachine_SymbolTimer;
extern f32 slotMachine_SymbolAngles[];
extern Vec slotMachine_ReelPos1;
extern Vec slotMachine_ReelPos2;
extern Vec slotMachine_ReelPos3;
extern s16 slotMachine_Symbol;
extern SlotItemSprite slotMachine_ItemSprites[];
extern SlotAppearParam slotMachine_AppearParams[];
extern SlotAppearPos slotMachine_AppearPos[][3];

void slotMachine_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);
void slotMachine_GameExit(void);
void slotMachine_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos);
void slotMachine_SpriteUpdate(void);
SlotObjView *slotMachine_WorkPtrGet(omObjData *obj);
void slotMachine_WorkKill(void);
void slotMachine_ObjMtxSet(HmfNodeData *obj);
void slotMachine_CameraInit(void);
void slotMachine_SpriteInit(void);
f32 slotMachine_SymbolAngleGet(s16 no);
void slotMachine_FadeWait(void);
SlotObjWork *slotMachine_WorkCreate(omObjData *obj);
void slotMachine_SymbolSpriteMain(void);

extern s16 slotMachine_EndCount;

typedef struct SlotReelWork {
    /* 0x00 */ u8 state;
    /* 0x01 */ char unk01[0x3];
    /* 0x04 */ s16 wait;
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ f32 rot;
    /* 0x0C */ f32 ofs;
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 accel;
    /* 0x18 */ f32 maxSpeed;
    /* 0x1C */ s32 obj;
} SlotReelWork;

extern SlotReelWork slotMachine_Reels[3];

// The files of a character.
// A coin that rolls out of the machine.
typedef struct Coin {
    /* 0x00 */ s16 isActive;
    /* 0x02 */ s16 step;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ char unk_0A[0x6];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ f32 startX;
    /* 0x20 */ f32 startY;
    /* 0x24 */ f32 startZ;
    /* 0x28 */ f32 endX;
    /* 0x2C */ f32 endY;
    /* 0x30 */ f32 endZ;
    /* 0x34 */ char unk_34[0xC];
    /* 0x40 */ s16 model;
    /* 0x42 */ s16 sprNo;
    /* 0x44 */ s16 timer;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ char unk_48[0x18];
} Coin;

typedef struct TexInfo {
    /* 0x00 */ char unk_00[0x1A];
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ char unk_1C[0x8];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ char unk_2C[0x28];
    /* 0x54 */ s8 unk_54;
} TexInfo;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x16];
    /* 0x56 */ u8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x83];
    /* 0xDC */ s32 hitFunc;
} PlayerWork;

// Another view of SlotObjWork.
typedef struct SlotObjWork2 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ char unk_0A[0x6];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ char unk_24[0x1C];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ char unk_4A[0x14];
    /* 0x5E */ s16 unk_5E;
} SlotObjWork2;

typedef struct ReelRow {
    /* 0x00 */ f32 symbols[8];
} ReelRow;

typedef struct {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 no;
    /* 0x02 */ u8 kind;
    /* 0x03 */ u8 stopNo;
    /* 0x04 */ s16 wait;
    /* 0x08 */ f32 rot;
    /* 0x0C */ f32 ofs;
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 accel;
    /* 0x18 */ f32 max;
    /* 0x1C */ HmfNodeData *obj;
} SlotMachine_ReelWork;

typedef struct SlotMachine_Bitmap {
    /* 0x00 */ u8 *data;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ s32 unk_08;
} SlotMachine_Bitmap;

typedef struct SlotMachine_BgCell {
    /* 0x0 */ s16 *data;
    /* 0x4 */ s16 unk_4;
    /* 0x6 */ s16 unk_6;
    /* 0x8 */ s16 unk_8;
    /* 0xA */ s16 unk_A;
} SlotMachine_BgCell;

typedef struct SlotMachine_BgHead {
    /* 0x00 */ SlotMachine_BgCell *cell;
    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ u8 unk_1A;
} SlotMachine_BgHead;

typedef struct SlotMachine_BgWork {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ SlotMachine_BgHead *head;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 no;
} SlotMachine_BgWork;

extern f32 MgAccelDiv;
extern f32 MgFriction;
extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern f32 MgAirStickDiv;
extern f32 MgTurnDiv;
extern f32 MgStickSpeedDiv;
extern f32 MgSpeedMax;
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern f32 MgSpeedSlow;
extern s32 MgSpeedStop;
extern f32 MgFallTimeMax;
extern f32 mgAirSpeedScaleDef;
extern f32 MgFallSpeedStart;
extern u16 ContBtn[4];
extern s16 MgObjNum;
extern omObjData *MgFloorObjs[33];
extern TexInfo *HuTexTbl;
extern s8 ContStkY[4];
extern s8 D_800F64F2;
extern u8 omAllPauseF;
extern s32 slotMachine_IsIsland;
extern s16 slotMachine_ModelFiles[22];
extern u8 slotMachine_SpotPicture[32];
extern s32 slotMachine_ReelTimer;
extern s32 slotMachine_State;
extern s32 slotMachine_TurnsLeft;
extern s32 slotMachine_IsBlockHit;
extern s32 slotMachine_LeverRot;
extern s32 slotMachine_CoinNum;
extern s32 slotMachine_EndTimer;
extern s32 slotMachine_IsCoinReady;
extern s32 slotMachine_CoinDoneNum;
extern s32 slotMachine_EndMusicTime;
extern s32 slotMachine_IsSkip;
extern s8 slotMachine_IsBeamOn;
extern s16 slotMachine_BeamFiles[4];
extern f32 slotMachine_LightRate;
extern s32 slotMachine_IsLightStepNew;
extern f32 slotMachine_SpotScale;
extern f32 slotMachine_BeamFade;
extern s32 slotMachine_IsSpotNew;
extern f32 slotMachine_CurtainRate;
extern s32 slotMachine_RandSeed;
extern ReelRow slotMachine_ReelSymbols[];
extern u8 slotMachine_DeckSymbols[1][10];
extern u8 slotMachine_ReelWaits[4][3];
extern Coin slotMachine_Coins[20];
extern s32 slotMachine_SpotX1[3];
extern s32 slotMachine_SpotY1[3];
extern s32 slotMachine_SpotX2[3];
extern s32 slotMachine_SpotY2[3];
extern f32 slotMachine_LeverX;
extern f32 slotMachine_LeverY;
extern f32 slotMachine_LeverZ;
extern s32 slotMachine_ComLevel;
extern s16 *slotMachine_BgPicture;
extern s16 *slotMachine_BgPictureOld;
extern u8 *slotMachine_DarkPictureOld;
extern s32 slotMachine_BeamSpr;
extern s16 D_800FFA22_SlotMachine;
extern s32 slotMachine_DarkBufNo;
extern s32 slotMachine_ReelResult;
extern s32 slotMachine_BeamSideSpr;
extern s32 slotMachine_DarkSpr;
extern s32 slotMachine_SpotSpr;
extern s32 slotMachine_DarkAnim;
extern s32 D_800FFA3C_SlotMachine[3];
extern s32 D_800FFA48_SlotMachine[3];
extern u8 *slotMachine_DarkPictures[3];
extern u8 slotMachine_Deck[10];
extern s16 slotMachine_DeckNo;
extern s32 slotMachine_ReelSound;
extern s16 slotMachine_ReelModel;
extern s16 D_800FFC92_SlotMachine;
extern s16 D_800FFCB0_SlotMachine;
extern omObjData *slotMachine_GameObj;
extern s32 slotMachine_PlayerNo;
extern s32 slotMachine_BgSpr;
extern s32 slotMachine_NumberAnim;
extern s32 slotMachine_BgAnim;
extern s32 slotMachine_NumberSpr;

void MgPlayerHitFlagSet(s32, u8, s32);
s32 HuSndSePlayPlayer(s16, s16);
s32 HuSndSeFadeOut(s32);
s32 MgPlayerStateGet(s32);
s32 HmfSprModelLink(s16, u8);
s32 Hu3DModelObjGroupGet(s16, char *);
s32 omVibrate(s16, s16, s16, s16);
s32 SprPos3DSet(s32, s32, s16, f32, f32, f32);
void HuSprAnmSpeedSet(s32, s32, f32);
s32 HuSprAnmFlagsGet(s32, s32);
s32 HuSprGet(s32, s32);
void HuSprTexScaleSet(s32, s32, f32, f32);
void HuSprTexMaskSet(s32, s32, s32, s32);
void slotMachine_GameInit(omObjData *obj);
void slotMachine_StageInit(omObjData *obj);
void slotMachine_TexBrighten(s32 modelId, f32 scale);
void slotMachine_PlayerInit(omObjData *obj);
void slotMachine_GameMain(omObjData *gameObj);
void slotMachine_LightInit(void);
void slotMachine_LightMain(void);
void slotMachine_LightPosSet(s32 state, s32 step, s32 x, s32 y, s32 z);
void slotMachine_SpotDraw(s16 grpNo, s32 radius, s32 x1, s32 y1, s32 x2, s32 y2, f32 scale);
void slotMachine_StageMain(omObjData *obj);
void slotMachine_RayVtxSet(s16 modelId, f32 x, f32 y, s32 mode);
void slotMachine_PlayerMain(omObjData *obj);
void slotMachine_MemFree(void);
void slotMachine_RandSeedSet(void);
s32 slotMachine_RandGet(void);
void slotMachine_ReelInit(s32 modelId);
s32 slotMachine_ReelMain(void);
void slotMachine_ReelStart(void);
void slotMachine_ReelStop(void);
s32 slotMachine_ResultGet(void);
s32 slotMachine_ComWaitGet(void);
s32 slotMachine_AngleNoGet(f32 angle);
s32 slotMachine_AngleNearNoGet(f32 angle);
s16 slotMachine_SymbolGet(s16 reelNo, s16 no);
s32 slotMachine_SymbolFind(s16 reelNo, s16 symbol);
void slotMachine_ReelUpdate(void);

#endif
