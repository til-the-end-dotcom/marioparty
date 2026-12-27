#include "common.h"

void whackAPlant_GameMain(void);
void whackAPlant_StartMain(void);
void whackAPlant_ResultMain(void);
void whackAPlant_PlayerMain(omObjData *);
void whackAPlant_CounterMain(omObjData* arg0);
void whackAPlant_OvlReturn(s32);

extern u16 whackAPlant_WaveNo;
extern u16 whackAPlant_CoinAnim;
extern u16 whackAPlant_FlashAnim;
extern s16 whackAPlant_CoinSprite[];
extern s16 whackAPlant_FlashSprite[];
extern s8 whackAPlant_CoinUseF[];
// Plants of this wave that are still out and not hit.
extern u16 whackAPlant_PlantNum;
extern f32 omOutViewDataSingle[];
extern Vec3f whackAPlant_CameraUp;
extern u16 whackAPlant_EndF;
extern s16 whackAPlant_DigitSprite;
extern u16 whackAPlant_TensSprite;
extern u16 whackAPlant_OnesSprite;
extern s16 whackAPlant_CoinIcon;
extern u16 whackAPlant_CoinIconSprite;
extern omObjData* MgFloorObjs[];
// 0 = start, 1 = game, 2 = result.
extern u16 whackAPlant_GameState;
extern s16 gNumOfControllers;
extern u16 whackAPlant_OpeningTime;
extern f32 whackAPlant_OpeningAngle;
extern f32 whackAPlant_OpeningDist;
extern f32 whackAPlant_OpeningPosY;
extern f32 whackAPlant_OpeningTargetY;
extern omObjData* whackAPlant_StageObj;
// The second entry is HitNum.
extern s16 whackAPlant_StartState[2];
// y of CameraTarget.
extern f32 whackAPlant_CameraTargetY;
extern Vec3f whackAPlant_CameraPos;
extern u16 whackAPlant_TurnTime;
// Played for Minigame Island.
extern s16 whackAPlant_IslandF;
extern s16 whackAPlant_ResultState;
extern u16 whackAPlant_ExitTime;
extern u16 whackAPlant_PipeSeWait;
