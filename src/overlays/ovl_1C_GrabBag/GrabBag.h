#include "common.h"
extern omObjData* MgObjs[6];
   // Array of omObjData pointers?
extern u16 MgObjNum;
                   // Offset into MgObjs array.
void grabBag_CameraInit(void);
void grabBag_DoNothing(void);
void grabBag_ItemCreate(void);

#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define VEL_Y_GROUNDED 1000.0f
#define MG_STATE_JUMP 0x20
#define MG_PLAYER_STEADY 0x200 // is not moved or flattened by hits
#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define BAG_PLAYER_MAX 4
#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects

 // sizeof 0x18

typedef struct {
    /* 0x00 */ s16 attr;
    /* 0x02 */ s16 loopStart; // a looping motion goes on from this frame
} MgPlayerMotion;

typedef struct MgMotionTimer {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 motionNo;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 texAnimNo;
    /* 0x08 */ s32 time;
    /* 0x0C */ f32 loopStart;
} MgMotionTimer;

typedef struct {
    /* 0x00 */ u8 hitFlags[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ s32 slowdown;
    /* 0x0C */ s32 grip;
    /* 0x10 */ s32 tiltScale;
    /* 0x14 */ char pad14[0xD];
    /* 0x21 */ u8 spriteNos[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char pad44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ u16 stateFlags;
    /* 0x52 */ u8 motionLockF;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ s8 hitObjNo;
    /* 0x55 */ s8 wallNo;
    /* 0x56 */ s8 padNo;
    /* 0x57 */ u8 stickHistoryNo;
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ u8 texAnimModelNo;
    /* 0x5A */ u8 texAnimMotionNo;
    /* 0x5B */ char pad5B[0x1];
    /* 0x5C */ s32 actionFlags;
    /* 0x60 */ f32 cameraYaw;
    /* 0x64 */ f32 punchReach;
    /* 0x68 */ f32 hitReach;
    /* 0x6C */ f32 swingReach;
    /* 0x70 */ f32 swingRadius;
    /* 0x74 */ char pad74[0x10];
    /* 0x84 */ f32 slopeX;
    /* 0x88 */ f32 slopeY;
    /* 0x8C */ f32 slopeZ;
    /* 0x90 */ f32 tiltX;
    /* 0x94 */ f32 tiltY;
    /* 0x98 */ f32 tiltZ;
    /* 0x9C */ u16 squashTime;
    /* 0x9E */ char pad9E[0x2];
    /* 0xA0 */ f32 squashScale;
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ f32 frameMax;
    /* 0xAC */ u16 runTime;
    /* 0xAE */ u16 blinkTime;
    /* 0xB0 */ u16 spinTime;
    /* 0xB2 */ u8 blinkFrame;
    /* 0xB3 */ s8 hitPlayerNo;
    /* 0xB4 */ s8 soundState;
    /* 0xB5 */ s8 soundNo;
    /* 0xB6 */ s16 actionTime;
    /* 0xB8 */ omObjData *holdObj;
    /* 0xBC */ f32 throwScale;
    /* 0xC0 */ u16 loopCount;
    /* 0xC2 */ u16 loopNum;
    /* 0xC4 */ char padC4[0x2];
    /* 0xC6 */ u16 motionChangeF;
    /* 0xC8 */ MgMotionTimer timer;
    /* 0xD8 */ MgPlayerMotion *motions;
    /* 0xDC */ s32 (*hitFunc)(omObjData *, omObjData *);
    /* 0xE0 */ u16 punchF;
    /* 0xE2 */ char padE2[0x6];
} MgPlayerData;

typedef struct BagPlayer {
    /* 0x00 */ MgPlayerData base;
    /* 0xE8 */ s8 control; /* -1 for a computer player, 1 for a person */
    /* 0xE9 */ s8 role;
    /* 0xEA */ s8 partner;
    /* 0xEB */ s8 unk160;
    /* 0xEC */ s8 isStealing; /* 1 while a mushroom is taken out of the bag */
    /* 0xED */ s8 grabbing;
    /* 0xEE */ u8 presses;
    /* 0xEF */ u8 grabTime;
    /* 0xF0 */ s8 unk165;
    /* 0xF1 */ u8 unk166;
    /* 0xF2 */ s16 mushrooms; /* with the golden one */
    /* 0xF4 */ s16 golden; /* 1 with the golden mushroom */
    /* 0xF6 */ s16 bonus;
    /* 0xF8 */ s16 startScore;
    /* 0xFA */ s16 startMushrooms;
    /* 0xFC */ s16 score; /* the golden mushroom counts as 3 */
    /* 0xFE */ s16 idleTime; /* set to 0 but never counted */
} BagPlayer;

/* part of a player in a grab */
enum {
    BAG_ROLE_NONE = 0,
    BAG_ROLE_THIEF = 1,
    BAG_ROLE_VICTIM = 2
};

 // sizeof 0x178

/* a mushroom in the air, or the row of mushrooms of a player before the start and at the end */
typedef struct BagItemWork {
    /* 0x00 */ u8 floorFlags[0x21];
    /* 0x21 */ u8 sprites[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ u16 flags;
    /* 0x52 */ char pad52[0x6];
    /* 0x58 */ f32 holdSpeedScale;
    /* 0x5C */ s32 timer;
    /* 0x60 */ char pad60[0xC];
} BagItemWork;

typedef struct BagItem {
    /* 0x00 */ BagItemWork base;
    /* 0x6C */ s8 from;
    /* 0x6D */ s8 to;
    /* 0x6E */ s8 type; /* 0 a mushroom, 1 the golden mushroom, -1 none */
} BagItem;

// Numbers of the shared minigame player: motion slots, states, flags, sounds and effects.
// They are used by 1060.c, 19BF0.c, B6E0.c and C8E0.c.

// Motion slots of a player (MgPlayerMotionSet). Missing numbers have no known meaning.
enum {
    MG_MOTION_IDLE = 0,
    MG_MOTION_WALK = 1,
    MG_MOTION_RUN = 2,
    MG_MOTION_RUN_TURN_L = 3, // running in a curve; which side is which is a guess
    MG_MOTION_RUN_TURN_R = 4,
    MG_MOTION_PUNCH = 5,
    MG_MOTION_JUMP = 6,
    MG_MOTION_AIR_ATTACK = 7,
    MG_MOTION_HIPDROP = 8, // ground pound
    MG_MOTION_HURT_FRONT = 9, // thrown back by something in front
    MG_MOTION_HURT_BACK = 10,
    MG_MOTION_SINK = 16,
    MG_MOTION_BRAKE = 17,
    MG_MOTION_HIPDROP_END = 18,
    MG_MOTION_RECOVER = 19,
    MG_MOTION_THROW = 20,
    MG_MOTION_LAND = 21,
    MG_MOTION_FACE = 22, // plays on top of the others
    MG_MOTION_HIT_FRONT = 30, // hit by a punch, or flattened
    MG_MOTION_HIT_BACK = 31,
    MG_MOTION_TURN = 32,
    MG_MOTION_GETUP_FRONT = 33,
    MG_MOTION_GETUP_BACK = 34,
    MG_MOTION_SWING_DOWN = 35,
    MG_MOTION_SWING_ROUND = 36,
    MG_MOTION_DIZZY = 37,
    MG_MOTION_FREE = 38 // from here on the motions belong to the minigame
};

// Effect models of a player (MgPlayerEffectPlay). The number is the slot in obj->model.
enum {
    MG_EFFECT_DUST = 3,
    MG_EFFECT_BRAKE,
    MG_EFFECT_HURT,
    MG_EFFECT_HIT,
    MG_EFFECT_POUND,
    MG_EFFECT_LAND
};

// Flags of GW_PLAYER.
enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

// Sounds of a player (MgPlayerSePlay, MgPlayerSePlay2).
enum {
    MG_SE_WALK,
    MG_SE_RUN,
    MG_SE_BRAKE,
    MG_SE_JUMP,
    MG_SE_LAND,
    MG_SE_PUNCH,
    MG_SE_AIR_ATTACK,
    MG_SE_BUMP,
    MG_SE_HIT,
    MG_SE_STOMP,
    MG_SE_HIPDROP,
    MG_SE_HIPDROP_LAND,
    MG_SE_THROW,
    MG_SE_FALL
};

extern s32 grabBag_Scores[];
extern u16 grabBag_PressedButtons[];
extern u16 ContBtn[];
extern u16 grabBag_LastButtons[];
extern s32 grabBag_SpotPlan; // which plan of start places is used
extern f32 MgFriction;
extern s8 ContStkY[];
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern s32 grabBag_StolenItem; // object number of the mushroom that is stolen
extern BagItem *grabBag_ReleasedItem; // the mushroom that is stolen
extern u16 grabBag_FaceSprites[];
extern u16 grabBag_CrossSprites[];
extern u16 grabBag_ScoreSprites[][3]; // ones, tens, hundreds
extern s16 grabBag_ScorePos[][2];
extern omObjData *grabBag_ScoreObj;
extern BagItem *grabBag_Item;
extern omObjData *MgFloorObjs[];

extern s32 grabBag_PlayerOrder[];
extern s16 grabBag_CreateNo;
extern s16 MgPlayerSeTbl[][14];

void grabBag_ScoreInit(omObjData *obj);
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);
void grabBag_ItemMain(omObjData *obj);
void HmfSprFrameSet(s16 spr, u16 frame);
void MgModelVtxBufCopy(s16 model);
void MgPlayerHeightSet(omObjData *obj, f32 value);
void MgPlayerPunchReachSet(omObjData *obj, f32 value);
void MgPlayerFallSpeedSet(omObjData *obj, f32 value);
void grabBag_ScoreSet(s32 no, s32 count);
void grabBag_ButtonPressCount(BagPlayer *player, s32 buttons);
void grabBag_PlayerCreate(void);
void grabBag_PlayerComMain(omObjData *obj);
void grabBag_GrabPosSet(omObjData *obj, omObjData *otherObj);
void grabBag_PlayerGrab(omObjData *obj, omObjData *otherObj);
void grabBag_GrabEnd(omObjData *obj, omObjData *otherObj);
void grabBag_StageCreate(void);
void grabBag_ScoreHide(void);
void grabBag_ScoreShow(void);
f32 grabBag_AngleStep(f32 from, f32 x, f32 z, f32 step);
void grabBag_PlayerInit(omObjData *obj, u32 dir, s32 file, u16 playerNo, u16 attr);

extern omObjData *MgObjs[];

// The files of a character.
typedef struct StageWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ s8 unk_05;
} StageWork;

// BagItem as ItemInit uses it.
typedef struct ItemInitWork {
    /* 0x00 */ char unk_00[0x22];
    /* 0x22 */ u8 sprite;
    /* 0x23 */ char unk_23[0x11];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s16 flags;
    /* 0x52 */ s8 unk_52;
    /* 0x53 */ char unk_53[0x1];
    /* 0x54 */ s8 unk_54;
    /* 0x55 */ char unk_55[0x3];
    /* 0x58 */ f32 holdSpeedScale;
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ char unk_64[0x8];
    /* 0x6C */ s8 from;
    /* 0x6D */ s8 to;
    /* 0x6E */ s8 type;
} ItemInitWork;

typedef struct FloorWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 unk_05;
} FloorWork;

typedef struct FallWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 unk_05;
} FallWork;

typedef struct PlayerMotionWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} PlayerMotionWork;

// Another view of BagPlayer.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ s16 stateFlags;
    /* 0x52 */ s8 motionLockF;
    /* 0x53 */ char unk_53[0x3];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x3];
    /* 0x5C */ s32 actionFlags;
    /* 0x60 */ char unk_60[0x4];
    /* 0x64 */ f32 punchReach;
    /* 0x68 */ char unk_68[0x28];
    /* 0x90 */ f32 tiltX;
    /* 0x94 */ f32 tiltY;
    /* 0x98 */ f32 tiltZ;
    /* 0x9C */ char unk_9C[0x4];
    /* 0xA0 */ f32 squashScale;
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ char unk_A8[0x14];
    /* 0xBC */ f32 throwScale;
    /* 0xC0 */ s16 loopCount;
    /* 0xC2 */ char unk_C2[0x16];
    /* 0xD8 */ PlayerMotionWork *motions;
    /* 0xDC */ char unk_DC[0xC];
    /* 0xE8 */ s8 control;
    /* 0xE9 */ s8 role;
    /* 0xEA */ s8 partner;
    /* 0xEB */ s8 unk_EB;
    /* 0xEC */ s8 isStealing;
    /* 0xED */ s8 grabbing;
    /* 0xEE */ s8 presses;
    /* 0xEF */ u8 grabTime;
    /* 0xF0 */ s8 unk_F0;
    /* 0xF1 */ u8 unk_F1;
    /* 0xF2 */ s16 mushrooms;
    /* 0xF4 */ u16 golden;
    /* 0xF6 */ u16 bonus;
    /* 0xF8 */ s8 unk_F8;
    /* 0xF9 */ u8 unk_F9;
    /* 0xFA */ s16 startMushrooms;
    /* 0xFC */ s16 score;
    /* 0xFE */ s16 idleTime;
} PlayerWork;

extern u8 omAllPauseF;
extern u8 grabBag_IsMusicStarted;
extern u32 grabBag_IntroTime;
extern s32 grabBag_OutroTime;
extern s32 grabBag_PlayTime;
extern s32 grabBag_FadeTime;
extern s32 grabBag_EndTimer;
extern u8 grabBag_ItemFiles[8];
extern s32 grabBag_ItemCount;
extern u8 grabBag_IsThrownBack;
extern s16 grabBag_ShakeSide;
extern u8 grabBag_StartSpots[4][4];
extern s8 grabBag_IsFalling;
extern s8 grabBag_IsLanded;
extern s8 grabBag_IsStepSoundOn[4];
extern u16 grabBag_FallTimer;
extern u32 grabBag_StepTimer;
extern f32 grabBag_BagScale; // 0: full bag, 1: empty bag
extern s32 grabBag_Result; // 0: one player has more than before, 1: several have, 2: nobody has won or lost

void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjSpriteModelSet(s32, s32, s32, s32);
void espImageSet(u16, s16);
void Hu3DModelHookSet(s16, s16, s32);
f32 HuAudFXVolSet(s16, s8);
s32 omVibrate(s16, s16, s16, s16);
void grabBag_TimeUpdate(omObjData *obj, s32 time);
void grabBag_Main(omObjData *obj);
void grabBag_ItemInit(omObjData *obj);
void grabBag_StageInit(omObjData *obj);
void grabBag_FallInit(omObjData *obj);
void grabBag_FallMain(omObjData *obj);
void grabBag_PlayerObjInit(omObjData *obj);
void grabBag_PlayerMain(omObjData *obj);
void grabBag_PlayerIntro(omObjData *obj);
void grabBag_ResultCheck(void);
void grabBag_PlayerResult(omObjData *obj);
void grabBag_CameraUpdate(void);
void grabBag_PlayerGrabCheck(omObjData *self);
f32 grabBag_GrabDistGet(omObjData *obj, omObjData *otherObj);
f32 grabBag_ComRichestDirGet(omObjData *obj);
f32 grabBag_ComFleeDirGet(omObjData *obj);
s32 grabBag_StealCheck(omObjData *obj, omObjData *otherObj);
s32 grabBag_ItemSteal(omObjData *obj, omObjData *otherObj);
void grabBag_BagScaleSet(omObjData *obj);
void grabBag_ScoreMain(omObjData *obj);
