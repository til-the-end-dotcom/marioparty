#include "common.h"

void pipeMaze_Main(omObjData *arg0);
void pipeMaze_CameraInit(void);
void pipeMaze_StageCreate(void);
void pipeMaze_TreasureCreate(void);
void pipeMaze_PlayerCreate(void);
void pipeMaze_ComPipeRight(void);
void pipeMaze_ComPipeWrong(void);
void pipeMaze_TreasureInit(omObjData *arg0);
void pipeMaze_ComPipeRandom(void);

extern s8 omSysPauseEnableFlag;
extern s32 pipeMaze_ChestState;
extern s32 pipeMaze_BridgeModelNum;
extern s32 pipeMaze_BridgeNum;
extern s32 pipeMaze_BridgeColumn[];
extern s32 pipeMaze_BridgeRow[];
extern s16 pipeMaze_BridgeModel[];
extern s16 pipeMaze_PlayerNum;
// 0 = start, 1 = game, 2 = result, 3 = end.
extern s32 pipeMaze_GameState;
extern u8 pipeMaze_ComMoveNum;
extern s32 pipeMaze_ComType;
extern omObjData* MgObjs[];
extern u16 MgObjNum;
extern omObjData *pipeMaze_TreasureObj;
