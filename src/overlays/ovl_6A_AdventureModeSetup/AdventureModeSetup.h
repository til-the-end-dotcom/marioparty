#include "common.h"

// Two values of SetupResult that lie next to each other: firstPad and playerNum, or board and turnType.
typedef struct SetupPair {
    /* 0x00 */ s32 first;
    /* 0x04 */ s32 second;
} SetupPair;

typedef struct DialMainWork {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ s32 selected;
    /* 0x1C */ s32 shown;
    /* 0x20 */ char unk20[4];
    /* 0x24 */ f32 swing;
    /* 0x28 */ f32 height;
    /* 0x2C */ f32 angle;
    /* 0x30 */ char unk30[4];
    /* 0x34 */ f32 speed;
    /* 0x38 */ f32 accel;
    /* 0x3C */ f32 delay;
} DialMainWork;

extern s8 omSysPauseEnableFlag;
extern u8 omAllPauseF;

extern board_overlay_entrypoint adventureModeSetup_EntryTbl[];
extern s32 adventureModeSetup_CharMoveTbl[][8];
extern s32 adventureModeSetup_CharInitNum;
extern s32 adventureModeSetup_CursorInitNum;
extern s32 adventureModeSetup_HandicapInitNum;
extern s32 adventureModeSetup_CameraTime;
extern f32 adventureModeSetup_CameraSpeedY;
extern Vec3f adventureModeSetup_CameraOfs;
extern Vec3f adventureModeSetup_CameraOfsStep;
extern f32 adventureModeSetup_StarAngle;
extern f32 adventureModeSetup_ArrowScale;
extern f32 adventureModeSetup_ArrowAngle;
extern f32 adventureModeSetup_ArrowAngleStep;
extern f32 adventureModeSetup_ArrowPosX;
extern f32 adventureModeSetup_HandicapScale[];
extern s32 adventureModeSetup_ExitF;
// 1 = back to the village, 0 = the game starts.
extern s32 adventureModeSetup_ExitBackF;
// The six characters. The seventh entry is GuideObj.
extern omObjData* adventureModeSetup_CharObj[];
// 0 = new game, 1 = rules of the game, 2 = saved game, 3 = Mini-Game Stadium.
extern s32 adventureModeSetup_Mode;
extern omObjData* adventureModeSetup_PipeObj;
// Koopa Troopa, or the one who takes the same part for Mini-Game Stadium.
extern omObjData* adventureModeSetup_GuideObj;
extern omObjData* adventureModeSetup_PlayerNumObj;
extern omObjData* adventureModeSetup_CharSelectObj;
extern omObjData* adventureModeSetup_PanelObj[];
extern omObjData* adventureModeSetup_MapObj;
extern omObjData* adventureModeSetup_DialObj;
extern omObjData* adventureModeSetup_CursorObj[];
extern omObjData* adventureModeSetup_ComLevelObj[];
extern omObjData* adventureModeSetup_HandicapObj[];
extern omObjData* adventureModeSetup_ArrowObj;
extern omObjData* adventureModeSetup_StarObj;
extern Vec3f adventureModeSetup_CameraPos;
// y of CameraPos.
extern Vec3f adventureModeSetup_CameraPosY;
extern Vec3f adventureModeSetup_CameraTarget;
// y of CameraTarget.
extern Vec3f adventureModeSetup_CameraTargetY;
extern Vec3f adventureModeSetup_CameraUp;
// Work of the six characters and the guide, 0x6C bytes each.
extern HuCamera* adventureModeSetup_CharWorkTbl;
// Field swing of the first entry in CharWorkTbl.
extern void* adventureModeSetup_CharSwing;
extern HuCamera* adventureModeSetup_MapWork;
// Field at 0x38 of MapWork.
extern f32 adventureModeSetup_MapSwing;
extern DialMainWork adventureModeSetup_DialWork;
// Field swing of DialWork.
extern f32 adventureModeSetup_DialSwing;
// Field height of DialWork.
extern f32 adventureModeSetup_DialHeight;
extern void* adventureModeSetup_HandicapWorkTbl;
// What was chosen. charNo has the characters of the players first, then those of the computer.
typedef struct SetupResult {
/* 0x00 */ s32 padF[4];
/* 0x10 */ s32 firstPad;
/* 0x14 */ s32 playerNum;
/* 0x18 */ s32 charNo[4];
/* 0x28 */ s32 unk_28;
/* 0x2C */ s32 board;
/* 0x30 */ s32 turnType;
/* 0x34 */ s32 handicap[4];
} SetupResult;

extern SetupResult adventureModeSetup_Result;
// firstPad and playerNum of Result.
extern SetupPair adventureModeSetup_FirstPad;
// playerNum of Result.
extern s32 adventureModeSetup_PlayerNum;
// charNo of Result.
extern s32 adventureModeSetup_PlayerChar[];
// board and turnType of Result.
extern SetupPair adventureModeSetup_BoardNo;
// turnType of Result: 0 to 2 for the three numbers of turns, -1 = back, 1000 = start again.
extern void* adventureModeSetup_TurnType;
extern u16 adventureModeSetup_TurnTypeLow;
// handicap of Result.
extern void* adventureModeSetup_Handicap;
extern s16 adventureModeSetup_MesWin;
// Message that MesMain shows next, -1 = none.
extern s32 adventureModeSetup_MesNext;
extern s32 adventureModeSetup_MesCloseReq;
extern s32 adventureModeSetup_MesOpenReq;
// Message that TurnMesMain shows next, -1 = none.
extern s32 adventureModeSetup_TurnMesNext;
extern s32 adventureModeSetup_TurnMesReadyF;
extern s32 adventureModeSetup_TurnMesOpenF;
extern void* adventureModeSetup_TurnMesNum;
extern MBSprSet* adventureModeSetup_SaveInfoSpr;
extern u16 adventureModeSetup_PipeTexSize[];     // seems wrong... used as u16, s16*
extern s16 adventureModeSetup_PipeTexHeight;
extern f32 adventureModeSetup_PipeScrollX;
extern f32 adventureModeSetup_PipeScrollY;
extern f32 adventureModeSetup_PipeScrollSpeed;
extern Object* adventureModeSetup_StarModel;
extern void* adventureModeSetup_StarTrail;
extern f32 adventureModeSetup_StarPosY;
extern u16 adventureModeSetup_ComLevelAnim[];
extern u16 adventureModeSetup_HandicapAnim[];
extern omObjData* adventureModeSetup_MainObj;

f32 HuAngleWrap(f32);
void MBModelClose(void);
void MBTrailPieceStop(void);
void MBSprSetInit(void);
void MBSprSetCloseAll(void);
void RepeatVibrator(s16, s16, s16, s16);
void HuVecNormalize(Vec3f*);

void adventureModeSetup_Init(void);
void adventureModeSetup_PipeCreate(void);
void adventureModeSetup_CameraUpdate(void);
void adventureModeSetup_MainInit(omObjData*);
void adventureModeSetup_Main(omObjData*);
void adventureModeSetup_ExitCheck(void);

void adventureModeSetup_PlayerWorkInit(omObjData*);
void adventureModeSetup_MesMain(void);
void adventureModeSetup_TurnMesMain(void);
s32 adventureModeSetup_GuideSwingCheck(s32 arg0);
void adventureModeSetup_GuideMain(void);
void adventureModeSetup_CameraMain(omObjData*);
void adventureModeSetup_GuideObjMain(omObjData*);
void adventureModeSetup_StarMain(omObjData*);
void adventureModeSetup_StarInit(omObjData*);
void adventureModeSetup_CharSelectMain(void);
void adventureModeSetup_CharMain(omObjData*);
void adventureModeSetup_CharInit(omObjData*);
void adventureModeSetup_CharCreate(void);
void adventureModeSetup_PanelMain(omObjData*);
void adventureModeSetup_PanelInit(omObjData*);
void adventureModeSetup_PlayerNumMain(void);
void adventureModeSetup_PlayerNumCreate(void);
void adventureModeSetup_MapSelectMain(void);
void adventureModeSetup_MapMain(omObjData*);
void adventureModeSetup_MapCreate(void);
void adventureModeSetup_ResultSet(void);
void adventureModeSetup_DialMain(void);
void adventureModeSetup_DialInit(omObjData*);
void adventureModeSetup_DialCreate(void);
void adventureModeSetup_CursorMain(omObjData*);
void adventureModeSetup_CursorInit(omObjData*);
void adventureModeSetup_CursorCreate(void);
void adventureModeSetup_ComLevelAnimInit(omObjData*);
void adventureModeSetup_ComLevelInit(omObjData*);
void adventureModeSetup_ComLevelCreate(void);
void adventureModeSetup_HandicapMain(omObjData*);
void adventureModeSetup_HandicapAnimInit(omObjData*);
void adventureModeSetup_HandicapInit(omObjData*);
