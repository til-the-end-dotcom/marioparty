#include "common.h"

typedef struct UnkPedalPowerStruct {
    /* 0x00 */ char unk_00[0x22];
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ char unk_23[0x49];
} UnkPedalPowerStruct; //sizeof 0x6C

void pedalPower_MachineMain(omObjData *);
void pedalPower_Main(s32 arg0);
void pedalPower_TeresaMain(omObjData *);
void pedalPower_TeresaInit(omObjData*);
void pedalPower_CameraInit(void);
void pedalPower_MesCheck(void);
void pedalPower_TeresaCreate(void);
void pedalPower_StageCreate(void);
void pedalPower_PlayerCreate(void);
extern s32 D_800F9E90_PedalPower;
extern u16 pedalPower_BikeModel;
extern u16 pedalPower_MachineModel;
extern u16 pedalPower_BeltModel;
extern u16 pedalPower_BulbModel;
extern u16 pedalPower_BeltTexSize[2];
extern f32 pedalPower_BeltScroll;
extern f32 pedalPower_PedalMotTime;
// 0 = none yet, 1 = won, 2 = lost.
extern s8 pedalPower_Result;
// 0 to 3.
extern s8 pedalPower_PedalSpeed;
// 70 = the bulb is lit and the player wins.
extern s8 pedalPower_LightPower;
extern Vec3f pedalPower_TeresaPos;
extern u8 pedalPower_PillarNum;
extern f32 pedalPower_PillarPosX[];
