// Minigame instructions: the characters below the text. Each minigame has functions that load a character, let it walk
// in, let the player try the controls, and let it walk out again.

#include "common.h"
#include "MinigameInstructions.h"

// moveF is for DemoMain: 1 walk, 2 run, 4 jump, 8 ground pound, 0x10 punch, 0x20 kick in the air, 0x40 punch in the
// air. -1 where it is not used.
typedef struct {
    void (*init)();
    void (*enter)();
    void (*main)();
    void (*leave)();
    s32 moveF;
} DemoFunc;
typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; s16 motion4; s16 motion5; s16 motion6; s16 motion7; } DemoInitWork;
typedef struct { f32 x; f32 y; f32 goalX; Vec scenePos; char pad_18[8]; Vec rot; char pad_2C[0x10]; s16 state; char pad_3E[4]; u16 timer; char pad_44[0xA]; s16 model; s16 motion0; s16 motion1; } DemoEnterWork;
typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; } DemoBuriedTreasureInitWork;
typedef struct { Vec pos; char pad_0C[0x36]; s16 timer; char pad_44[0xA]; s16 model; } DemoBuriedTreasureLeaveWork;
typedef struct { Vec pos; char pad_0C[0xC]; s32 speed; char pad_1C[0x1C]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; s16 motion1; char pad_54[0x60]; s16 work0; } DemoTreasureDiversInitWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[0x20]; s16 player; char pad_3A[4]; s16 group; char pad_40[0xE]; s16 model; s16 motion0; char pad_52[0x1E]; s16 extraModel; } DemoSlotCarInitWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[8]; f32 rotX; f32 rotY; char pad_28[0x1C]; s16 sound; char pad_46[8]; s16 model; } DemoSlotCarEnterWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[0x2C]; s16 sound; char pad_46[8]; s16 model; } DemoSlotCarLeaveWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[0x20]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; s16 motion4; } DemoHotBobOmbInitWork;
typedef struct { char pad_00[0x38]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; char pad_52[2]; s16 motion2; s16 motion3; s16 motion4; } DemoHotBobOmbMainWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[0x14]; Vec extraPos; char pad_38[6]; s16 group; char pad_40[0xE]; s16 model; char pad_50[0x20]; s16 extraModel; } DemoPipeMazeLeaveWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[0x20]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; s16 motion1; s16 motion2; char pad_56[0x1A]; s16 extraModel; } DemoPedalPowerInitWork;
typedef struct { char pad_00[0x34]; f32 fwork2; s16 player; char pad_3A[0xA]; s16 sound; char pad_46[8]; s16 model; char pad_50[0x20]; s16 extraModel; char pad_72[0x42]; s16 work0; char pad_B6[4]; s16 work3; s16 work4; } DemoPedalPowerMainWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[0x36]; s16 model; s16 motion0; s16 motion1; char pad_54[0x1C]; s16 extraModel; } DemoPedalPowerLeaveWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[0x20]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; s16 motion1; char pad_54[0x1C]; s16 extraModel; char pad_72[0x1E]; s16 anim; } DemoCrazyCutterInitWork;
typedef struct { Vec pos; char pad_0C[8]; f32 sceneZ; char pad_18[0x20]; s16 player; char pad_3A[0x14]; s16 model; char pad_50[0x20]; s16 extraModel; } DemoCrazyCutterLeaveWork;
typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[0x14]; s16 model; char pad_50[0x40]; s16 anim; char pad_92[0x22]; s16 work0; } DemoFaceLiftInitWork;
typedef struct { Vec pos; f32 sceneX; f32 sceneY; char pad_14[0x3A]; s16 model; } DemoFaceLiftEnterWork;
typedef struct { f32 x; f32 y; char pad_08[0x46]; s16 model; } DemoFaceLiftLeaveWork;
typedef struct { char pad_00[0xC]; Vec scenePos; char pad_18[8]; Vec rot; char pad_2C[4]; f32 fwork1; char pad_34[4]; s16 player; s16 unk_3A; s16 state; s16 group; s16 charNo; s16 timer; s16 sound; s16 sound2; char pad_48[6]; s16 model; s16 motion0; s16 motion1; s16 motion2; char pad_56[0x1A]; s16 extraModel; } DemoBowlOverMainWork;
typedef struct { f32 x; f32 y; f32 goalX; Vec scenePos; char pad_18[8]; Vec rot; char pad_2C[0x10]; s16 state; s16 group; char pad_40[2]; u16 timer; s16 sound; s16 sound2; char pad_48[6]; s16 model; s16 motion0; s16 motion1; s16 motion2; char pad_56[0x1A]; s16 extraModel; } DemoBowlOverLeaveWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[0x36]; s16 model; s16 motion0; s16 motion1; char pad_54[0x1C]; s16 extraModel; } DemoSkateboardLeaveWork;
typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; s16 motion4; s16 motion5; s16 motion6; char pad_5E[0x12]; s16 extraModel; } DemoGrabBagInitWork;
typedef struct { Vec pos; char pad_0C[0x32]; s16 group; char pad_40[0xE]; s16 model; char pad_50[0x20]; s16 extraModel; } DemoCraneGameLeaveWork;
typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[4]; s16 group; char pad_40[0xE]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; s16 motion4; } DemoDesertDashInitWork;
typedef struct { char pad_00[0x38]; s16 player; char pad_3A[0x14]; s16 model; char pad_50[6]; s16 motion3; s16 motion4; char pad_5A[0x58]; s16 calledF; char pad_B4[4]; s16 work2; } DemoDesertDashMainWork;
typedef struct { char pad_00[0x38]; s16 player; char pad_3A[0x14]; s16 model; char pad_50[4]; s16 motion2; s16 motion3; char pad_58[0x5A]; s16 calledF; } DemoShyGuySaysMainWork;
typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[4]; s16 group; char pad_40[0xE]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; s16 motion4; s16 motion5; } DemoLimboDanceInitWork;
typedef struct { Vec pos; Vec scenePos; char pad_18[8]; s32 rotX; s32 rotY; s32 rotZ; char pad_2C[0x10]; s16 state; char pad_3E[0x10]; s16 model; s16 motion0; s16 motion1; char pad_54[0x62]; s16 work1; } DemoLimboDanceEnterWork;
typedef struct { char pad_00[0xC]; Vec pos; char pad_18[0x20]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; char pad_52[4]; s16 motion3; s16 motion4; s16 motion5; char pad_5C[0x5A]; s16 work1; } DemoLimboDanceMainWork;
typedef struct { Vec pos; char pad_0C[0x42]; s16 model; s16 motion0; s16 motion1; } DemoLimboDanceLeaveWork;
typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[4]; s16 group; char pad_40[0xE]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; char pad_58[0x18]; s16 extraModel; } DemoDeepSeaDiversInitWork;
typedef struct { char pad_00[0x38]; s16 player; char pad_3A[4]; u16 group; char pad_40[4]; s16 sound; char pad_46[8]; s16 model; char pad_50[6]; s16 motion3; char pad_58[0x5C]; s16 work0; } DemoDeepSeaDiversMainWork;
typedef struct { char pad_00[0x38]; s16 player; char pad_3A[4]; s16 group; } DemoPiranhaInitWork;
typedef struct { char pad_00[0x38]; s16 player; char pad_3A[2]; s16 state; char pad_3E[6]; s16 sound; char pad_46[8]; s16 model; char pad_50[4]; s16 motion2; } DemoTugOWarMainWork;
typedef struct { char pad_00[0x38]; s16 player; char pad_3A[0x14]; s16 model; char pad_50[0x20]; s16 extraModel; char pad_72[0x44]; s16 work1; } DemoPaddleBattleMainWork;
void minigameInstructions_DemoInit(DemoInitWork *arg0);
void minigameInstructions_DemoEnter(DemoEnterWork *arg0);
void minigameInstructions_DemoMain(InstrActor *arg0);
void minigameInstructions_DemoLeave(InstrActor *arg0);
void minigameInstructions_DemoBuriedTreasureInit(DemoBuriedTreasureInitWork *arg0);
void minigameInstructions_DemoBuriedTreasureEnter(DemoEnterWork *arg0);
void minigameInstructions_DemoBuriedTreasureMain(InstrActor *arg0);
void minigameInstructions_DemoBuriedTreasureLeave(DemoBuriedTreasureLeaveWork *arg0);
void minigameInstructions_DemoTreasureDiversInit(DemoTreasureDiversInitWork *arg0);
void minigameInstructions_DemoTreasureDiversEnter(DemoEnterWork *arg0);
void minigameInstructions_DemoTreasureDiversMain(InstrActor *arg0);
void minigameInstructions_DemoTreasureDiversLeave(InstrActor *arg0);
void minigameInstructions_DemoSlotCarInit(DemoSlotCarInitWork *arg0);
void minigameInstructions_DemoSlotCarEnter(DemoSlotCarEnterWork *arg0);
void minigameInstructions_DemoSlotCarMain(InstrActor *arg0);
void minigameInstructions_DemoSlotCarLeave(DemoSlotCarLeaveWork *arg0);
void minigameInstructions_DemoHotBobOmbInit(DemoHotBobOmbInitWork *arg0);
void minigameInstructions_DemoHotBobOmbMain(DemoHotBobOmbMainWork *arg0);
void minigameInstructions_DemoPipeMazeInit(InstrActor *arg0);
void minigameInstructions_DemoPipeMazeEnter(InstrActor *arg0);
void minigameInstructions_DemoPipeMazeMain(InstrActor *arg0);
void minigameInstructions_DemoPipeMazeLeave(DemoPipeMazeLeaveWork *arg0);
void minigameInstructions_DemoPedalPowerInit(DemoPedalPowerInitWork *arg0);
void minigameInstructions_DemoPedalPowerEnter(InstrActor *arg0);
void minigameInstructions_DemoPedalPowerMain(DemoPedalPowerMainWork *arg0);
void minigameInstructions_DemoPedalPowerLeave(DemoPedalPowerLeaveWork *arg0);
void minigameInstructions_DemoCrazyCutterInit(DemoCrazyCutterInitWork *arg0);
void minigameInstructions_DemoCrazyCutterEnter(InstrActor *arg0);
void minigameInstructions_DemoCrazyCutterMain(void *arg0);
void minigameInstructions_DemoCrazyCutterLeave(DemoCrazyCutterLeaveWork *arg0);
void minigameInstructions_DemoFaceLiftInit(DemoFaceLiftInitWork *arg0);
void minigameInstructions_DemoFaceLiftEnter(DemoFaceLiftEnterWork *arg0);
void minigameInstructions_DemoFaceLiftMain(InstrActor *arg0);
void minigameInstructions_DemoFaceLiftLeave(DemoFaceLiftLeaveWork *arg0);
void minigameInstructions_DemoBashNCashInit(InstrActor *arg0);
void minigameInstructions_DemoSuitEnter(InstrActor *arg0);
void minigameInstructions_DemoBashNCashMain(InstrActor *arg0);
void minigameInstructions_DemoSuitLeave(InstrActor *arg0);
void minigameInstructions_DemoBowlOverInit(InstrActor *arg0);
void minigameInstructions_DemoBowlOverEnter(InstrActor *arg0);
void minigameInstructions_DemoBowlOverMain(DemoBowlOverMainWork *arg0);
void minigameInstructions_DemoBowlOverLeave(DemoBowlOverLeaveWork *arg0);
void minigameInstructions_DemoBalloonBurstInit(InstrActor *arg0);
void minigameInstructions_DemoBalloonBurstEnter(InstrActor *arg0);
void minigameInstructions_DemoBalloonBurstMain(InstrActor *arg0);
void minigameInstructions_DemoBalloonBurstLeave(InstrActor *arg0);
void minigameInstructions_DemoCoinBlockBashInit(InstrActor *arg0);
void minigameInstructions_DemoCoinBlockBashMain(InstrActor *arg0);
void minigameInstructions_DemoCoinBlockBashLeave(InstrActor *arg0);
void minigameInstructions_DemoSkateboardInit(InstrActor *arg0);
void minigameInstructions_DemoSkateboardEnter(omObjData *obj);
void minigameInstructions_DemoSkateboardMain(InstrActor *arg0);
void minigameInstructions_DemoSkateboardLeave(DemoSkateboardLeaveWork *arg0);
void minigameInstructions_DemoBallInit(InstrActor *arg0);
void minigameInstructions_DemoBallEnter(InstrActor *arg0);
void minigameInstructions_DemoBallMain(InstrActor *arg0);
void minigameInstructions_DemoBallLeave(InstrActor *arg0);
void minigameInstructions_DemoGrabBagInit(DemoGrabBagInitWork *arg0);
void minigameInstructions_DemoBobsledRunInit(InstrActor *arg0);
void minigameInstructions_DemoBobsledRunEnter(InstrActor *arg0);
void minigameInstructions_DemoBobsledRunMain(InstrActor *arg0);
void minigameInstructions_DemoBobsledRunLeave(InstrActor *arg0);
void minigameInstructions_DemoTightropeInit(InstrActor *arg0);
void minigameInstructions_DemoTightropeEnter(InstrActor *arg0);
void minigameInstructions_DemoTightropeMain(InstrActor *arg0);
void minigameInstructions_DemoTightropeLeave(InstrActor *arg0);
void minigameInstructions_DemoCraneGameInit(InstrActor *arg0);
void minigameInstructions_DemoCraneGameEnter(InstrActor *arg0);
void minigameInstructions_DemoCraneGameMain(InstrActor *arg0);
void minigameInstructions_DemoCraneGameLeave(DemoCraneGameLeaveWork *arg0);
void minigameInstructions_DemoBandstandInit(InstrActor *arg0);
void minigameInstructions_DemoBandstandEnter(InstrActor *arg0);
void minigameInstructions_DemoBandstandMain(InstrActor *arg0);
void minigameInstructions_DemoBandstandLeave(InstrActor *arg0);
void minigameInstructions_DemoDesertDashInit(DemoDesertDashInitWork *arg0);
void minigameInstructions_DemoDesertDashMain(DemoDesertDashMainWork *arg0);
void minigameInstructions_DemoShyGuySaysInit(InstrActor *arg0);
void minigameInstructions_DemoShyGuySaysMain(DemoShyGuySaysMainWork *arg0);
void minigameInstructions_DemoLimboDanceInit(DemoLimboDanceInitWork *arg0);
void minigameInstructions_DemoLimboDanceEnter(DemoLimboDanceEnterWork *arg0);
void minigameInstructions_DemoLimboDanceMain(DemoLimboDanceMainWork *arg0);
void minigameInstructions_DemoLimboDanceLeave(DemoLimboDanceLeaveWork *arg0);
void minigameInstructions_DemoBombsketballInit(InstrActor *arg0);
void minigameInstructions_DemoBombsketballEnter(InstrActor *arg0);
void minigameInstructions_DemoBombsketballMain(InstrActor *arg0);
void minigameInstructions_DemoBombsketballLeave(InstrActor *arg0);
void minigameInstructions_DemoCastAwaysInit(InstrActor *arg0);
void minigameInstructions_DemoCastAwaysEnter(InstrActor *arg0);
void minigameInstructions_DemoCastAwaysMain(InstrActor *arg0);
void minigameInstructions_DemoCastAwaysLeave(InstrActor *arg0);
void minigameInstructions_DemoKeyPaWayInit(InstrActor *arg0);
void minigameInstructions_DemoKeyPaWayMain(InstrActor *arg0);
void minigameInstructions_DemoRunningOfTheBulbInit(InstrActor *arg0);
void minigameInstructions_DemoHandcarHavocInit(InstrActor *arg0);
void minigameInstructions_DemoHandcarHavocEnter(InstrActor *arg0);
void minigameInstructions_DemoHandcarHavocMain(InstrActor *arg0);
void minigameInstructions_DemoHandcarHavocLeave(InstrActor *arg0);
void minigameInstructions_DemoDeepSeaDiversInit(DemoDeepSeaDiversInitWork *arg0);
void minigameInstructions_DemoDeepSeaDiversEnter(InstrActor *arg0);
void minigameInstructions_DemoDeepSeaDiversMain(DemoDeepSeaDiversMainWork *arg0);
void minigameInstructions_DemoDeepSeaDiversLeave(InstrActor *arg0);
void minigameInstructions_DemoPiranhaInit(DemoPiranhaInitWork *arg0);
void minigameInstructions_DemoPiranhaEnter(InstrActor *obj);
void minigameInstructions_DemoPiranhaMain(InstrActor *obj);
void minigameInstructions_DemoPiranhaLeave(InstrActor *obj);
void minigameInstructions_DemoTugOWarInit(InstrActor *arg0);
void minigameInstructions_DemoTugOWarMain(DemoTugOWarMainWork *arg0);
void minigameInstructions_DemoPaddleBattleInit(InstrActor *arg0);
void minigameInstructions_DemoPaddleBattleEnter(InstrActor *arg0);
void minigameInstructions_DemoPaddleBattleMain(DemoPaddleBattleMainWork *arg0);
void minigameInstructions_DemoPaddleBattleLeave(InstrActor *arg0);
void minigameInstructions_DemoFlowerShowerInit(InstrActor *arg0);
void minigameInstructions_DemoFlowerShowerEnter(InstrActor *arg0);
void minigameInstructions_DemoFlowerShowerMain(InstrActor *arg0);
void minigameInstructions_DemoFlowerShowerLeave(InstrActor *arg0);

void *minigameInstructions_EffectPool = NULL;
// File directory of each character.
s16 minigameInstructions_CharDirTbl[] = { 1, 2, 6, 3, 4, 5 };

// One entry for each minigame number.
DemoFunc minigameInstructions_DemoFuncTbl[] = {
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 15 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoBuriedTreasureInit, minigameInstructions_DemoBuriedTreasureEnter, minigameInstructions_DemoBuriedTreasureMain, minigameInstructions_DemoBuriedTreasureLeave, -1 },
    { minigameInstructions_DemoTreasureDiversInit, minigameInstructions_DemoTreasureDiversEnter, minigameInstructions_DemoTreasureDiversMain, minigameInstructions_DemoTreasureDiversLeave, -1 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 63 },
    { minigameInstructions_DemoSlotCarInit, minigameInstructions_DemoSlotCarEnter, minigameInstructions_DemoSlotCarMain, minigameInstructions_DemoSlotCarLeave, -1 },
    { minigameInstructions_DemoHotBobOmbInit, minigameInstructions_DemoEnter, minigameInstructions_DemoHotBobOmbMain, minigameInstructions_DemoLeave, -1 },
    { minigameInstructions_DemoSlotCarInit, minigameInstructions_DemoSlotCarEnter, minigameInstructions_DemoSlotCarMain, minigameInstructions_DemoSlotCarLeave, -1 },
    { minigameInstructions_DemoPipeMazeInit, minigameInstructions_DemoPipeMazeEnter, minigameInstructions_DemoPipeMazeMain, minigameInstructions_DemoPipeMazeLeave, -1 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 63 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 31 },
    { minigameInstructions_DemoPedalPowerInit, minigameInstructions_DemoPedalPowerEnter, minigameInstructions_DemoPedalPowerMain, minigameInstructions_DemoPedalPowerLeave, -1 },
    { minigameInstructions_DemoCrazyCutterInit, minigameInstructions_DemoCrazyCutterEnter, minigameInstructions_DemoCrazyCutterMain, minigameInstructions_DemoCrazyCutterLeave, -1 },
    { minigameInstructions_DemoFaceLiftInit, minigameInstructions_DemoFaceLiftEnter, minigameInstructions_DemoFaceLiftMain, minigameInstructions_DemoFaceLiftLeave, -1 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoBashNCashInit, minigameInstructions_DemoSuitEnter, minigameInstructions_DemoBashNCashMain, minigameInstructions_DemoSuitLeave, 5 },
    { minigameInstructions_DemoBowlOverInit, minigameInstructions_DemoBowlOverEnter, minigameInstructions_DemoBowlOverMain, minigameInstructions_DemoBowlOverLeave, -1 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 15 },
    { minigameInstructions_DemoBalloonBurstInit, minigameInstructions_DemoBalloonBurstEnter, minigameInstructions_DemoBalloonBurstMain, minigameInstructions_DemoBalloonBurstLeave, -1 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoCoinBlockBashInit, minigameInstructions_DemoEnter, minigameInstructions_DemoCoinBlockBashMain, minigameInstructions_DemoCoinBlockBashLeave, 23 },
    { minigameInstructions_DemoSkateboardInit, minigameInstructions_DemoSkateboardEnter, minigameInstructions_DemoSkateboardMain, minigameInstructions_DemoSkateboardLeave, -1 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 63 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 15 },
    { minigameInstructions_DemoBallInit, minigameInstructions_DemoBallEnter, minigameInstructions_DemoBallMain, minigameInstructions_DemoBallLeave, -1 },
    { minigameInstructions_DemoGrabBagInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 23 },
    { minigameInstructions_DemoBobsledRunInit, minigameInstructions_DemoBobsledRunEnter, minigameInstructions_DemoBobsledRunMain, minigameInstructions_DemoBobsledRunLeave, -1 },
    { minigameInstructions_DemoBallInit, minigameInstructions_DemoBallEnter, minigameInstructions_DemoBallMain, minigameInstructions_DemoBallLeave, -1 },
    { minigameInstructions_DemoTightropeInit, minigameInstructions_DemoTightropeEnter, minigameInstructions_DemoTightropeMain, minigameInstructions_DemoTightropeLeave, -1 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 87 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoCraneGameInit, minigameInstructions_DemoCraneGameEnter, minigameInstructions_DemoCraneGameMain, minigameInstructions_DemoCraneGameLeave, -1 },
    { minigameInstructions_DemoBallInit, minigameInstructions_DemoBallEnter, minigameInstructions_DemoBallMain, minigameInstructions_DemoBallLeave, -1 },
    { minigameInstructions_DemoSlotCarInit, minigameInstructions_DemoSlotCarEnter, minigameInstructions_DemoSlotCarMain, minigameInstructions_DemoSlotCarLeave, -1 },
    { minigameInstructions_DemoBandstandInit, minigameInstructions_DemoBandstandEnter, minigameInstructions_DemoBandstandMain, minigameInstructions_DemoBandstandLeave, -1 },
    { minigameInstructions_DemoDesertDashInit, minigameInstructions_DemoEnter, minigameInstructions_DemoDesertDashMain, minigameInstructions_DemoLeave, -1 },
    { minigameInstructions_DemoShyGuySaysInit, minigameInstructions_DemoEnter, minigameInstructions_DemoShyGuySaysMain, minigameInstructions_DemoLeave, -1 },
    { minigameInstructions_DemoLimboDanceInit, minigameInstructions_DemoLimboDanceEnter, minigameInstructions_DemoLimboDanceMain, minigameInstructions_DemoLimboDanceLeave, -1 },
    { minigameInstructions_DemoBombsketballInit, minigameInstructions_DemoBombsketballEnter, minigameInstructions_DemoBombsketballMain, minigameInstructions_DemoBombsketballLeave, 23 },
    { minigameInstructions_DemoCastAwaysInit, minigameInstructions_DemoCastAwaysEnter, minigameInstructions_DemoCastAwaysMain, minigameInstructions_DemoCastAwaysLeave, -1 },
    { minigameInstructions_DemoKeyPaWayInit, minigameInstructions_DemoEnter, minigameInstructions_DemoKeyPaWayMain, minigameInstructions_DemoLeave, 7 },
    { minigameInstructions_DemoRunningOfTheBulbInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 55 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 4 },
    { minigameInstructions_DemoHandcarHavocInit, minigameInstructions_DemoHandcarHavocEnter, minigameInstructions_DemoHandcarHavocMain, minigameInstructions_DemoHandcarHavocLeave, -1 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, -1 },
    { minigameInstructions_DemoDeepSeaDiversInit, minigameInstructions_DemoDeepSeaDiversEnter, minigameInstructions_DemoDeepSeaDiversMain, minigameInstructions_DemoDeepSeaDiversLeave, -1 },
    { minigameInstructions_DemoPiranhaInit, minigameInstructions_DemoPiranhaEnter, minigameInstructions_DemoPiranhaMain, minigameInstructions_DemoPiranhaLeave, 15 },
    { minigameInstructions_DemoTugOWarInit, minigameInstructions_DemoSuitEnter, minigameInstructions_DemoTugOWarMain, minigameInstructions_DemoSuitLeave, -1 },
    { minigameInstructions_DemoPaddleBattleInit, minigameInstructions_DemoPaddleBattleEnter, minigameInstructions_DemoPaddleBattleMain, minigameInstructions_DemoPaddleBattleLeave, -1 },
    { minigameInstructions_DemoBallInit, minigameInstructions_DemoBallEnter, minigameInstructions_DemoBallMain, minigameInstructions_DemoBallLeave, -1 },
    { minigameInstructions_DemoFlowerShowerInit, minigameInstructions_DemoFlowerShowerEnter, minigameInstructions_DemoFlowerShowerMain, minigameInstructions_DemoFlowerShowerLeave, 7 },
    { minigameInstructions_DemoInit, minigameInstructions_DemoEnter, minigameInstructions_DemoMain, minigameInstructions_DemoLeave, 15 }
};

// Sprites for Face Lift.
s32 minigameInstructions_HandFileTbl[] = { 0x200005, 0x200006, 0x200007, 0x200008, 0x200009, 0x20000A };
// Bowling pins for Bowl Over.
s32 minigameInstructions_PinFileTbl[] = { 0x230009, 0x23000A, 0x23000B, 0x23000C, 0x23000D, 0x23000E };

void minigameInstructions_SeStop(s16 arg0);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void HmfAnimFrameSet(s32 player, u8 frame);
void HmfAnimFlagSet(s16 player, u8 clearBits, u8 setBits);
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);
void Hu3DModelTexReplace(s16 modelId, const char *oldName, const char *newName);

typedef struct { char pad_00[0x20]; Vec rot; char pad_2C[0xC]; s16 player; char pad_3A[6]; s16 charNo; char pad_42[0x6E]; s16 startDelay; char pad_B2[2]; s16 work0; s16 work1; s16 work2; s16 work3; s16 work4; } ActorMainWork;
// Set while the characters walk out.
extern s16 minigameInstructions_LeaveF;
extern s16 minigameInstructions_MgNo;
typedef struct { char pad_00[0x38]; s16 player; char pad_3A[0xA]; s16 sound; s16 sound2; s16 sound3; s16 sound4; s16 vibTimer; char pad_4E[0x62]; s16 startDelay; s16 calledF; } ActorRunWork;
void minigameInstructions_ActorRun(ActorRunWork *arg0);

// Process of one character.
void minigameInstructions_ActorMain(void) {
    Process *process = HuPrcCurrentGet();
    s16 *state = process->relative->user_data;
    ActorMainWork *actor = process->user_data;

    actor->work0 = 0;
    actor->work1 = actor->work2 = actor->work3 = actor->work4 = 0;
    actor->rot.x = actor->rot.y = actor->rot.z = 0.0f;
    actor->startDelay = (3 - actor->player) * 4;
    actor->charNo = GwPlayer[actor->player].character;
    minigameInstructions_LeaveF = 0;
    minigameInstructions_DemoFuncTbl[minigameInstructions_MgNo].init(actor);
    while (1) {
        HuPrcVSleep();
        if (*state == 1) {
            minigameInstructions_ActorRun((void *) actor);
        }
    }
}

typedef struct { s16 mode; s16 doneNum; } ActorManState;

// Walks in, runs the main function until the manager asks for the end, and walks out.
void minigameInstructions_ActorRun(ActorRunWork *actor) {
    ActorManState *state = HuPrcCurrentGet()->relative->user_data;

    HuPrcSleep(actor->startDelay);
    actor->sound = actor->sound2 = actor->sound3 = actor->sound4 = -1;
    actor->vibTimer = 0;
    minigameInstructions_DemoFuncTbl[(s16) minigameInstructions_MgNo].enter(actor);
    state->doneNum++;
    actor->calledF = 0;
    while (1) {
        HuPrcVSleep();
        if (state->mode == 2) {
            break;
        }
        minigameInstructions_DemoFuncTbl[(s16) minigameInstructions_MgNo].main(actor);
        actor->calledF = 1;
    }
    minigameInstructions_LeaveF = 1;
    HuPrcSleep(actor->player * 4);
    minigameInstructions_DemoFuncTbl[(s16) minigameInstructions_MgNo].leave(actor);
    state->doneNum++;
    do {
        HuPrcVSleep();
    } while (state->mode != 0);
    minigameInstructions_LeaveF = 0;
}

void * HuEffPoolCreate(s32 dataNum, s16 count);

void minigameInstructions_EffectMain(void);
void minigameInstructions_EffectCreate(s32 file) {
    if (minigameInstructions_EffectPool == 0) {
        minigameInstructions_EffectPool = HuEffPoolCreate(file, 0x10);
        omAddPrcObj(minigameInstructions_EffectMain, 0x3F00, 0x800, 0);
    }
}

void HuEffPoolUpdate(s32);

void minigameInstructions_EffectMain(void) {
    while (1) {
        HuPrcVSleep();
        HuEffPoolUpdate(minigameInstructions_EffectPool);
    }
}

void Hu3DCamScreenTo3D(s16 index, f32 arg1, Vec3f* arg2, Vec3f* arg3);

extern s16 minigameInstructions_MgType;
// Standard character with the usual movements.
void minigameInstructions_DemoInit(DemoInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion0 = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion0, 4, 4);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion2 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion3 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 5, 0x1D);
    actor->motion4 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 9, 0x1D);
    actor->motion5 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x1C, 0x1D);
    actor->motion6 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 4, 0x1D);
    actor->motion7 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 6, 0x1D);
    if (minigameInstructions_MgType == 0) {
        actor->pos.z = 78.0f;
    } else {
        actor->pos.z = actor->player * 35 + 25;
    }
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

typedef struct { Vec unk_00; f32 unk_0C[1]; } Dummy_800FA9EC;
void Hu3DMotionCopy(s16 modelId, s16 srcId);
s32 minigameInstructions_VoicePlay(s32, void *);

// Runs in from the left and turns to the front.
void minigameInstructions_DemoEnter(DemoEnterWork *actor) {
    f32 screen[2];
    Vec pos;
    s16 angle;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion1);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen[0] = actor->x;
    screen[1] = actor->y;
    pos.z = 0.0f;
    while (actor->x < actor->goalX) {
        actor->x += 12.0f;
        screen[0] = actor->x;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if (!(actor->timer++ & 3)) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
    actor->x = actor->goalX;
    screen[0] = actor->x;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    for (angle = 90; angle >= 0; angle -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, angle, 0.0f);
        HuPrcVSleep();
        if (!(actor->timer++ & 7)) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion0), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    HuPrcSleep(8);
}

// Runs out to the left.
void minigameInstructions_DemoLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(281, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(274, actor);
        }
        HuPrcVSleep();
    }
}

void minigameInstructions_Vibrate(s16, void *);
void minigameInstructions_MotionEndWait(s16 arg0);
void minigameInstructions_WalkSePlay(void *arg0, s16 arg1);
void minigameInstructions_RunSePlay(void *arg0, s16 arg1);

extern s8 ContStkY[4];
extern u16 ContBtn[4];
// Standard controls, as far as moveF allows them.
void minigameInstructions_DemoMain(InstrActor *actor) {
    s16 motion = 0;
    s16 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    f32 power = stickX * stickX + stickY * stickY;
    s32 flags = minigameInstructions_DemoFuncTbl[minigameInstructions_MgNo].moveF;
    s16 lastState;
    s32 attackF;
    f32 angle;
    f32 step;
    f32 height;
    f32 y;
    f32 limit;

    if (power != 0.0f && (flags & 3)) {
        Hu3DModelRotSet(actor->model, 0.0f, atan2df(stickX, -stickY), 0.0f);
    }
    lastState = actor->state;
    if ((ContBtnTrg[port] & 0x8000) && (flags & 4) && actor->motion[3] != -1) {
        actor->state = 3;
        attackF = 0;
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 0, 8, 0);
        minigameInstructions_VoicePlay(295, actor);
        angle = 0.0f;
        step = 10.0f;
        height = 100.0f;
        y = sindf(angle) * height;
        do {
            angle += step;
            if ((ContBtnTrg[port] & 0x2000) && actor->state != 4 && (flags & 8) && attackF != 1 && actor->motion[4] != -1) {
                actor->state = 4;
                step = 20.0f;
                angle = 90.0f;
                HmfModelData[actor->model].nextMotionNo = -1;
                height = y;
                Hu3DMotionCopy(actor->model, actor->motion[4]);
                minigameInstructions_VoicePlay(327, actor);
                minigameInstructions_MotionEndWait(actor->model);
            } else if (actor->state != 4 && angle == 40.0f && !(ContBtn[port] & 0x8000)) {
                angle = 90.0f;
                height = y;
            }
            if ((ContBtnTrg[port] & 0x4000) && (flags & 0x60) && angle > 20.0f && actor->state != 4 && attackF != 1 && actor->motion[6] != -1) {
                minigameInstructions_VoicePlay(316, actor);
                HmfModelData[actor->model].nextMotionNo = -1;
                if (flags & 0x20) {
                    Hu3DMotionCopy(actor->model, actor->motion[7]);
                } else {
                    Hu3DMotionCopy(actor->model, actor->motion[6]);
                }
                height = y;
                minigameInstructions_MotionEndWait(actor->model);
                attackF = 1;
                step = 20.0f;
                angle = 90.0f;
            }
            limit = 180.0f;
            if (angle > limit) {
                angle = limit;
            }
            y = sindf(angle) * height;
            Hu3DModelPosSet(actor->model, actor->scenePos.x, y + actor->scenePos.y, actor->scenePos.z);
            HuPrcVSleep();
        } while (angle < 180.0f);
        if (actor->state == 4) {
            minigameInstructions_VoicePlay(334, actor);
            minigameInstructions_Vibrate(2, actor);
            angle = 0.0f;
            do {
                angle += 20.0f;
                y = sindf(angle) * 20.0f;
                Hu3DModelPosSet(actor->model, actor->scenePos.x, y + actor->scenePos.y, actor->scenePos.z);
                HuPrcVSleep();
            } while (angle < 180.0f);
            Hu3DMotionCopy(actor->model, actor->motion[5]);
            minigameInstructions_MotionEndWait(actor->model);
        } else {
            minigameInstructions_VoicePlay(302, actor);
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
        }
        power = 0.0f;
    }
    if (power == 0.0f) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
    } else if (power <= 16.0f && (flags & 1)) {
        actor->state = 1;
        motion = Hu3DModelMotionGet(actor->motion[2]);
        minigameInstructions_WalkSePlay(actor, motion);
    } else if (power > 16.0f && (flags & 2)) {
        actor->state = 2;
        motion = Hu3DModelMotionGet(actor->motion[1]);
        minigameInstructions_RunSePlay(actor, motion);
    }
    if ((ContBtnTrg[port] & 0x4000) && (flags & 0x10) && actor->motion[6] != -1) {
        minigameInstructions_VoicePlay(309, actor);
        Hu3DMotionCopy(actor->model, actor->motion[6]);
        HmfModelData[actor->model].nextMotionNo = -1;
        minigameInstructions_MotionEndWait(actor->model);
        lastState = -1;
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
    }
    if (lastState != actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
}

f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

// Waits until the motion of a model is over.
void minigameInstructions_MotionEndWait(s16 model) {
    while (1) {
        HuPrcVSleep();
        if (HmfModelData[model].motionAttr & 4) {
            if (Hu3DMotionTimeGet(model) <= 0.0f) {
                break;
            }
        } else {
            if (Hu3DMotionTimeGet(model) == Hu3DModelMotionMaxTimeGet(model)) {
                break;
            }
        }
    }
}

typedef struct {
    /* 0x00 */ char pad_00[78];
    /* 0x4E */ s16 model;
} WalkSePlayWork;

void minigameInstructions_WalkSePlay(void *actor, s16 motionNo) {
    WalkSePlayWork *work = actor;

    if ((Hu3DMotionTimeGet(work->model) == 0.0f) || (Hu3DModelMotionGet(work->model) != motionNo)) {
        minigameInstructions_VoicePlay(0x112, actor);
    }
}

void minigameInstructions_RunSePlay(void *actor, s16 motionNo) {
    WalkSePlayWork *work = actor;

    if ((Hu3DMotionTimeGet(work->model) == 0.0f) || (Hu3DModelMotionGet(work->model) != motionNo)) {
        minigameInstructions_VoicePlay(0x119, actor);
    }
}

// Buried Treasure: loads what the actor needs.
void minigameInstructions_DemoBuriedTreasureInit(DemoBuriedTreasureInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion0 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x40, 0x1D);
    Hu3DMotionCopy(actor->model, actor->motion0);
    minigameInstructions_EffectCreate(0x150004);
    HuEffPoolColorSet(minigameInstructions_EffectPool, 0x80, 0x80, 0x80);
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.35f, 0.35f, 0.35f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 130.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

s16 minigameInstructions_PlayerSePlay(s16 arg0, void *arg1);

// Buried Treasure: the actor comes into the picture.
void minigameInstructions_DemoBuriedTreasureEnter(DemoEnterWork *actor) {
    f32 screen[2];
    Vec pos;
    s16 angle;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    HmfModelData[actor->model].motionSpeed = 3.0f;
    Hu3DModelRotSet(actor->model, 90.0f, 0.0f, 90.0f);
    screen[0] = actor->x;
    screen[1] = actor->y;
    pos.z = 0.0f;
    while (actor->x < actor->goalX) {
        actor->x += 12.0f;
        screen[0] = actor->x;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if (!(actor->timer++ & 3)) {
            minigameInstructions_PlayerSePlay(0x1DD, actor);
        }
        HuPrcVSleep();
    }
    actor->x = actor->goalX;
    screen[0] = actor->x;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    for (angle = 90; angle <= 180; angle += 30) {
        Hu3DModelRotSet(actor->model, 90.0f, 0.0f, angle);
        HuPrcVSleep();
    }
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 90.0f;
    actor->rot.y = 0.0f;
    actor->rot.z = 180.0f;
    HmfModelData[actor->model].motionSpeed = 0.0f;
}

// Buried Treasure: the actor leaves the picture.
void minigameInstructions_DemoBuriedTreasureLeave(DemoBuriedTreasureLeaveWork *actor) {
    Vec2f screen;
    Vec pos;
    s16 angle;

    Hu3DMotionAttrChange(actor->model, 3, 2);
    HmfModelData[actor->model].motionSpeed = 3.0f;
    for (angle = 180; angle < 271; angle += 30) {
        Hu3DModelRotSet(actor->model, 90.0f, 0.0f, angle);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if (!(actor->timer++ & 3)) {
            minigameInstructions_PlayerSePlay(0x1DD, actor);
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(actor->model, 4, 4);
}

typedef struct EffectEntry {
    s16 unk_00[14];
    s16 spr;
    s16 unk_1E;
} EffectEntry; // sizeof 0x20
s16 HuEffPoolStart(s32, s32, f32, f32, f32, s16);

// The stick turns, A digs.
void minigameInstructions_DemoBuriedTreasureMain(InstrActor *actor) {
    s16 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    f32 dist = kmc_sqrtf(stickX * stickX + stickY * stickY);
    f32 angle;
    f32 diff;
    s16 slot;

    if ((stickX != 0.0f) | (stickY != 0.0f)) {
        angle = atan2df(stickX, -stickY);
        if (actor->rot.z != angle) {
            diff = angle - actor->rot.z;
            diff *= diff;
            if ((diff < 324.0f) | (diff > 116964.0f)) {
                actor->rot.z = angle;
            } else if (actor->rot.z < 180.0f) {
                if (actor->rot.z < angle && angle < actor->rot.z + 180.0f) {
                    actor->rot.z += 18.0f;
                } else {
                    actor->rot.z -= 18.0f;
                }
            } else {
                if (actor->rot.z - 180.0f < angle && angle < actor->rot.z) {
                    actor->rot.z -= 18.0f;
                } else {
                    actor->rot.z += 18.0f;
                }
            }
        }
        Hu3DModelRotSet(actor->model, 90.0f, 0.0f, actor->rot.z);
    }
    if (ContBtnTrg[port] & 0x8000) {
        if ((actor->timer++ & 1) == 0) {
            minigameInstructions_PlayerSePlay(0x1DD, actor);
        }
        slot = HuEffPoolStart(minigameInstructions_EffectPool, 0, sindf(actor->rot.z) * 15.0f + actor->scenePos.x, cosdf(actor->rot.z + 180.0f) * 15.0f + actor->scenePos.y, actor->scenePos.z, 4);
        if (slot != -1) {
            Hu3DModelRotSet(HmfSprData[(*(EffectEntry **) minigameInstructions_EffectPool)[slot].spr].model, 0.0f, 0.0f, actor->rot.z + 180.0f);
        }
        actor->work0 = 8;
    }
    if (actor->work0 != 0) {
        actor->work0--;
        HmfModelData[actor->model].motionSpeed = 2.0f;
        if (((u16) actor->vibTimer++ & 0xF) == 0) {
            omVibrate(actor->player, 5, 0, 5);
        }
    } else {
        HmfModelData[actor->model].motionSpeed = dist / 4.0f;
    }
}

// Also for the divers of Deep Sea Divers.
void minigameInstructions_DemoTreasureDiversInit(DemoTreasureDiversInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s16 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion0 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x17, 0x1D);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0xC, 0x1D);
    actor->pos.z = actor->player * 35 + 25;
    actor->work0 = 0;
    actor->speed = 0;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    if (character == 4) {
        screen.y = actor->pos.y = 140.0f;
    } else if (character == 5) {
        screen.y = actor->pos.y = 125.0f;
    } else {
        screen.y = actor->pos.y = 130.0f;
    }
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

// Treasure Divers: the actor comes into the picture.
void minigameInstructions_DemoTreasureDiversEnter(DemoEnterWork *actor) {
    f32 screen[2];
    Vec pos;
    s16 angle;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion1);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen[0] = actor->x;
    screen[1] = actor->y;
    pos.z = 0.0f;
    while (actor->x < actor->goalX) {
        actor->x += 12.0f;
        screen[0] = actor->x;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if (!(actor->timer++ & 3)) {
            minigameInstructions_VoicePlay(0x163, actor);
        }
        HuPrcVSleep();
    }
    actor->x = actor->goalX;
    screen[0] = actor->x;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    for (angle = 90; angle >= 0; angle -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, angle, 0.0f);
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion0), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    HuPrcSleep(8);
}

// Treasure Divers: the actor leaves the picture.
void minigameInstructions_DemoTreasureDiversLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(355, actor);
        }
        HuPrcVSleep();
    }
}

// A swims, the stick turns.
void minigameInstructions_DemoTreasureDiversMain(InstrActor *actor) {
    s16 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    f32 decay;
    s16 motion;

    if (stickX * stickX + stickY * stickY != 0.0f) {
        Hu3DModelRotSet(actor->model, 0.0f, atan2df(stickX, -stickY), 0.0f);
    }
    if (stickX != 0.0f) {
        if (stickX < 0.0f) {
            actor->rot.y -= 10.0f;
            if (actor->rot.y < -90.0f) {
                actor->rot.y = -90.0f;
            }
        } else {
            actor->rot.y += 10.0f;
            if (actor->rot.y > 90.0f) {
                actor->rot.y = 90.0f;
            }
        }
    } else {
        actor->rot.y = 0.0f;
    }
    if (stickY != 0.0f) {
        if (actor->speed != 0.0f) {
            if (stickY > 0.0f) {
                actor->rot.x -= actor->speed * 5.0f;
                if (actor->rot.x < -90.0f) {
                    actor->rot.x = -90.0f;
                }
            } else {
                actor->rot.x += actor->speed * 5.0f;
                if (actor->rot.x > 90.0f) {
                    actor->rot.x = 90.0f;
                }
            }
        } else {
            actor->rot.x /= 2.0f;
            if (actor->rot.x * actor->rot.x < 1.0f) {
                actor->rot.x = 0.0f;
            }
        }
    } else if (actor->rot.x != 0.0f) {
        actor->rot.x /= 2.0f;
        if (actor->rot.x * actor->rot.x < 1.0f) {
            actor->rot.x = 0.0f;
        }
    }
    Hu3DModelRotSet(actor->model, actor->rot.x, actor->rot.y, actor->rot.z);
    if (ContBtnTrg[port] & 0x8000) {
        actor->speed += 1.0f;
        motion = Hu3DModelMotionGet(actor->motion[1]);
        if (Hu3DModelMotionGet(actor->model) != motion && HmfModelData[actor->model].nextMotionNo != motion) {
            minigameInstructions_VoicePlay(0x163, actor);
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
        }
        if (actor->vibTimer == 0) {
            actor->vibTimer = 8;
            minigameInstructions_Vibrate(0, actor);
        }
        decay = 0.05f;
    } else {
        decay = 0.2f;
    }
    if (actor->vibTimer != 0) {
        actor->vibTimer--;
    }
    if (actor->speed != 0.0f) {
        actor->speed -= decay;
        if (actor->speed <= 0.0f) {
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
            actor->speed = 0.0f;
        }
    }
}

// Face Lift: loads what the actor needs.
void minigameInstructions_DemoFaceLiftInit(DemoFaceLiftInitWork *actor) {
    Vec2f screen;
    Vec pos;
    void *data;

    data = DataRead(minigameInstructions_HandFileTbl[GwPlayer[actor->player].character]);
    actor->anim = HmfSprModelCreate(data, 0, 0);
    actor->model = HmfSprData[actor->anim].model;
    DataClose(data);
    Hu3DModelScaleSet(actor->model, 1.7f, 1.7f, 1.7f);
    minigameInstructions_EffectCreate(0x2A);
    HuEffPoolColorSet(minigameInstructions_EffectPool, 0xFF, 0xFF, 0x5F);
    actor->pos.z = actor->player * 35 + 25;
    actor->work0 = 0;
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 130.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

// Face Lift: the actor comes into the picture.
void minigameInstructions_DemoFaceLiftEnter(DemoFaceLiftEnterWork *actor) {
    Vec2f screen;
    Vec pos;

    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        actor->pos.x += 12.0f;
        HuPrcVSleep();
    }
    actor->pos.x = actor->pos.z;
    screen.x = actor->pos.x;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    actor->sceneX = pos.x;
    actor->sceneY = pos.y;
}

// Face Lift: the actor leaves the picture.
void minigameInstructions_DemoFaceLiftLeave(DemoFaceLiftLeaveWork *actor) {
    Vec2f screen;
    Vec pos;

    screen.x = actor->x;
    screen.y = actor->y;
    pos.z = 0.0f;
    while (actor->x > -50.0f) {
        actor->x -= 12.0f;
        screen.x = actor->x;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        HuPrcVSleep();
    }
}

// Face Lift: the actor shows what to do.
void minigameInstructions_DemoFaceLiftMain(InstrActor *actor) {
    s16 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    HmfSprModel *hand;

    kmc_sqrtf(stickX * stickX + stickY * stickY);
    hand = &HmfSprData[actor->anim[0]];
    if (ContBtnTrg[port] & 0x8000) {
        minigameInstructions_PlayerSePlay(0x23E, actor);
        hand->frame = 1;
        hand->time = 0;
        hand->frameNo = 0;
        minigameInstructions_Vibrate(1, actor);
        HuEffPoolStart(minigameInstructions_EffectPool, 0, actor->scenePos.x, actor->scenePos.y, -180.0f, 2);
        actor->work1 = 1;
    }
    if (actor->work1 != 0 && !(ContBtn[port] & 0x8000)) {
        hand->frame = 0;
        hand->time = 0;
        hand->frameNo = 0;
        actor->work1 = 1;
    }
}

// Balloon Burst: loads what the actor needs.
void minigameInstructions_DemoBalloonBurstInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    void *data;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion[0] = Hu3DModelLink(actor->model);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x2E, 0x1D);
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    actor->pos.z = actor->player * 30 + 40;
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 140.0f;
    actor->scenePos.z = -230.0f;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    actor->extraModel[0] = LoadFormFile(0x250002, 0x289);
    Hu3DMotionAttrChange(actor->extraModel[0], 1, 1);
    Hu3DModelScaleSet(actor->extraModel[0], 0.01f, 0.01f, 0.01f);
    screen.x = actor->pos.z;
    screen.y = 140.0f;
    Hu3DCamScreenTo3D(0, CZoom - -200.0f, &screen, &pos);
    Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, -200.0f);
    data = DataRead(0x250009);
    actor->anim[0] = HmfAnimCreate(HmfModelData[actor->extraModel[0]].hmf, data, 0, "pump0_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(actor->extraModel[0]);
    Hu3DModelDynamicFree(actor->extraModel[0]);
    HmfAnimFlagSet(actor->anim[0], 1, 1);
}

// Balloon Burst: the actor comes into the picture.
void minigameInstructions_DemoBalloonBurstEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;
    f32 scale;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[2]), 2, 8, 1);
    Hu3DMotionTimeSet(actor->extraModel[0], 2.0f);
    HmfAnimFrameSet(actor->anim[0], 0);
    actor->work0 = 2;
    actor->work2 = 0;
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    for (i = 0; i < 9; i++) {
        scale = i / 8.0f * 0.4f;
        Hu3DModelScaleSet(actor->extraModel[0], scale, scale, scale);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
}

// Balloon Burst: the actor leaves the picture.
void minigameInstructions_DemoBalloonBurstLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;
    f32 scale;

    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    }
    for (i = 8; i >= 0.0f; i--) {
        scale = i / 8.0f * 0.4f;
        Hu3DModelScaleSet(actor->extraModel[0], scale, scale, scale);
        HuPrcVSleep();
    }
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(actor->model, 4, 4);
}

// A pushes the pump down, B or Z pulls it up.
void minigameInstructions_DemoBalloonBurstMain(InstrActor *actor) {
    u8 port = GwPlayer[actor->player].port;

    if ((ContBtn[port] & 0xE000) == 0x8000) {
        actor->work0 += 2;
        if (actor->work0 < 18) {
            if ((ContBtnTrg[port] & 0x8000) || actor->work2 == 1) {
                minigameInstructions_PlayerSePlay(0x26C, actor);
            }
            Hu3DMotionTimeSet(actor->model, actor->work0);
            Hu3DMotionTimeSet(actor->extraModel[0], actor->work0);
            HmfAnimFrameSet(actor->anim[0], (u8) (actor->work0 * (4.0f / 18.0f)));
            actor->work2 = 0;
        } else {
            actor->work0 = 18;
            actor->work2 = 0;
        }
    } else if (!(ContBtn[port] & 0x8000) && (ContBtn[port] & 0x6000)) {
        actor->work0 -= 2;
        if (actor->work0 >= 0) {
            if ((ContBtnTrg[port] & 0x6000) || actor->work2 == 0) {
                minigameInstructions_PlayerSePlay(0x26B, actor);
            }
            Hu3DMotionTimeSet(actor->model, actor->work0);
            Hu3DMotionTimeSet(actor->extraModel[0], actor->work0);
            HmfAnimFrameSet(actor->anim[0], (u8) (actor->work0 * (4.0f / 18.0f)));
            actor->work2 = 1;
        } else {
            actor->work0 = 0;
            actor->work2 = 1;
        }
    }
    if (actor->work0 == 0) {
        if (actor->work1 & 1) {
            HmfAnimFrameSet(actor->anim[0], 8);
        } else {
            HmfAnimFrameSet(actor->anim[0], 0);
        }
        actor->work1++;
    }
}

extern char *minigameInstructions_HeadObjTbl[];
void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2);

// For each character the name of the head, and of the head of the bowling pin.
char *minigameInstructions_HeadObjTbl[] = {
    "atama_2", "c025_000-kaodamy", "Luigi1-atama_2", "c026_000-kaodamy", "C002_000b-bmerge10_1",
    "c027_000-kaodamy", "c003_000-head_1", "c028_000-kaodamy", "Luigi1-atama_1", "c029_000-kaodamy",
    "c005_000-bmerge1", "c030_000-kaodamy"
};

// Group 0 has the shell, the others are bowling pins.
void minigameInstructions_DemoBowlOverInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    if (actor->group == 0) {
        actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
        actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x6A, 0x1D);
        actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x75, 0x1D);
        actor->extraModel[0] = LoadFormFile(0x11, 0x299);
        Hu3DModelScaleSet(actor->extraModel[0], 0.28f, 0.28f, 0.28f);
        Hu3DModelPosSet(actor->extraModel[0], -1000.0f, 0.0f, 0.0f);
        Hu3DModelHookSet(actor->extraModel[0], actor->model, "item_hook");
        Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
        actor->pos.z = actor->player * 30 + 40;
        screen.x = actor->pos.x = -50.0f;
        screen.y = actor->pos.y = 140.0f;
        actor->scenePos.z = -180.0f;
    } else {
        actor->model = LoadFormFile(minigameInstructions_PinFileTbl[character], 0x29D);
        actor->extraModel[0] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
        Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
        Hu3DModelObjLink(actor->extraModel[0], minigameInstructions_HeadObjTbl[character * 2], actor->model, minigameInstructions_HeadObjTbl[character * 2 + 1]);
        screen.x = actor->pos.x = actor->player * 30 + 40;
        screen.y = actor->pos.y = 140.0f;
        actor->scenePos.z = -230.0f;
    }
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    Hu3DModelRotSet(actor->model, 0.0f, 0.0f, 0.0f);
}

// Bowl Over: the actor comes into the picture.
void minigameInstructions_DemoBowlOverEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    f32 scale;
    f32 angle;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    if (actor->group == 0) {
        Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
        Hu3DMotionCopy(actor->model, actor->motion[2]);
        Hu3DMotionAttrChange(actor->model, 2, 2);
        HmfModelData[actor->model].motionSpeed = 3.0f;
        screen.x = actor->pos.x;
        screen.y = actor->pos.y;
        pos.z = 0.0f;
        while (actor->pos.x < actor->pos.z) {
            screen.x = actor->pos.x += 12.0f;
            Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
            HuPrcVSleep();
        }
        screen.x = actor->pos.x = actor->pos.z;
        Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
        actor->scenePos.x = pos.x;
        actor->scenePos.y = pos.y;
        Hu3DModelPosSet(actor->model, actor->scenePos.x, actor->scenePos.y, actor->scenePos.z);
        HmfModelData[actor->model].motionSpeed = 1.0f;
        Hu3DMotionCopy(actor->model, actor->motion[1]);
        Hu3DMotionAttrChange(actor->model, 1, 1);
        actor->sound = -1;
    } else {
        for (i = 0; i < 9; i++) {
            scale = i * 0.035f;
            angle = 180.0f - i * 22.5f;
            Hu3DModelRotSet(actor->model, 0.0f, angle, 0.0f);
            Hu3DModelScaleSet(actor->model, scale, scale, scale);
            HuPrcVSleep();
        }
        actor->sound = -1;
    }
}

void HuAudFXFadeOut(s16 arg0, s16 arg1);

// Bowl Over: the actor leaves the picture.
void minigameInstructions_DemoBowlOverLeave(DemoBowlOverLeaveWork *actor) {
    f32 screen[2];
    Vec pos;
    f32 scale;
    f32 angle;
    s16 i;

    if (actor->group == 0) {
        if (actor->sound != -1) {
            HuAudFXFadeOut(actor->sound, 20);
        }
        if (actor->sound2 != -1) {
            HuAudFXFadeOut(actor->sound2, 20);
        }
        Hu3DMotionCopy(actor->model, actor->motion2);
        Hu3DMotionAttrChange(actor->model, 2, 2);
        HmfModelData[actor->model].motionSpeed = 3.0f;
        screen[0] = actor->x;
        screen[1] = actor->y;
        pos.z = actor->scenePos.z;
        while (actor->x > -50.0f) {
            actor->x -= 12.0f;
            screen[0] = actor->x;
            Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(actor->extraModel, 0x4000, 0);
    } else {
        for (i = 0; i < 9; i++) {
            scale = 0.4f - 0.035f * i;
            angle = i * 22.5f;
            Hu3DModelRotSet(actor->model, 0.0f, angle, 0.0f);
            Hu3DModelScaleSet(actor->model, scale, scale, scale);
            HuPrcVSleep();
        }
    }
    Hu3DModelAttrChange(actor->model, 4, 4);
    actor->state = 0;
}

s32 minigameInstructions_SePlay(s16 arg0);
void minigameInstructions_SePitchSet(s16 arg0, s16 arg1);
f32 minigameInstructions_StickPowerGet(s16 arg0);

// A throws the shell. The camera distance stays, and the stick spins it until A or B is pressed. A pin can turn and
// hop.
void minigameInstructions_DemoBowlOverMain(DemoBowlOverMainWork *actor) {
    s16 port = GwPlayer[actor->player].port;
    f32 z;
    f32 shellY;
    f32 shellZ;
    f32 turn;
    f32 time;
    f32 swing;
    f32 limit;
    s8 stick;

    if (actor->group == 0) {
        if ((s8) (ContStkX[port] / 10) != 0 && actor->state != 1) {
            Hu3DMotionCopy(actor->model, actor->motion2);
            Hu3DMotionAttrChange(actor->model, 3, 2);
            actor->state = 1;
        } else if ((s8) (ContStkX[port] / 10) == 0 && actor->state == 1) {
            actor->state = 0;
            Hu3DMotionCopy(actor->model, actor->motion1);
            Hu3DMotionAttrChange(actor->model, 1, 1);
        }
        if (ContBtnTrg[port] & 0x8000) {
            Hu3DMotionCopy(actor->model, actor->motion1);
            while (Hu3DMotionTimeGet(actor->model) < 110.0f) {
                HuPrcVSleep();
            }
            minigameInstructions_SePlay(599);
            Hu3DModelAttrChange(actor->extraModel, 0x4000, 0);
            shellY = 14.0f;
            shellZ = actor->scenePos.z - 2.8f;
            Hu3DModelScaleSet(actor->extraModel, 0.28f, 0.28f, 0.28f);
            z = actor->scenePos.z;
            turn = 0.0f;
            actor->fwork1 = 0.0f;
            actor->sound2 = minigameInstructions_SePlay(600);
            while (1) {
                z -= 10.0f;
                if (z < -10000.0f) {
                    z = -10000.0f;
                }
                if (shellY <= 0.0f) {
                    shellY = 0.0f;
                } else {
                    shellY -= 5.0f;
                }
                Hu3DModelPosSet(actor->model, actor->scenePos.x, actor->scenePos.y, z);
                Hu3DModelPosSet(actor->extraModel, actor->scenePos.x - 28.0f, shellY + actor->scenePos.y, shellZ);
                stick = ContStkX[port] / 10;
                if (stick != 0) {
                    turn += (stick < 0) ? -1.0f : 1.0f;
                    if (turn >= 30.0f) {
                        turn = 30.0f;
                    }
                    limit = -30.0f;
                    if (turn <= limit) {
                        turn = limit;
                    }
                } else {
                    if (turn < 0.0f) {
                        limit = turn + 0.5f;
                    } else {
                        limit = -0.5f;
                        limit = turn + limit;
                    }
                    turn = limit;
                    if ((turn <= 0.5f) & (turn >= -0.5f)) {
                        turn = 0.0f;
                    }
                }
                if (turn != 0.0f) {
                    if (actor->sound == -1) {
                        actor->sound = minigameInstructions_SePlay(602);
                    }
                    minigameInstructions_SePitchSet(actor->sound, ((turn < 0.0f) ? -turn : turn) / 30.0f * 500.0f);
                } else {
                    if (actor->sound != -1) {
                        minigameInstructions_SeStop(actor->sound);
                    }
                    actor->sound = -1;
                }
                actor->fwork1 = turn + actor->fwork1;
                if (actor->fwork1 > 360.0f) {
                    actor->fwork1 -= 360.0f;
                }
                if (actor->fwork1 < -360.0f) {
                    actor->fwork1 += 360.0f;
                }
                Hu3DModelRotSet(actor->extraModel, 0.0f, actor->fwork1, 0.0f);
                if ((ContBtnTrg[port] & 0xC000) || minigameInstructions_LeaveF != 0) {
                    break;
                }
                HuPrcVSleep();
            }
            if (actor->sound != -1) {
                HuAudFXFadeOut(actor->sound, 20);
            }
            if (actor->sound2 != -1) {
                HuAudFXFadeOut(actor->sound2, 20);
            }
            actor->sound = actor->sound2 = -1;
            Hu3DModelPosSet(actor->extraModel, -1000.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(actor->extraModel, 0.0f, 0.0f, 0.0f);
            Hu3DModelPosSet(actor->model, actor->scenePos.x, actor->scenePos.y, actor->scenePos.z);
            Hu3DModelAttrChange(actor->extraModel, 0x4000, 0x4000);
            Hu3DMotionCopy(actor->model, actor->motion2);
            Hu3DMotionAttrChange(actor->model, 1, 1);
        }
    } else {
        if (minigameInstructions_StickPowerGet(port) != 0.0f) {
            actor->rot.y = atan2df(ContStkX[port], -ContStkY[port]);
            Hu3DModelRotSet(actor->model, 0.0f, actor->rot.y, 0.0f);
        }
        if (ContBtnTrg[port] & 0x8000) {
            minigameInstructions_SePlay(611);
            for (time = 0.0f; time <= 180.0f; time += 20.0f) {
                if (minigameInstructions_StickPowerGet(port) != 0.0f) {
                    actor->rot.y = atan2df(ContStkX[port], -ContStkY[port]);
                    Hu3DModelRotSet(actor->model, 0.0f, actor->rot.y, 0.0f);
                }
                Hu3DModelPosSet(actor->model, actor->scenePos.x, sindf(time) * 20.0f + actor->scenePos.y, actor->scenePos.z);
                HuPrcVSleep();
            }
            swing = 30.0f;
            for (time = 0.0f; time <= 360.0f; time += 20.0f) {
                Hu3DModelRotSet(actor->model, sindf(time) * swing, actor->rot.y, 0.0f);
                swing -= 1.5f;
                HuPrcVSleep();
            }
        }
    }
}

f32 minigameInstructions_StickPowerGet(s16 port) {
    f32 y;
    f32 x;

    x = (f32) ContStkX[port];
    y = (f32) ContStkY[port];
    return (x * x) + (y * y);
}

typedef struct { u16 first; u16 second; } FlagObjNo;
typedef struct { s32 first; s32 second; } FlagFile;

char *minigameInstructions_BallTexTbl[] = { "38mt001_DEF", "38mt002_DEF", "38mt003_DEF", "38mt004_DEF", "38mt005_DEF", "38mt006_DEF" };
FlagObjNo minigameInstructions_FlagObjNoTbl[] = { { 9, 12 }, { 9, 12 }, { 5, 8 }, { 4, 7 }, { 9, 11 }, { 5, 8 } };

FlagFile minigameInstructions_FlagFileTbl[] = {
    { 0x3C000B, 0x3C0011 },
    { 0x3C000C, 0x3C0012 },
    { 0x3C000D, 0x3C0013 },
    { 0x3C000E, 0x3C0014 },
    { 0x3C000F, 0x3C0015 },
    { 0x3C0010, 0x3C0016 }
};

s32 minigameInstructions_BagFileTbl[] = { 0x2F0000, 0x2F0002, 0x2F0004, 0x2F0006, 0x2F0008, 0x2F000A };

// For Bumper Balls and Bumper Ball Maze.
void minigameInstructions_DemoBallInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion[0] = Hu3DModelLink(actor->model);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    if (actor->player == 0) {
        actor->extraModel[1] = LoadFormFile(0x310002, 0x29D);
    }
    actor->extraModel[0] = LoadFormFile(0x310001, 0x289);
    Hu3DModelTexReplace(actor->extraModel[0], "38mt001_DEF", minigameInstructions_BallTexTbl[character]);
    Hu3DModelRemakeStatic(actor->extraModel[0]);
    Hu3DModelDynamicFree(actor->extraModel[0]);
    Hu3DModelScaleSet(actor->extraModel[0], 0.4f, 0.4f, 0.4f);
    if (minigameInstructions_MgType == 0) {
        actor->pos.z = 78.0f;
    } else {
        actor->pos.z = actor->player * 30 + 40;
    }
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y + 20.0f, actor->scenePos.z);
    Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
    actor->fwork0 = 0.0f;
}

// Ball: the actor comes into the picture.
void minigameInstructions_DemoBallEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    Hu3DModelRotSet(actor->extraModel[0], 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y + 20.0f, actor->scenePos.z);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
        Hu3DModelRotSet(actor->extraModel[0], actor->fwork0, 90.0f, 0.0f);
        actor->fwork0 += 20.0f;
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y + 20.0f, actor->scenePos.z);
    Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        Hu3DModelRotSet(actor->extraModel[0], actor->fwork0, i, 0.0f);
        actor->fwork0 += 2.0f;
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    HuPrcSleep(8);
}

// Ball: the actor leaves the picture.
void minigameInstructions_DemoBallLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        Hu3DModelRotSet(actor->extraModel[0], actor->fwork0, i, 0.0f);
        actor->fwork0 += 2.0f;
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y + 20.0f, actor->scenePos.z);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
        Hu3DModelRotSet(actor->extraModel[0], actor->fwork0, 90.0f, 0.0f);
        actor->fwork0 += 20.0f;
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(actor->model, 4, 4);
}

// Ball: the actor shows what to do.
void minigameInstructions_DemoBallMain(InstrActor *actor) {
    s16 motion = 0;
    s16 lastState;
    f32 stickX = ContStkX[GwPlayer[actor->player].port];
    f32 stickY = ContStkY[GwPlayer[actor->player].port];
    f32 dist = kmc_sqrtf(stickX * stickX + stickY * stickY);

    if (dist != 0.0f) {
        actor->rot.y = atan2df(stickX, -stickY);
        Hu3DModelRotSet(actor->model, 0.0f, actor->rot.y, 0.0f);
        Hu3DModelRotSet(actor->extraModel[0], actor->fwork1, actor->rot.y, 0.0f);
    }
    lastState = actor->state;
    if (dist == 0.0f) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
    } else if (dist <= 16.0f) {
        actor->state = 1;
        motion = Hu3DModelMotionGet(actor->motion[2]);
        actor->fwork0 += 10.0f;
        Hu3DModelRotSet(actor->extraModel[0], actor->fwork0, actor->rot.y, 0.0f);
    } else if (dist > 16.0f) {
        actor->state = 2;
        motion = Hu3DModelMotionGet(actor->motion[1]);
        actor->fwork0 += 20.0f;
        Hu3DModelRotSet(actor->extraModel[0], actor->fwork0, actor->rot.y, 0.0f);
    }
    if (lastState != actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
    if (actor->fwork0 > 360.0f) {
        actor->fwork0 -= 360.0f;
    }
}

// Pedal Power: loads what the actor needs.
void minigameInstructions_DemoPedalPowerInit(DemoPedalPowerInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion0 = Hu3DModelLink(actor->model);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion2 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x53, 0x1D);
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    actor->extraModel = LoadFormFile(0x1E0006, 0x29D);
    Hu3DModelScaleSet(actor->extraModel, 0.4f, 0.4f, 0.4f);
    Hu3DMotionAttrChange(actor->extraModel, 1, 1);
    actor->pos.z = 70.0f;
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
}

// Pedal Power: the actor comes into the picture.
void minigameInstructions_DemoPedalPowerEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    actor->fwork2 = 0.0f;
    actor->work0 = 0;
    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    for (i = 90; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[2]), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->work3 = 0;
    actor->work2 = 0;
    actor->work1 = 0;
    actor->work0 = 0;
    actor->fwork2 = 0.0f;
    Hu3DModelAttrChange(actor->extraModel[0], 4, 0);
    for (i = 0; i < 8; i++) {
        Hu3DModelPosSet(actor->extraModel[0], actor->scenePos.x + 71.0f, actor->scenePos.y - (50.0f - i / 8.0f * 50.0f), actor->scenePos.z - 203.0f);
        HuPrcVSleep();
    }
}

s16 HuAudFXStopId(s16 seId);

// Pedal Power: the actor leaves the picture.
void minigameInstructions_DemoPedalPowerLeave(DemoPedalPowerLeaveWork *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    HuAudFXStopId(0x22C);
    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion1)) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion1), 0, 8, 2);
    }
    for (i = 0; i < 8; i++) {
        Hu3DModelPosSet(actor->extraModel, actor->scenePos.x + 71.0f, actor->scenePos.y - (f32) i / 8.0f * 100.0f, actor->scenePos.z - 203.0f);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(actor->model, 4, 4);
    Hu3DModelAttrChange(actor->extraModel, 4, 4);
}

s16 MgStickRotateGet();

// Turning the stick pedals, faster after 30 frames.
void minigameInstructions_DemoPedalPowerMain(DemoPedalPowerMainWork *actor) {
    u8 port = GwPlayer[actor->player].port;
    s16 rotF = MgStickRotateGet(port, 0xE, ContStkX[port], ContStkY[port]);
    s16 lastSpeed = actor->work4;

    if (rotF != 0) {
        actor->work3 = 0;
        actor->work0++;
        actor->work4 = actor->work0 > 30 ? 4 : 2;
    } else {
        actor->work3++;
        if (actor->work3 > 30) {
            actor->work4 = 0;
        }
        actor->work0 = 0;
    }
    if (actor->work4 == 0) {
        HuAudFXStopId(0x22C);
    } else if (actor->work4 < 3) {
        if (lastSpeed == 0) {
            actor->sound = minigameInstructions_SePlay(0x22C);
        }
        minigameInstructions_SePitchSet(actor->sound, 200);
    } else {
        if (lastSpeed == 0) {
            actor->sound = minigameInstructions_SePlay(0x22C);
        }
        minigameInstructions_SePitchSet(actor->sound, 600);
    }
    actor->fwork2 += actor->work4;
    if (actor->fwork2 > 45.0f) {
        actor->fwork2 -= 45.0f;
    }
    Hu3DMotionTimeSet(actor->model, actor->fwork2);
    Hu3DMotionTimeSet(actor->extraModel, actor->fwork2);
}

// Hot Bob Omb: loads what the actor needs.
void minigameInstructions_DemoHotBobOmbInit(DemoHotBobOmbInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion0 = Hu3DModelLink(actor->model);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion2 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x5E, 0x1D);
    actor->motion3 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x6D, 0x1D);
    actor->motion4 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x46, 0x1D);
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
}

// A throws to the left, to the right or straight on.
void minigameInstructions_DemoHotBobOmbMain(DemoHotBobOmbMainWork *actor) {
    s16 port = GwPlayer[actor->player].port;
    s32 motion;

    if (ContBtnTrg[port] & 0x8000) {
        if ((s8) (ContStkX[port] / 10) < 0) {
            motion = actor->motion2;
        } else if ((s8) (ContStkX[port] / 10) > 0) {
            motion = actor->motion4;
        } else {
            motion = actor->motion3;
        }
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(motion), 0, 4, 0);
        HuPrcSleep(4);
        minigameInstructions_MotionEndWait(actor->model);
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion0), 0, 4, 2);
    }
}

// Crazy Cutter: loads what the actor needs.
void minigameInstructions_DemoCrazyCutterInit(DemoCrazyCutterInitWork *actor) {
    Vec2f screen;
    Vec pos;
    void *data;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion0 = Hu3DModelLink(actor->model);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x54, 0x1D);
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    actor->extraModel = LoadFormFile(0x1F0000, 0x289);
    data = DataRead(0x1F0008);
    actor->anim = HmfAnimCreate(HmfModelData[actor->extraModel].hmf, data, 0, "16mt000_DEF");
    Hu3DModelRemakeStatic(actor->extraModel);
    Hu3DModelDynamicFree(actor->extraModel);
    HuMemDirectFree(data);
    Hu3DModelScaleSet(actor->extraModel, 0.4f, 0.4f, 0.4f);
    actor->pos.z = actor->player * 30 + 40;
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    Hu3DModelPosSet(actor->extraModel, pos.x, pos.y, actor->scenePos.z + 10.0f);
}

// Crazy Cutter: the actor comes into the picture.
void minigameInstructions_DemoCrazyCutterEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    minigameInstructions_SePlay(0x234);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z + 10.0f);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z + 10.0f);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    HuPrcSleep(8);
}

// Crazy Cutter: the actor leaves the picture.
void minigameInstructions_DemoCrazyCutterLeave(DemoCrazyCutterLeaveWork *actor) {
    Vec2f screen;
    Vec pos;

    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        actor->pos.x -= 12.0f;
        screen.x = actor->pos.x;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->sceneZ);
        Hu3DModelPosSet(actor->extraModel, pos.x, pos.y, actor->sceneZ + 10.0f);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(actor->model, 4, 4);
    HuPrcSleep(actor->player * 8);
    HuAudFXStopId(0x234);
}

typedef struct {
    /* 0x00 */ char pad_00[76];
    /* 0x4C */ s16 vibTimer;
} DemoCrazyCutterMainWork;

// Only counts. Nothing can be tried here.
void minigameInstructions_DemoCrazyCutterMain(void *actor) {
    DemoCrazyCutterMainWork *work = actor;

    if (work->vibTimer == 0) {
        work->vibTimer = 0xA;
    }
    work->vibTimer = (s16) ((u16) work->vibTimer - 1);
}

// Group 0 wears the Bowser suit, the others have hammers.
void minigameInstructions_DemoBashNCashInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    if (actor->group == 0) {
        actor->model = LoadFormFile(0x220003, 0x299);
        actor->motion[0] = LoadFormFile(0x220004, 0x1D);
        actor->motion[1] = LoadFormFile(0x220005, 0x1D);
        actor->motion[2] = LoadFormFile(0x220006, 0x1D);
        actor->motion[3] = LoadFormFile(0x220007, 0x1D);
        actor->extraModel[0] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
        Hu3DModelObjLink(actor->extraModel[0], minigameInstructions_HeadObjTbl[character * 2], actor->model, "21_kimoti_1b-atama_3");
        Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
        Hu3DModelPosSet(actor->extraModel[0], -1000.0f, 0.0f, 0.0f);
        actor->pos.z = actor->player * 30 + 40;
        screen.x = actor->pos.x = -50.0f;
        screen.y = actor->pos.y = 150.0f;
        actor->scenePos.z = -180.0f;
    } else {
        actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
        actor->motion[0] = Hu3DModelLink(actor->model);
        Hu3DModelAttrChange(actor->motion[0], 4, 4);
        actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
        actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
        actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x41, 0x1D);
        actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x44, 0x1D);
        actor->extraModel[0] = LoadFormFile(0x220002, 0x299);
        Hu3DModelHookSet(actor->extraModel[0], actor->model, "item_hook");
        Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
        Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
        Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 2);
        actor->pos.z = actor->player * 30 + 40;
        screen.x = actor->pos.x = -50.0f;
        screen.y = actor->pos.y = 150.0f;
        actor->scenePos.z = -180.0f;
    }
    Hu3DCamScreenTo3D(0, CZoom - -180.0f, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    Hu3DModelRotSet(actor->model, 0.0f, 0.0f, 0.0f);
    actor->work0 = 0;
}

// For Bash 'n' Cash and Tug o' War. The Bowser suit has other steps.
void minigameInstructions_DemoSuitEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if (actor->group == 0) {
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_SePlay(0x24C);
            }
        } else {
            if ((actor->timer++ & 3) == 0) {
                minigameInstructions_VoicePlay(0x119, actor);
            }
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        HuPrcVSleep();
        if (actor->group == 0) {
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_SePlay(0x24C);
            }
        } else {
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_VoicePlay(0x112, actor);
            }
        }
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    HuPrcSleep(8);
}

// Suit: the actor leaves the picture.
void minigameInstructions_DemoSuitLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if (actor->group == 0) {
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_SePlay(0x24C);
            }
        } else if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if (actor->group == 0) {
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_SePlay(0x24C);
            }
        } else if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
}

typedef struct { char pad_00[0x38]; s16 player; char pad_3A[2]; u16 state; char pad_3E[0x10]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; s16 motion4; } BashNCashHammerMainWork;
void minigameInstructions_BashNCashHammerMain(BashNCashHammerMainWork *arg0);

// Bash NCash: the actor shows what to do.
void minigameInstructions_DemoBashNCashMain(InstrActor *actor) {
    s16 port;
    f32 stickX;
    f32 stickY;
    f32 power;
    f32 angle;
    f32 speed;
    f32 height;
    s16 lastState;
    s16 motion;

    if (actor->group != 0) {
        minigameInstructions_BashNCashHammerMain(actor);
        return;
    }
    port = GwPlayer[actor->player].port;
    stickX = (s8) (ContStkX[port] / 10);
    stickY = (s8) (ContStkY[port] / 10);
    power = stickX * stickX + stickY * stickY;
    if (power != 0.0f) {
        Hu3DModelRotSet(actor->model, 0.0f, atan2df(stickX, -stickY), 0.0f);
    }
    lastState = actor->state;
    if (actor->work0 != 0) {
        actor->work0--;
    }
    if ((ContBtnTrg[port] & 0x8000) && actor->work0 == 0) {
        minigameInstructions_SePlay(0x251);
        actor->state = 3;
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[2]), 0, 8, 0);
        angle = 0.0f;
        speed = 10.0f;
        height = 100.0f;
        sindf(angle);
        while (angle < 180.0f) {
            angle += speed;
            if (angle > 180.0f) {
                angle = 180.0f;
            }
            Hu3DModelPosSet(actor->model, actor->scenePos.x, sindf(angle) * height + actor->scenePos.y, actor->scenePos.z);
            HuPrcVSleep();
        }
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
        actor->work0 = 30;
        power = 0.0f;
    }
    if (power == 0.0f) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
    } else {
        actor->state = 1;
        motion = Hu3DModelMotionGet(actor->motion[1]);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_SePlay(0x24C);
        }
    }
    if (lastState != actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
}

f32 Hu3DMotionOverlayMaxTimeGet(s16 modelId);
f32 Hu3DMotionOverlayTimeGet(s16 model);

// Bash 'n' Cash: a player with a hammer.
void minigameInstructions_BashNCashHammerMain(BashNCashHammerMainWork *actor) {
    s16 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    s16 motion = 0;
    f32 dist = stickX * stickX + stickY * stickY;
    f32 time;
    s16 lastState;

    if (dist != 0.0f) {
        Hu3DModelRotSet(actor->model, 0.0f, atan2df(stickX, -stickY), 0.0f);
    }
    lastState = actor->state;
    if (ContBtnTrg[port] & 0x8000) {
        Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion4), 0);
        HuPrcSleep(18);
        minigameInstructions_SePlay(0x24D);
        do {
            HuPrcVSleep();
            time = Hu3DMotionOverlayMaxTimeGet(actor->model);
        } while (!(time <= Hu3DMotionOverlayTimeGet(actor->model)));
        Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion3), 2);
    }
    if (dist == 0.0f) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion0);
    } else if (dist <= 16.0f) {
        actor->state = 1;
        motion = Hu3DModelMotionGet(actor->motion2);
        minigameInstructions_WalkSePlay(actor, motion);
    } else if (dist > 16.0f) {
        actor->state = 2;
        motion = Hu3DModelMotionGet(actor->motion1);
        minigameInstructions_RunSePlay(actor, motion);
    }
    if (lastState != (s16) actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
}

void minigameInstructions_ModelObjReplace(s16 arg0, s16 arg1, u16 arg2);

// Shy Guy Says: loads what the actor needs.
void minigameInstructions_DemoShyGuySaysInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    s32 unused[2];
    s32 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion[0] = Hu3DModelLink(actor->model);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x5C, 0x1D);
    actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x5D, 0x1D);
    actor->extraModel[0] = LoadFormFile(minigameInstructions_FlagFileTbl[character].first, 0x29D);
    minigameInstructions_ModelObjReplace(actor->extraModel[0], actor->model, minigameInstructions_FlagObjNoTbl[character].first);
    actor->extraModel[1] = LoadFormFile(minigameInstructions_FlagFileTbl[character].second, 0x29D);
    minigameInstructions_ModelObjReplace(actor->extraModel[1], actor->model, minigameInstructions_FlagObjNoTbl[character].second);
    Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
    actor->pos.z = actor->player * 30 + 40;
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    Hu3DModelRotSet(actor->model, 0.0f, 0.0f, 0.0f);
    actor->work0 = 0;
}

// Lets an object of one model be drawn with the data of another model.
void minigameInstructions_ModelObjReplace(s16 srcModel, s16 dstModel, u16 objNo) {
    HmfData *src = HmfModelData[srcModel].hmf;
    HmfData *dst = HmfModelData[dstModel].hmf;
    HmfNodeData *node;
    HmfHierNode *hier;
    u16 i;
    u16 j;

    if (objNo < src->objNum && objNo < dst->objNum) {
        if (dst->nodes == (HmfNodeData *) -1) {
            for (j = 0; j < src->hierNum; j++) {
                hier = &dst->hier[j];
                if (hier->objNo == objNo) {
                    hier->hmf = dst;
                    hier->objNo = objNo;
                    break;
                }
            }
        } else {
            for (i = 0; i < dst->nodeNum; i++) {
                node = &dst->nodes[i];
                for (j = 0; j < node->childNum; j++) {
                    if (node->children[j] == objNo) {
                        node->hmf = src;
                        node->children[j] = objNo;
                        break;
                    }
                }
            }
        }
    }
}

// B raises one flag, A the other.
void minigameInstructions_DemoShyGuySaysMain(DemoShyGuySaysMainWork *actor) {
    u8 port;

    if (actor->calledF == 0) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion2), 0, 4, 1);
    }
    port = GwPlayer[actor->player].port;
    if (ContBtnTrg[port] & 0x4000) {
        minigameInstructions_SePlay(0x2F9);
        Hu3DMotionAttrChange(actor->model, 1, 0);
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion2), 0, 8, 0);
        minigameInstructions_MotionEndWait(actor->model);
        HuPrcSleep(10);
        Hu3DMotionAttrChange(actor->model, 4, 4);
        minigameInstructions_MotionEndWait(actor->model);
    } else if (ContBtnTrg[port] & 0x8000) {
        minigameInstructions_SePlay(0x2FA);
        Hu3DMotionAttrChange(actor->model, 1, 0);
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion3), 0, 8, 0);
        minigameInstructions_MotionEndWait(actor->model);
        HuPrcSleep(10);
        Hu3DMotionAttrChange(actor->model, 4, 4);
        minigameInstructions_MotionEndWait(actor->model);
    }
}

// Cast Aways: loads what the actor needs.
void minigameInstructions_DemoCastAwaysInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion[0] = Hu3DModelLink(actor->model);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9A, 0x1D);
    actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9B, 0x1D);
    actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9C, 0x1D);
    actor->motion[5] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x31, 0x1D);
    actor->motion[6] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x30, 0x1D);
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    actor->extraModel[0] = LoadFormFile(0x3F0003, 0x289);
    Hu3DModelPosSet(actor->extraModel[0], -10000.0f, 0.0f, 0.0f);
    Hu3DModelHookSet(actor->extraModel[0], actor->model, "item_hook");
    Hu3DModelScaleSet(actor->extraModel[0], 0.4f, 0.4f, 0.4f);
    actor->pos.z = actor->player * 30 + 40;
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
}

// Cast Aways: the actor comes into the picture.
void minigameInstructions_DemoCastAwaysEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[5]), 0, 8, 1);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    HuPrcSleep(8);
    actor->work1 = 2;
    actor->work2 = 0;
    actor->work3 = 0;
    actor->work4 = 0;
}

// Cast Aways: the actor leaves the picture.
void minigameInstructions_DemoCastAwaysLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    HuAudFXStopId(0x312);
    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(274, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(281, actor);
        }
        HuPrcVSleep();
    }
}

// Holding the stick swings the rod back, letting it go casts, and turning it reels in.
void minigameInstructions_DemoCastAwaysMain(InstrActor *actor) {
    s16 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    f32 angle;
    f32 lastAngle;
    s16 moved;
    s16 power;
    s16 frame;
    s32 old;

    if (kmc_sqrtf(stickX * stickX + stickY * stickY) == 0.0f) {
        if (actor->sound != -1) {
            minigameInstructions_SeStop(actor->sound);
        }
        actor->sound = -1;
        if (actor->work1 == 1) {
            if (actor->work4 >= 57) {
                minigameInstructions_SePlay(0x30F);
                Hu3DMotionCopy(actor->model, actor->motion[2]);
            } else if (actor->work4 >= 34) {
                minigameInstructions_SePlay(0x310);
                Hu3DMotionCopy(actor->model, actor->motion[3]);
            } else {
                minigameInstructions_SePlay(0x311);
                Hu3DMotionCopy(actor->model, actor->motion[4]);
            }
            Hu3DMotionTimeSet(actor->model, 0.0f);
            Hu3DMotionAttrChange(actor->model, 3, 0);
            minigameInstructions_MotionEndWait(actor->model);
            Hu3DMotionCopy(actor->model, actor->motion[5]);
            Hu3DMotionAttrChange(actor->model, 1, 1);
            actor->work1 = 2;
            actor->work0 = 0;
        }
        actor->work2 = 0;
        actor->work3 = 10000;
        actor->work4 = 0;
        return;
    }
    angle = atan2df(stickX, -stickY);
    moved = MgStickRotateGet(port, 0x10, ContStkX[port], ContStkY[port]);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    lastAngle = actor->work3;
    actor->work3 = angle;
    if (angle < 5.0f) {
        if (lastAngle > 355.0f) {
            lastAngle -= 360.0f;
        }
    } else if (angle > 355.0f) {
        if (lastAngle < 5.0f) {
            lastAngle += 360.0f;
        }
    }
    lastAngle -= angle;
    if ((moved != 0) & (kmc_sqrtf(lastAngle * lastAngle) > 5.0f)) {
        if (actor->work0 == 0) {
            Hu3DMotionCopy(actor->model, actor->motion[5]);
            actor->sound = minigameInstructions_SePlay(0x312);
        }
        Hu3DMotionTimeSet(actor->model, actor->work0);
        actor->work0 += 2;
        if (Hu3DModelMotionMaxTimeGet(actor->model) <= actor->work0) {
            actor->work0 = 0;
        }
        actor->work1 = 0;
        actor->work2 = 0;
        actor->work4 = 0;
        return;
    }
    if (actor->sound != -1) {
        minigameInstructions_SeStop(actor->sound);
    }
    actor->sound = -1;
    stickX = ContStkX[port];
    stickY = ContStkY[port];
    power = kmc_sqrtf(stickX * stickX + stickY * stickY);
    if (actor->work4 != power) {
        if ((power - actor->work4 >= 0 ? power - actor->work4 : -(power - actor->work4)) == 1) {
            old = actor->work4;
            actor->work4 = power - old >= 0 ? old + 1 : old - 1;
        } else {
            old = actor->work4;
            actor->work4 = power - old >= 0 ? old + 2 : old - 2;
        }
    }
    if (actor->work2 >= 6) {
        frame = actor->work4 / 80.0f * 30.0f;
        Hu3DMotionCopy(actor->model, actor->motion[6]);
        if (Hu3DModelMotionMaxTimeGet(actor->model) <= frame) {
            frame = 30;
        }
        Hu3DMotionTimeSet(actor->model, frame);
    } else {
        actor->work0 = 0;
    }
    actor->work1 = 1;
    actor->work2++;
}

// Group 0 has a hammer.
void minigameInstructions_DemoCoinBlockBashInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion[0] = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion[0], 4, 4);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    if (actor->group == 0) {
        actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x41, 0x1D);
        actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x44, 0x1D);
        actor->motion[5] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x45, 0x1D);
        actor->extraModel[0] = LoadFormFile(0x270001, 0x299);
        Hu3DModelHookSet(actor->extraModel[0], actor->model, "item_hook");
        Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
        Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 2);
        actor->pos.z = actor->player * 30 + 40;
        screen.x = actor->pos.x = -50.0f;
        screen.y = actor->pos.y = 150.0f;
        actor->scenePos.z = -180.0f;
    } else {
        actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 5, 0x1D);
        actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 9, 0x1D);
        actor->motion[5] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x1C, 0x1D);
        actor->motion[6] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 4, 0x1D);
        actor->motion[7] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 6, 0x1D);
        actor->pos.z = actor->player * 30 + 40;
        screen.x = actor->pos.x = -50.0f;
        screen.y = actor->pos.y = 150.0f;
        actor->scenePos.z = -180.0f;
    }
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    Hu3DCamScreenTo3D(0, CZoom - -180.0f, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    Hu3DModelRotSet(actor->model, 0.0f, 0.0f, 0.0f);
    actor->work0 = 0;
}

// Coin Block Bash: the actor leaves the picture.
void minigameInstructions_DemoCoinBlockBashLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(274, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(281, actor);
        }
        HuPrcVSleep();
    }
}

// Coin Block Bash: the actor shows what to do.
void minigameInstructions_DemoCoinBlockBashMain(InstrActor *actor) {
    s16 motion = 0;
    s16 port;
    f32 stickX;
    f32 stickY;
    f32 power;
    s16 lastState;

    if (actor->group != 0) {
        minigameInstructions_DemoMain(actor);
        return;
    }
    port = GwPlayer[actor->player].port;
    stickX = (s8) (ContStkX[port] / 10);
    stickY = (s8) (ContStkY[port] / 10);
    power = stickX * stickX + stickY * stickY;
    if (power != 0.0f) {
        Hu3DModelRotSet(actor->model, 0.0f, atan2df(stickX, -stickY), 0.0f);
    }
    lastState = actor->state;
    if (ContBtnTrg[port] & 0xC000) {
        minigameInstructions_SePlay(0x272);
        if (ContBtnTrg[port] & 0x8000) {
            Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion[4]), 0);
        } else {
            Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion[5]), 0);
        }
        while (1) {
            HuPrcVSleep();
            if (Hu3DMotionOverlayMaxTimeGet(actor->model) <= Hu3DMotionOverlayTimeGet(actor->model)) {
                break;
            }
        }
        Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 2);
    }
    if (power == 0.0f) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
    } else if (power <= 16.0f) {
        actor->state = 1;
        motion = Hu3DModelMotionGet(actor->motion[2]);
        minigameInstructions_RunSePlay(actor, motion);
    } else if (power > 16.0f) {
        actor->state = 2;
        motion = Hu3DModelMotionGet(actor->motion[1]);
        minigameInstructions_WalkSePlay(actor, motion);
    }
    if (lastState != actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
}

extern char *minigameInstructions_BagHookTbl[];
// Grab Bag: loads what the actor needs.
void minigameInstructions_DemoGrabBagInit(DemoGrabBagInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion0 = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion0, 4, 4);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion2 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion3 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 5, 0x1D);
    actor->motion4 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 9, 0x1D);
    actor->motion6 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 4, 0x1D);
    actor->extraModel = LoadFormFile(minigameInstructions_BagFileTbl[character], 0x299);
    Hu3DModelHookSet(actor->extraModel, actor->model, minigameInstructions_BagHookTbl[character]);
    Hu3DModelAttrChange(actor->extraModel, 0x4000, 0x4000);
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

extern s32 minigameInstructions_DollFileTbl[];

// Group 0 hangs on the crane, the others are dolls.
void minigameInstructions_DemoCraneGameInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    if (actor->group == 0) {
        actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
        actor->motion[0] = Hu3DModelLink(actor->model);
        Hu3DModelAttrChange(actor->motion[0], 4, 4);
        actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x57, 0x1D);
        actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x58, 0x1D);
        actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x59, 0x1D);
        actor->extraModel[0] = LoadFormFile(0x360001, 0x29D);
        Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
        Hu3DModelScaleSet(actor->extraModel[0], 0.4f * 0.4f, 0.4f * 0.4f, 0.4f * 0.4f);
        screen.x = actor->pos.x = actor->player * 35 + 25;
        screen.y = actor->pos.y = 130.0f;
        pos.z = 0.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        Hu3DModelRotSet(actor->model, 0.0f, 45.0f, 0.0f);
        screen.x = actor->fwork0 = actor->pos.x;
        screen.y = actor->fwork1 = actor->pos.y - 190.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, -180.0f);
        Hu3DModelRotSet(actor->extraModel[0], 0.0f, 45.0f, 0.0f);
    } else {
        actor->model = LoadFormFile(minigameInstructions_DollFileTbl[character], 0x29D);
        Hu3DModelScaleSet(actor->model, 0.4f * 0.4f, 0.4f * 0.4f, 0.4f * 0.4f);
        screen.x = actor->pos.x = actor->player * 35 + 25;
        screen.y = actor->pos.y = 130.0f;
        pos.z = 0.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        Hu3DMotionAttrChange(actor->model, 2, 2);
    }
}

// Crane Game: the actor comes into the picture.
void minigameInstructions_DemoCraneGameEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    if (actor->group == 0) {
        Hu3DModelAttrChange(actor->extraModel[0], 4, 0);
        Hu3DMotionCopy(actor->model, actor->motion[1]);
        Hu3DMotionAttrChange(actor->model, 2, 2);
        minigameInstructions_SePlay(0x2CB);
        screen.x = actor->pos.x;
        for (i = -20; i <= 140; i += 20) {
            screen.y = i;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
            screen.y -= 190.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, -180.0f);
            HuPrcVSleep();
        }
        screen.y = 130.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        screen.y -= 190.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, -180.0f);
        HuAudFXStopId(0x2CB);
        minigameInstructions_SePlay(0x2CC);
    } else {
        Hu3DModelScaleSet(actor->model, 0.16000001f, 0.16000001f, 0.16000001f);
        screen.x = actor->pos.x;
        for (i = 0; i <= 90; i += 10) {
            screen.y = 130.0f - cosdf(i) * 130.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
            HuPrcVSleep();
        }
        for (i = 0; i <= 180; i += 30) {
            screen.y = 130.0f - sindf(i) * 20.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(actor->model, 1, 1);
    }
}

// Crane Game: the actor leaves the picture.
void minigameInstructions_DemoCraneGameLeave(DemoCraneGameLeaveWork *actor) {
    Vec2f screen;
    Vec pos;
    f32 size;
    s16 i;

    if (actor->group == 0) {
        HuAudFXStopId(0x2CB);
        minigameInstructions_SePlay(0x2CB);
        screen.x = actor->pos.x;
        for (i = 130; i >= -20; i -= 20) {
            screen.y = i;
            Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
            screen.y -= 190.0f;
            Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
            Hu3DModelPosSet(actor->extraModel, pos.x, pos.y, -180.0f);
            HuPrcVSleep();
        }
        HuAudFXStopId(0x2CB);
        Hu3DModelAttrChange(actor->extraModel, 4, 4);
    } else {
        for (size = 1.0f; size >= 0.0f; size -= 0.1f) {
            Hu3DModelScaleSet(actor->model, size * 0.16000001f, ((1.0f - size) * 0.8f + 1.0f) * 0.16000001f, size * 0.16000001f);
            HuPrcVSleep();
        }
    }
    Hu3DModelAttrChange(actor->model, 4, 4);
}

// Crane Game: the actor shows what to do.
void minigameInstructions_DemoCraneGameMain(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;
    u8 port = GwPlayer[actor->player].port;

    if (actor->group == 0) {
        if (ContBtnTrg[port] & 0x8000) {
            minigameInstructions_SePlay(0x2CB);
            screen.x = actor->pos.x;
            Hu3DMotionCopy(actor->model, actor->motion[2]);
            for (i = actor->pos.y; i < actor->pos.y + 30.0f; i += 2) {
                screen.y = i;
                Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
                Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
                screen.y -= 190.0f;
                Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
                Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, -180.0f);
                HuPrcVSleep();
            }
            HuAudFXStopId(0x2CB);
            HuPrcSleep(30);
            minigameInstructions_SePlay(0x2CC);
            Hu3DMotionCopy(actor->model, actor->motion[1]);
            Hu3DMotionAttrChange(actor->model, 2, 2);
            for (i = actor->pos.y + 30.0f; i >= actor->pos.y; i -= 5) {
                screen.y = i;
                Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
                Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
                screen.y -= 190.0f;
                Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
                Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, -180.0f);
                HuPrcVSleep();
            }
            HuAudFXStopId(0x2CC);
        }
    } else if (ContBtnTrg[port] & 0x8000) {
        Hu3DMotionAttrChange(actor->model, 1, 0);
        Hu3DMotionTimeSet(actor->model, 0.0f);
        do {
            HuPrcVSleep();
        } while (!(Hu3DMotionTimeGet(actor->model) + 4.0f >= Hu3DModelMotionMaxTimeGet(actor->model)));
        Hu3DMotionAttrChange(actor->model, 1, 1);
    }
}

char *minigameInstructions_BagHookTbl[] = {
    "karada_2_1_1_1", "Luigi1-karada_1_2_1", "C002_000b-cone7_1_1_1_1", "c003_000-yoshi_body_2",
    "Luigi1-karada_2_1_1", "c005_000-cyl1_1_3"
};

s32 minigameInstructions_DollFileTbl[] = { 0x360002, 0x360003, 0x360004, 0x360005, 0x360006, 0x360007 };
