// Mario Bandstand, shared by its files.
#include "common.h"

void marioBandstand_StageCreate(void);
void marioBandstand_PlayerCreate(void);
void marioBandstand_ScoreCreate(void);
void marioBandstand_CameraSet(f32, f32, f32, f32, f32, f32, f32);
extern u16 omovlstat;
extern s16 marioBandstand_StartStep;
extern u16 marioBandstand_SavedFlags; // omovlstat from before the minigame
extern s16 marioBandstand_ShadowModel;
extern void marioBandstand_GameInit(omObjData*);
extern void marioBandstand_ExitCheck(void);
extern void marioBandstand_SongMain(void);
extern s16 marioBandstand_SprModels[];
extern void marioBandstand_GameMain(void);
void marioBandstand_StartMain(void);
void marioBandstand_EndMain(void);
s32 marioBandstand_SongFlagGet(s32);
extern u8 omOvlChangeF;
extern u16 marioBandstand_GameStep;
extern s16 marioBandstand_EndStep;
