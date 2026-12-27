extern u8 MgStageObjNo;
extern u8 MgKnockbackF;
extern s16 MgWallHitNum;
extern u8 MgFloorNoCur;
extern u8 MgShadowType;
extern f32 MgAccelDiv;
extern f32 MgFriction;
extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern f32 MgAirStickDiv;
extern f32 MgTurnDiv;
extern f32 MgStickSpeedDiv;
extern f32 MgSpeedMax;
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern f32 MgSpeedSlow;
extern f32 MgSpeedStop;
extern f32 MgFallTimeMax;
extern f32 mgAirSpeedScaleDef;
extern f64 D_800C9E70;
extern f64 D_800C9E78;
extern f64 D_800C9E90;
extern f64 D_800C9E98;
extern f32 MgFloorPushX;
extern omObjData *MgObjs[];
extern u16 MgObjNum;
extern s8 mgWallCode;
extern u16 mgBlinkHoldCnt;
extern f32 MgFloorPushZ;

#define STICK_DEAD_ZONE 8

#define STICK_IS_TILTED(x, y) (abs(x) > STICK_DEAD_ZONE || abs(y) > STICK_DEAD_ZONE)

#define STICK_IS_RELEASED(x, y) (abs(x) < STICK_DEAD_ZONE && abs(y) < STICK_DEAD_ZONE)

#define abs(x) ((x) >= 0 ? (x) : -(x))

extern s8 ContStkY[];
