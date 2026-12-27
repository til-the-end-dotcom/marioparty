#include "common.h"

void koopaStartBonus_ExitWait(void);
void koopaStartBonus_ModelKill(void);
void koopaStartBonus_BackKill(void);
void koopaStartBonus_ModelInit(void);
void koopaStartBonus_BackInit(void);
void koopaStartBonus_Main(void);
void koopaStartBonus_ExitCheck(omObjData*);

extern u8 koopaStartBonus_BoardNo;
extern u8 koopaStartBonus_PlayerNo; // the player of this scene
extern Vec3f koopaStartBonus_KoopaLeavePos;
extern Object* koopaStartBonus_KoopaModel;
extern Object* koopaStartBonus_PlayerModel;
