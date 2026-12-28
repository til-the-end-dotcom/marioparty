extern s32 HuSprGfxBufSize;

// All values for placing and animating a sprite, for HuSprMemberSet.
typedef struct HuSprMemberData {
    /* 0x00 */ s16 posX;
    /* 0x02 */ s16 posY;
    /* 0x04 */ s16 animNo;
    /* 0x06 */ s16 animMode;
    /* 0x08 */ f32 animSpeed;
    /* 0x0C */ u16 prio;
    /* 0x10 */ f32 scaleX;
    /* 0x14 */ f32 scaleY;
    /* 0x18 */ f32 baseRot;
    /* 0x1C */ s32 attr;
    /* 0x20 */ u8 color[4];
    /* 0x24 */ u16 alpha;
    /* 0x26 */ s16 parent;
} HuSprMemberData;
