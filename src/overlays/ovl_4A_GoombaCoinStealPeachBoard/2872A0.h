#include "common.h"

void goombaCoinStealPeachBoard_Main(void);
void goombaCoinStealPeachBoard_ModelInit(void);
void goombaCoinStealPeachBoard_BackInit(void);
void goombaCoinStealPeachBoard_ExitCheck(omObjData*);
void goombaCoinStealPeachBoard_SprInit(void);
void goombaCoinStealPeachBoard_SprClose(void);
void goombaCoinStealPeachBoard_ExitWait(void);
void goombaCoinStealPeachBoard_ModelKill(void);
void goombaCoinStealPeachBoard_BackKill(void);
extern s32 goombaCoinStealPeachBoard_SprGroup;
extern s16 goombaCoinStealPeachBoard_SprGroupNo[1]; // the lower half of SprGroup
extern s32 goombaCoinStealPeachBoard_SprAnim;
extern s16 goombaCoinStealPeachBoard_SprAnimNo; // the lower half of SprAnim
void MBSprSlotInit(void);
extern Vec3f goombaCoinStealPeachBoard_GoombaPos;
extern Vec3f goombaCoinStealPeachBoard_PlayerPos;
extern s32* goombaCoinStealPeachBoard_PlayerMotions[];
extern Object* goombaCoinStealPeachBoard_GoombaModel;
extern Object* goombaCoinStealPeachBoard_PlayerModel;

extern Object* goombaCoinStealPeachBoard_OwnerMarkModel;
extern Object* goombaCoinStealPeachBoard_SeedModels[];
extern omObjData *goombaCoinStealPeachBoard_SeedObjs[];
extern Object* goombaCoinStealPeachBoard_GoombaModel;
extern Object* goombaCoinStealPeachBoard_PlayerModel;

extern Object *goombaCoinStealPeachBoard_PlantModel;
extern s32 goombaCoinStealPeachBoard_IsMapRequested;
extern Vec3f goombaCoinStealPeachBoard_PlantPos;
extern Vec3f goombaCoinStealPeachBoard_OwnerMarkPos;
extern u8 goombaCoinStealPeachBoard_ComChanceTblEasy[];
extern u8 goombaCoinStealPeachBoard_PlayerNo; // the player of this scene
extern s32 goombaCoinStealPeachBoard_SprSlotNo;
extern u8 goombaCoinStealPeachBoard_ComChanceTbl[];
extern s32 goombaCoinStealPeachBoard_PlantMotions[];
