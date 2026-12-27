#include "common.h"

typedef struct unkHammerDropStruct {
    char unk_00[0x38];
    s32 unk_38;
    f32 unk_3C;
} unkHammerDropStruct;

void MgPlayerThrow(omObjData*, s32);
void MgPlayerEffectPlay(omObjData*, s32, f32, f32, f32, s32, f32);
void MgPlayerSquashStart(omObjData*, s32);
void omVibrate(s16, s32, s32, s32);

void func_800F67BC_HammerDrop(void);
void func_800F7D28_HammerDrop(void);
void func_800F8508_HammerDrop(void);
void func_800F9350_HammerDrop(void);
void func_800F7488_HammerDrop(omObjData* arg0);
void func_800F74A4_HammerDrop(omObjData* arg0);
void func_800F74C0_HammerDrop(omObjData* arg0);
void func_800F74DC_HammerDrop(omObjData* arg0);
void func_800FA2D8_HammerDrop(void);
void func_800FA2E0_HammerDrop(void);
void func_800F6ADC_HammerDrop(void);
void func_800FB050_HammerDrop(void);
void func_800F6848_HammerDrop(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void func_800F6814_HammerDrop(void);
void func_800F690C_HammerDrop(omObjData* arg0);
void func_800F6A54_HammerDrop(omObjData* arg0);
void func_800F6AF8_HammerDrop(omObjData* arg0, s32 arg1);

extern f32 MgJumpSpeed;
extern f32 MgSpeedMax;
extern s32 MgSpeedWalk;
extern omObjData* D_800FB998_HammerDrop[];
extern s32 D_800FB6A0_HammerDrop;
extern s16 ContBtn[];
//extern s8 ContStkX[];
extern s8 ContStkY[];
extern f32 MgFloorPushX;
extern s32 MgHitList;
extern s16 MgObjNum;
extern u16 mgBlinkHoldCnt;
extern f32 MgFloorPushZ;
extern s32 D_800FB5C0_HammerDrop;
extern s32 D_800FB6A4_HammerDrop;
extern s32 D_800FB6C4_HammerDrop;
extern s32 D_800FB6C8_HammerDrop;
extern s32 D_800FB988_HammerDrop;
extern s32 D_800FB98C_HammerDrop;
extern u16 omSysExitReq;
extern f32 D_800FB6CC_HammerDrop;
extern omObjData* MgFloorObjs[];
