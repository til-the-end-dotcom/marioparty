// The part of Object that this file reads through another type.
typedef struct BoardModelView {
    /* 0x00 */ char pad_00[0xC];
    /* 0x0C */ f32 posX;
    /* 0x10 */ f32 posY;
    /* 0x14 */ f32 posZ;
    /* 0x18 */ f32 dirX;
    /* 0x1C */ char pad_1C[0x4];
    /* 0x20 */ f32 dirZ;
} BoardModelView;

// The same, with fewer fields.
typedef struct BoardModelView2 {
    /* 0x00 */ char pad_00[0x18];
    /* 0x18 */ f32 dirX;
    /* 0x1C */ char pad_1C[0x4];
    /* 0x20 */ f32 dirZ;
} BoardModelView2;

extern u8 bowserVisitMarioBoard_PlayerNo; // the player of this scene
extern BoardModelView *bowserVisitMarioBoard_ToadModel;
extern BoardModelView2 *bowserVisitMarioBoard_PlatformModel;
