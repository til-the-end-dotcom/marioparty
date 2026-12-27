#include "common.h"
#include "engine/process.h"
#include "spaces.h"

s16 mb8_ComSelEven(void);
s16 mb8_ComSel01(void);
s16 mb8_ComSel02(void);
s16 mb8_ComSel03(void);
s16 mb8_ComSel10(void);
s16 mb8_ComSel12(void);
s16 mb8_ComSel13(void);
s16 mb8_ComSel20(void);
s16 mb8_ComSel21(void);
s16 mb8_ComSel23(void);
s16 mb8_ComSel30(void);
s16 mb8_ComSel31(void);
s16 mb8_ComSel32(void);

void mb8_ComFork1Sel(void);
void mb8_ComFork2Sel(void);
void mb8_ComFork3Sel(void);
void mb8_ComFork4Sel(void);
void mb8_ComFork5Sel(void);
void mb8_WarpPass(void);
void mb8_BowserPass(void);
void mb8_BowserReturn(void);
void mb8_HappeningStop(void);
void mb8_HappeningReturn(void);
void mb8_Fork1Proc(void);
void mb8_Fork2Proc(void);
void mb8_Fork3Proc(void);
void mb8_Fork4Proc(void);
void mb8_Fork5Proc(void);
void mb8_Link18Masu2(void);
void mb8_Link7(void);
void mb8_BooPass(void);
void mb8_StarMasuPass(void);
void mb8_StarMasuStop(void);

// Offset of an icon on the map.
typedef struct MB8IconOfs {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} MB8IconOfs; // sizeof 4

// A fork.
typedef struct MB8Fork {
    /* 0x00 */ s16 *arrowTbl;
    /* 0x04 */ DecisionTreeNonLeafNode *comTree;
    /* 0x08 */ s16 link0;
    /* 0x0A */ s16 link1;
} MB8Fork; // sizeof 0xC

// The figure that talks when a star was won.
typedef struct MB8Talk {
    /* 0x00 */ Object *obj;
    /* 0x04 */ Process *process;
    /* 0x08 */ s16 win;
    /* 0x0A */ s16 posY;
} MB8Talk; // sizeof 0xC

extern s16 mb8_WarpMasuTbl[];
extern s16 D_800ED156;
extern s16 D_800ED158[];

extern s16 D_800ED172;
extern Vec3f mb8_TalkCamPos;
extern Vec3f mb8_TalkCamTarget;
extern Vec3f mb8_TalkCamUp;
extern Vec3f mb8_TalkCamScale;
extern Vec3f mb8_TalkCamTrans;
extern f32 mb8_TalkCamTransY; // TalkCamTrans.y
extern s16 mb8_BabyBowserPosMasuTbl[];
extern Object* mb8_BabyBowserBaseObj;
extern Object* mb8_BabyBowserObj[];
extern Object* mb8_BooBaseObj;
extern Object* mb8_BooObj[];
extern Object* mb8_BowserObj;
extern s32 mb8_HelpWin1;
extern s32 mb8_HelpWin2;
extern s32 mb8_HelpWin3;
extern s32 mb8_HelpWin4;
extern s16 mbPlayerBtnF;

void mb8_StartOvl(void);
void mb8_SaveInitOvl(void);
void mb8_MainOvl(void);
void mb8_ReturnOvl(void);
void mb8_NextStarOvl(void);

Object* mb8_WarpObjCreate(s16);
void mb8_WarpObjKill(Object*);
s32 mb8_ComWarp1Get(void);
s32 mb8_ComWarp2Get(void);
void mb8_ComForkSel(s32, s32);
void mb8_NextStarProc(void);
void mb8_BoardInit(void);
s16 mb8_BabyBowserMasuGet(void);
s16 mb8_StarMasuCheck(s16);
void mb8_ForkExec(MB8Fork*);
void mb8_HelpWinOpen(void);
void mb8_HelpWinClose(void);
void mb8_WarpExec(void);
void mb8_WarpObjAppear(Object*);
void mb8_WarpObjVanish(Object*);
s32 mb8_ComWarp9Get(void);
s32 mb8_ComWarp10Get(void);
s32 mb8_ComWarp7Get(void);
s32 mb8_ComWarp8Get(void);
s32 mb8_ComWarp5Get(void);
s32 mb8_ComWarp6Get(void);
s32 mb8_ComWarp3Get(void);
s32 mb8_ComWarp4Get(void);
void mb8_BooCreate(s16);
void mb8_BabyBowserCreate(s16);
MB8Talk* mb8_TalkCreate(s32*);
void mb8_TalkKill(MB8Talk*);
void mb8_TalkJump(MB8Talk*);
void mb8_StarFlagClear(void);
void mb8_StarNext(void);
void mb8_StarMasuInit(void);
void mb8_BabyBowserInit(void);
void mb8_BooInit(void);
void mb8_BowserInit(void);
void mb8_WarpUsedClear(void);
void mb8_TalkCameraSet(void);
void mb8_TalkCameraProc(void);
