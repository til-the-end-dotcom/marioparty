#ifndef _UNUSEDMINIGAME1_H_
#define _UNUSEDMINIGAME1_H_

#include "common.h"

extern s32 unusedMinigame1_RandSeed;

s32 unusedMinigame1_RandStep(u32 seed);
void unusedMinigame1_MtxVecMult(f32 (*mtx)[4], Vec *pos, Vec *out);
void unusedMinigame1_RandNext(void);
void unusedMinigame1_CameraSet(f32 zoom, f32 centerX, f32 centerY, f32 centerZ, f32 rotX, f32 rotY, f32 rotZ);
void unusedMinigame1_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos);

// The texture files of a partner.
typedef struct PartnerFiles {
    /* 0x00 */ s32 body1;
    /* 0x04 */ s32 body2;
    /* 0x08 */ s32 arm;
    /* 0x0C */ s32 face;
    /* 0x10 */ s32 faceGlad;
    /* 0x14 */ s32 faceSad;
} PartnerFiles;

// The files of a character.
typedef struct TexSize {
    /* 0x00 */ s16 w;
    /* 0x02 */ u16 h;
} TexSize;

typedef struct Partner {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 speedX;
    /* 0x10 */ f32 speedY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ f32 groundY;
    /* 0x1C */ u16 flags;
    /* 0x1E */ s16 faceAnim;
    /* 0x20 */ s16 tearsAnim;
    /* 0x22 */ char unk_22[0x2];
    /* 0x24 */ u16 sprite;
    /* 0x26 */ s16 spriteX;
    /* 0x28 */ s16 spriteY;
    /* 0x2A */ u16 spriteAlpha;
    /* 0x2C */ u8 effStep;
    /* 0x2D */ u8 effTimer;
    /* 0x2E */ u8 effFrame;
    /* 0x2F */ s8 effCount;
} Partner;

typedef struct YoshiWork {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 tongueScale;
    /* 0x10 */ f32 tongueX;
    /* 0x14 */ s32 time;
    /* 0x18 */ s16 flags;
    /* 0x1A */ s16 babyAnim;
    /* 0x1C */ s16 tearsAnim;
    /* 0x1E */ char unk_1E[0x2];
    /* 0x20 */ u8 playerNo;
    /* 0x21 */ u8 color;
    /* 0x22 */ s8 chr;
    /* 0x23 */ s8 port;
} YoshiWork;

typedef struct LinkModels {
    /* 0x00 */ s16 shadow;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 tongue;
} LinkModels;

extern f32 MgAccelDiv;
extern u8 omOvlChangeF;
extern u16 ContBtn[4];
extern u16 unusedMinigame1_IsExit;
extern Vec unusedMinigame1_PartnerPos[4];
extern PartnerFiles unusedMinigame1_PartnerFiles[5];
extern f32 unusedMinigame1_RiderScaleY[6];
extern s32 unusedMinigame1_TongueTexNames[5];
extern u8 unusedMinigame1_BabyAnimBanks[8];
extern Vec unusedMinigame1_PlayerPos[5];
extern const char unusedMinigame1_TongueTexName0[12];
extern f32 unusedMinigame1_CameraSpeed;
extern f32 unusedMinigame1_CameraAccel;
extern f32 unusedMinigame1_TongueSpeed;
extern u16 unusedMinigame1_GameStep;
extern u16 unusedMinigame1_StartStep;
extern u16 unusedMinigame1_EndStep;
extern u16 unusedMinigame1_UnusedTimer; // counts down from 30 again and again, not used
extern u16 unusedMinigame1_CameraTimer;
extern u16 unusedMinigame1_CameraStep;
extern s16 unusedMinigame1_EffSoundPlayer; // only the first partner plays the sound
extern s16 unusedMinigame1_FallSoundPlayer; // only the first partner plays the sound
extern s32 unusedMinigame1_PartnerNo;
extern s32 unusedMinigame1_PartnerColorNo;
extern s16 unusedMinigame1_PartnerShadowModel; // the other partners link to this model
extern TexSize unusedMinigame1_StageTexSize;
extern f32 unusedMinigame1_StageTexScroll;
extern s16 unusedMinigame1_StageTexModel;
extern s16 unusedMinigame1_EffSprGroup;
extern s16 unusedMinigame1_TongueTexModel; // a hidden model that has the textures for all tongues
extern s32 unusedMinigame1_ColorNo;
extern s16 unusedMinigame1_ModelNos[1];
extern s16 unusedMinigame1_TongueTexModel2; // the same again, not used
extern s16 D_800F9468_UnusedMinigame1;
extern s16 unusedMinigame1_PlayerNo; // the player who is created
extern s16 unusedMinigame1_StartSoundF;
extern s16 unusedMinigame1_NoTearsAnim;
extern omObjData *unusedMinigame1_StageObj;
extern omObjData *unusedMinigame1_PartnerObjs[4];
extern s16 unusedMinigame1_TearsAnim;
extern s8 unusedMinigame1_ColorOrder[6];
extern omObjData *unusedMinigame1_PlayerObjs[4];
extern s16 unusedMinigame1_BabyAnim;
extern f32 unusedMinigame1_TongueScale;
extern LinkModels unusedMinigame1_LinkModels; // the models that all players share

s32 Hu3DMotionCopy(s16, s16);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
void Hu3DModelTexReplace(s16, s32, s32);
void Hu3DModelObjTexScrollSet(s16, s32, f32, u16, s32, s32, s32);
void Hu3DModelHookSet(s16, s16, s32);
void MgModelVtxBufCopy(s16);
s32 HmfAnimLink(s32, u16, s32, s32);
void HmfAnimBankSet(s16, u8);
void HmfAnimKill(s16);
void unusedMinigame1_ColorShuffle(void);
void unusedMinigame1_GameInit(omObjData *obj);
void unusedMinigame1_GameMain(omObjData *obj);
s32 unusedMinigame1_CameraIntroMain(void);
void unusedMinigame1_StartMain(void);
void unusedMinigame1_EndMain(void);
void unusedMinigame1_ExitCheck(void);
void unusedMinigame1_StageCreate(void);
void unusedMinigame1_StageMain(omObjData *obj);
void unusedMinigame1_StageInit(omObjData *obj);
void unusedMinigame1_PartnerInit(omObjData *obj);
void unusedMinigame1_PartnerFall(omObjData *obj);
void unusedMinigame1_PartnerEffMain(omObjData *obj);
void unusedMinigame1_PartnerMain(omObjData *obj);
void unusedMinigame1_PlayerInit(omObjData *obj);
void unusedMinigame1_PlayerCreate(void);
void unusedMinigame1_ResultExec(void);
void unusedMinigame1_ResultShow(omObjData *obj);
void unusedMinigame1_PlayerMain(omObjData *obj);
s32 unusedMinigame1_ComMain(omObjData *obj);
s32 unusedMinigame1_RiderMotionCheck(void);

#endif
