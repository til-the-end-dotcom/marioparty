#include "common.h"

extern s8 MgKnockbackF;
extern f32 MgAccelDiv;
extern s32 MgFallSpeedStart;
extern omObjData* MgObjs[];
extern u16 MgObjNum;
extern omObjData* MgFloorObjs[];
extern omObjData* MgPlayerObjs[];
extern f32 D_800F33F0;
extern u32 D_800F9494_TestingRoom;
extern s32 D_800F9498_TestingRoom;
extern u32 D_800F949C_TestingRoom;
extern s32 D_800F94A0_TestingRoom;
extern s16 ContBtn[];

void func_800F72DC_TestingRoom(void*, s32, s32, s32, f32, f32, f32);
typedef struct unkStructSize14 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char unk_0C[8];
} unkStructSize14; //sizeof 0x14

extern unkStructSize14 D_800C59AC[]; // CharFileNoTbl from its second member
extern u8 D_800F32E4;

void func_800F9400_TestingRoom(void);
void func_800F7EDC_TestingRoom(void);
void func_800F6A44_TestingRoom(void);
void func_800F6BD8_TestingRoom(omObjData*);
void func_800F6D04_TestingRoom(omObjData*);
void func_800F6E38_TestingRoom(omObjData*);
void func_800F6F1C_TestingRoom(omObjData*);
void func_800F7010_TestingRoom(omObjData*);
void func_800F7970_TestingRoom(void);
void func_800F7A44_TestingRoom(omObjData*);
void func_800F7AFC_TestingRoom(void);
void func_800F7B78_TestingRoom(void);
void func_800F7BF4_TestingRoom(void);
void func_800F7C38_TestingRoom(void);
void func_800F7F50_TestingRoom(void);