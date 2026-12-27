#include "common.h"

extern s8 HmfPauseF;
extern f32 bowserVisitYoshiBoard_ExplodeSwing;
extern f32 bowserVisitYoshiBoard_ExplodeShrink;
extern f32 bowserVisitYoshiBoard_ExplodeSpread;
extern Object* bowserVisitYoshiBoard_TubeModel;

void bowserVisitYoshiBoard_Main(void);
void bowserVisitYoshiBoard_ModelInit(void);
void bowserVisitYoshiBoard_BackInit(void);
void bowserVisitYoshiBoard_ExitCheck(omObjData *obj);

extern Vec3f bowserVisitYoshiBoard_BowserPos;
extern Vec3f bowserVisitYoshiBoard_TubePosTbl[3];
extern Vec3f bowserVisitYoshiBoard_PlayerPos;
extern u8 bowserVisitYoshiBoard_PlayerNo; // the player of this scene
extern Object *bowserVisitYoshiBoard_BowserModel;
extern Object *bowserVisitYoshiBoard_PlayerModel;
extern omObjData *bowserVisitYoshiBoard_TubeObj;
