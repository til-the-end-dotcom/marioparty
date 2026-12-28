#include "common.h"

// Overlay that is called next, -1 = back.
extern s32 gameModeOverworld_NextOvl;
extern u8 gameModeOverworld_NextOvlEvt;
// 0 = start, 1 = the player can choose, 2 = the camera moves, 3 = a question is open, 4 = the overlay ends.
extern s16 gameModeOverworld_Mode;
// Always 0.
extern s16 gameModeOverworld_ExitF;
// This is the first visit after that.
extern u8 gameModeOverworld_StarStealF;
extern f32 D_800FA1D8_GameModeOverworld;
extern s8 ContStkY[];
extern s16 ContBtn[];
extern u8 HuWinPauseF;
extern s16 D_800ED144;
extern s8 omSysPauseEnableFlag;
extern s16 gameModeOverworld_Mode;
extern s16 gameModeOverworld_ExitF;
// Second camera.
extern Vec3f gameModeOverworld_SubCenter;
extern Vec3f gameModeOverworld_SubCRot;
extern f32 gameModeOverworld_SubCZoom;
extern s16 gameModeOverworld_SelPlace;
extern s32 gameModeOverworld_NextOvl;
extern u8 gameModeOverworld_CursorOnF;
extern u8 gameModeOverworld_NextOvlEvt;
// Bowser has stolen the stars.
extern u8 gameModeOverworld_StarStolenF;
extern u8 gameModeOverworld_StarStealF;
// The player has got the stars back.
extern u8 gameModeOverworld_EternalStarF;

void gameModeOverworld_ExitWatch(omObjData*);
void gameModeOverworld_VillageMain(void);
void gameModeOverworld_OutView(omObjData*);
void gameModeOverworld_ExitMain(void);
