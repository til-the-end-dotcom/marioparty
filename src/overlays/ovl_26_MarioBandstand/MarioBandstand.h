#ifndef _MARIOBANDSTAND_H_
#define _MARIOBANDSTAND_H_

#include "common.h"

extern s32 marioBandstand_RandSeed;

s32 marioBandstand_RandStep(u32 seed);
s32 marioBandstand_RandNext(void);
void marioBandstand_MotionStart(s16 modelId, s16 srcId, s16 attr, f32 speed);
void marioBandstand_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);

extern f32 marioBandstand_CameraZoom;

// One part of the music.
typedef struct Part {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ char unk_02[0x1];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ char unk_04[0x1C];
    /* 0x20 */ s16 markNum;
    /* 0x22 */ s16 time;
    /* 0x24 */ s16 phraseNo;
    /* 0x26 */ s16 markTimer;
    /* 0x28 */ s16 phraseTime;
    /* 0x2A */ s16 noteNo;
    /* 0x2C */ s16 firstNote;
    /* 0x2E */ s16 sprNum;
    /* 0x30 */ s16 bigSpr1;
    /* 0x32 */ s16 bigSpr2;
    /* 0x34 */ s16 bigSpr3;
    /* 0x36 */ s16 flags;
} Part;

// The files of a character.
typedef struct Spectator {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 sprModel;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 step;
    /* 0x0A */ s16 x;
    /* 0x0C */ s16 y;
    /* 0x0E */ s16 z;
    /* 0x10 */ s16 moveX;
    /* 0x12 */ s16 moveY;
} Spectator;

// Chance of 256 that a computer player presses, for the time to the note.
typedef struct ComRate {
    /* 0x00 */ u8 far;
    /* 0x01 */ u8 early3;
    /* 0x02 */ u8 early2;
    /* 0x03 */ u8 early1;
    /* 0x04 */ u8 late1;
    /* 0x05 */ u8 late2;
} ComRate;

typedef struct GuidePlace {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} GuidePlace;

typedef struct BatonPlace {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} BatonPlace;

typedef struct FacePlace {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} FacePlace;

typedef struct PhraseEnd {
    /* 0x00 */ u8 note;
    /* 0x01 */ u8 length;
} PhraseEnd;

typedef struct WinnerCoin {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 velX;
    /* 0x10 */ f32 velY;
    /* 0x14 */ f32 velZ;
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 step;
    /* 0x1C */ s16 model;
    /* 0x1E */ char unk_1E[0x2];
} WinnerCoin;

typedef struct SongPart1 {
    /* 0x00 */ s32 starts;
    /* 0x04 */ PhraseEnd *ends;
} SongPart1;

typedef struct BandNote {
    /* 0x00 */ u16 noteNo;
    /* 0x02 */ s16 sound;
} BandNote;

typedef struct NoteList {
    /* 0x00 */ BandNote *notes;
    /* 0x04 */ s16 numHigh;
    /* 0x06 */ u16 num;
} NoteList;

typedef struct SongPart2 {
    /* 0x00 */ s32 starts;
    /* 0x04 */ PhraseEnd *ends;
} SongPart2;

typedef struct SongPart3 {
    /* 0x00 */ s32 starts;
    /* 0x04 */ PhraseEnd *ends;
} SongPart3;

typedef struct HelperMotion {
    /* 0x00 */ s32 start;
    /* 0x04 */ s32 play;
    /* 0x08 */ s32 end;
} HelperMotion;

typedef struct GuideSpr {
    /* 0x00 */ s16 back;
    /* 0x02 */ s16 dirs;
} GuideSpr;

// Another view of ThrowItem.
typedef struct ThrowView1 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 model;
    /* 0x26 */ s16 hitModel;
    /* 0x28 */ s8 step;
    /* 0x29 */ u8 kind;
    /* 0x2A */ s8 unk_2A;
    /* 0x2B */ s8 unk_2B;
} ThrowView1;

// Another view of ThrowItem.
typedef struct ThrowView2 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 model;
    /* 0x26 */ u16 hitModel;
    /* 0x28 */ s8 step;
    /* 0x29 */ s8 kind;
    /* 0x2A */ char unk_2A[0x1];
    /* 0x2B */ s8 unk_2B;
} ThrowView2;

typedef struct MotionWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} MotionWork;

typedef struct PlayWork {
    /* 0x00 */ s16 dist;
    /* 0x02 */ s16 noteIdx;
    /* 0x04 */ s32 mistakes;
    /* 0x08 */ s8 padNo;
    /* 0x09 */ u8 comLevel;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 note;
    /* 0x0E */ s16 lastNote;
    /* 0x10 */ s32 waitTimer;
} PlayWork;

// Another view of MgPlayerData.
typedef struct BandPlayer {
    /* 0x00 */ char unk_00[0x56];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x47];
    /* 0xA0 */ f32 squashScale;
    /* 0xA4 */ char unk_A4[0x34];
    /* 0xD8 */ MotionWork *motions;
    /* 0xDC */ s32 hitFunc;
    /* 0xE0 */ char unk_E0[0x4];
    /* 0xE4 */ PlayWork *play;
} BandPlayer;

typedef struct NoteInfo {
    /* 0x00 */ s16 dist;
    /* 0x02 */ u16 length;
    /* 0x04 */ s32 idx;
    /* 0x08 */ s16 markNo;
} NoteInfo;

// Another view of NoteInfo.
typedef struct NoteInfo2 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 idx;
    /* 0x08 */ u16 markNo;
} NoteInfo2;

typedef struct StageObjs {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s16 unk_08;
} StageObjs;

typedef struct { u8 note[16][2]; } BandNotes;

typedef struct FrontModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 model2;
} FrontModel;

typedef struct GroupPlace {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 place;
} GroupPlace;

typedef struct {
    /* 0x00 */ Vec3f vel;
    /* 0x0C */ Vec3f rot;
    /* 0x18 */ Vec3f pos;
    /* 0x24 */ s16 mdl;
    /* 0x26 */ s16 hitModel;
    /* 0x28 */ s8 on;
    /* 0x29 */ s8 kind;
    /* 0x2A */ s8 fileNo;
    /* 0x2B */ s8 time;
} ThrowItem;

extern u16 omovlstat;
extern s8 ContStkY[4];
extern u8 omAllPauseF;
extern u16 marioBandstand_IsExitReady;
extern s32 marioBandstand_AudienceFiles[3];
extern s32 marioBandstand_ThrowFiles[5];
extern Vec marioBandstand_PlacePos[4];
extern s32 marioBandstand_InstrumentFiles[4];
extern HelperMotion marioBandstand_HelperMotions[3];
extern Vec marioBandstand_HelperPos[3][2];
extern ComRate marioBandstand_ComRates[4];
extern s8 marioBandstand_Song1Dirs[12];
extern s8 marioBandstand_Song2Dirs[12];
extern s8 marioBandstand_Song3Dirs[12];
extern s8 marioBandstand_BeatNos[32];
extern SongPart1 marioBandstand_Song1Parts[];
extern NoteList marioBandstand_Song1Notes[];
extern SongPart2 marioBandstand_Song2Parts[];
extern NoteList marioBandstand_Song2Notes[];
extern SongPart3 marioBandstand_Song3Parts[];
extern NoteList marioBandstand_Song3Notes[4];
extern s32 marioBandstand_PauseWait;
extern GuidePlace marioBandstand_GuidePos[5];
extern BatonPlace marioBandstand_BatonPos[5];
extern s32 marioBandstand_MarkFiles[5];
extern s32 marioBandstand_FaceFiles[6];
extern FacePlace marioBandstand_FacePos[4];
extern s16 marioBandstand_RowY[4];
extern u16 marioBandstand_RowSprs[4];
extern u16 marioBandstand_RowAnims[4];
extern f32 marioBandstand_BatonX;
extern f32 marioBandstand_BatonY;
extern u8 marioBandstand_Song3MarkNos[32];
extern u16 marioBandstand_GameStep;
extern s16 marioBandstand_StartStep;
extern s16 marioBandstand_EndStep;
extern u16 marioBandstand_SavedFlags;
extern s16 marioBandstand_Timer;
extern s32 marioBandstand_MusicTimer;
extern s32 marioBandstand_ResultStep;
extern s32 marioBandstand_EndTimer;
extern f32 marioBandstand_CurtainRate;
extern f32 marioBandstand_CurtainSpeed;
extern FrontModel marioBandstand_FrontModels[]; // in front of the stage: the curtains, two at the sides and one above
extern s16 marioBandstand_FrontModel6;
extern s16 marioBandstand_ThrowSoundNo;
extern s16 marioBandstand_ThrowNo;
extern s16 marioBandstand_WinnerLights[4];
extern s16 marioBandstand_WinnerLights2[1];
extern f32 marioBandstand_LightScale;
extern s32 marioBandstand_IsLightGrowing;
extern Spectator marioBandstand_Audience[0];
extern WinnerCoin marioBandstand_WinnerCoins[2];
extern s16 marioBandstand_IsWinnerCoinOn;
extern s16 marioBandstand_AudienceStart;
extern s16 marioBandstand_AudienceEnd;
extern s16 marioBandstand_ModelNum;
extern s16 marioBandstand_WinnerNos[4];
extern s16 marioBandstand_WinnerNum;
extern s16 marioBandstand_PlayerCount;
extern u8 marioBandstand_PlayerPlaces[6];
extern s32 marioBandstand_LastDir; // only set
extern s32 marioBandstand_ConductorDir;
extern s32 D_800FD540_MarioBandstand;
extern s32 marioBandstand_ConductorStep;
extern s32 marioBandstand_LastStickDir;
extern s16 marioBandstand_DirMotions[1];
extern s32 marioBandstand_IsInPhrase;
extern s32 marioBandstand_IsBeatOn;
extern s16 marioBandstand_GuideMark1;
extern s16 marioBandstand_GuideMark2;
extern s16 marioBandstand_GuideMark3;
extern NoteList *marioBandstand_SongNotes;
extern PhraseEnd *marioBandstand_SongEnds[4];
extern u8 *marioBandstand_SongStarts[4];
extern s8 *marioBandstand_SongDirs;
extern Part marioBandstand_Parts[1]; // the conductor and the three instruments
// 0x8000 plays, 0x4000 is over, 0x2000 has started, 0x1000 shows the notes, 0x800 in a phrase of the conductor
extern s32 marioBandstand_SongFlags;
extern s32 marioBandstand_WasPaused;
extern s32 marioBandstand_SongNo;
extern s16 marioBandstand_MarkAnims[4];
extern s16 marioBandstand_LineAnim;
extern s16 marioBandstand_ScoreSprs[4];
extern s16 marioBandstand_LineSpr;
extern GuideSpr marioBandstand_GuideSprs;
extern s16 marioBandstand_BatonSpr;
extern s16 marioBandstand_FaceSpr;
extern s32 D_800FD6B4_MarioBandstand;
extern s8 marioBandstand_BeatNo;
extern u8 D_800FD6B9_MarioBandstand;
extern omObjData *marioBandstand_PlayerObjs[4];
extern s16 marioBandstand_SprModels[];
extern s16 marioBandstand_PlaceCharacters[4];
extern StageObjs marioBandstand_StageObj;
extern s16 marioBandstand_NoteNums[2];
extern s16 marioBandstand_ShadowModel;
extern omObjData *marioBandstand_ThrowObj;
extern omObjData *marioBandstand_ScoreObj;
extern GroupPlace marioBandstand_Places[4];

s32 HuSndMusStateGet(void);
void HuSndMusPause(void);
void HuSndMusResume(s16);
void HuSndMusChannelGet(u8, s32);
s32 HmfSprModelLink(s16, u8);
s32 Hu3DMotionCopy(s16, s16);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
void Hu3DModelHookSet(s16, s16, s32);
void MgModelVtxBufCopy(s16);
s32 HuTexSearchByName(void);
void HuAudFXPitchSet(s16, s16);
s32 omVibrate(s16, s16, s16, s16);
void marioBandstand_StartMain(void);
void marioBandstand_EndMain(void);
void marioBandstand_ExitCheck(void);
void marioBandstand_StageCreate(void);
void marioBandstand_ThrowSoundPlay(void);
s32 marioBandstand_AudienceCreate(omObjData *obj, s32 modelNo);
void marioBandstand_AudienceShow(void);
void marioBandstand_AudienceHide(void);
void marioBandstand_StageInit(omObjData *obj);
void marioBandstand_StageMain(omObjData *obj);
void marioBandstand_AudienceStateSet(s32 state);
void marioBandstand_StageSet(s32 kind);
s32 marioBandstand_ResultSet(void);
void marioBandstand_WinnerLightMain(void);
void marioBandstand_WinnerLightColorSet(s16 modelId);
s32 marioBandstand_WinnerShow(s32 kind);
void marioBandstand_WinnerCoinCreate(void);
void marioBandstand_WinnerCoinMain(void);
void marioBandstand_ThrowInit(omObjData *obj);
void marioBandstand_ThrowPlayerMain(ThrowItem *item);
void marioBandstand_ThrowStageMain(ThrowItem *item);
void marioBandstand_ThrowFree(omObjData *obj);
void marioBandstand_ThrowMain(omObjData *obj);
void marioBandstand_ThrowStart(f32 x, f32 y, f32 z, s32 kind);
void marioBandstand_PlayerCreate(void);
void marioBandstand_PlayerInit(omObjData *obj);
s32 marioBandstand_HelperCreate(omObjData *obj, s32 modelNo);
s32 marioBandstand_StickDirGet(omObjData *obj);
void marioBandstand_ConductorMotionMain(omObjData *obj);
void marioBandstand_PlayerMotionSet(omObjData *obj, s32 motionNo, s32 isSlow);
void marioBandstand_PlayerMotionMain(omObjData *obj);
void marioBandstand_PlayerMain(omObjData *obj);
s32 marioBandstand_ComButtonGet(omObjData *obj, s32 note, s32 dist);
s32 marioBandstand_ComStickGet(omObjData *obj, s32 note, s32 dist);
void marioBandstand_ScoreCreate(void);
void marioBandstand_SongStart(void);
void marioBandstand_SongMain(void);
s32 marioBandstand_NoteGet(s32 place, NoteInfo *out);
void marioBandstand_ScoreSprInit(void);
void marioBandstand_ScoreSprKill(void);
void marioBandstand_BatonMain(omObjData *obj);
void marioBandstand_ScoreMain(omObjData *obj);
void marioBandstand_GuideInit(void);
void marioBandstand_ScoreInit(omObjData *obj);
void marioBandstand_GuideDirSet(s32 dir);
void marioBandstand_GuideBeatSet(s32 beat);
s32 marioBandstand_SongFlagGet(s32 flags);
void marioBandstand_NoteMarkSet(s32 place, NoteInfo2 *noteInfo);
s32 marioBandstand_SprModelAdd(omObjData *obj, s32 file, u16 attr, u8 layer, s16 modelNo, s16 fileNo);

#endif
