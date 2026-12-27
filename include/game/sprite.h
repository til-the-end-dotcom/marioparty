#ifndef _GAME_SPRITE_H_
#define _GAME_SPRITE_H_

#include "common.h"

#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn

enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

// What the last update of an animation did, HuSprAnmFlagsGet.
#define HUSPR_ANMFLAG_UPDATE 1 // the animation ran
#define HUSPR_ANMFLAG_END 2 // it reached its end and stopped
#define HUSPR_ANMFLAG_LOOP 4 // it started over
#define HUSPR_ANMFLAG_FRAME 8 // the picture changed

#define HUSPR_ATTR_XLU 0x1000 // uses the alpha of the picture and of the sprite

typedef struct {
    /* 0x00 */ void *pixels;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 centerX;
    /* 0x0A */ u16 centerY;
} HuSprBitmap;

typedef struct HuSprCelFrame {
    /* 0x00 */ u16 imageNo;
    /* 0x02 */ u16 time;
    /* 0x04 */ u8 ofsX;
    /* 0x05 */ u8 ofsY;
    /* 0x06 */ u8 flip;
    /* 0x07 */ u8 unk07;
} HuSprCelFrame;

typedef struct HuSprCelAnm {
    /* 0x00 */ u16 frameNum;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ HuSprCelFrame *frames;
} HuSprCelAnm;

typedef struct {
    /* 0x00 */ HuSprBitmap *images;
    /* 0x04 */ HuSprCelAnm **anims;
    /* 0x08 */ void *firstPixels;
    /* 0x0C */ void *palette;
    /* 0x10 */ u16 imageNum;
    /* 0x12 */ u16 animNum;
    /* 0x14 */ s16 width;
    /* 0x16 */ s16 height;
    /* 0x18 */ u16 pixelBits;
    /* 0x1A */ u8 palColorNum;
} HuSprRes;

typedef struct HuSprite {
    /* 0x00 */ s16 memberNo;
    /* 0x02 */ s16 memberNum;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 animNo;
    /* 0x0A */ s16 animMode;
    /* 0x0C */ f32 animSpeed;
    /* 0x10 */ u16 prio;
    /* 0x14 */ f32 scaleX;
    /* 0x18 */ f32 scaleY;
    /* 0x1C */ f32 rot;
    /* 0x20 */ s32 drawAttr;
    /* 0x24 */ u8 color[4];
    /* 0x28 */ u16 alpha;
    /* 0x2A */ s16 parent;
    /* 0x2C */ union {
        f32 f;
        s32 i;
    } texScaleX;
    /* 0x30 */ union {
        f32 f;
        s32 i;
    } texScaleY;
    /* 0x34 */ u16 maskS;
    /* 0x36 */ u16 maskT;
    /* 0x38 */ s16 rectX0;
    /* 0x3A */ s16 rectY0;
    /* 0x3C */ s16 rectX1;
    /* 0x3E */ s16 rectY1;
    /* 0x40 */ s16 posX;
    /* 0x42 */ s16 posY;
    /* 0x44 */ f32 baseRot;
    /* 0x48 */ s32 attr;
    /* 0x4C */ HuSprRes *res;
    /* 0x50 */ s16 animFrame;
    /* 0x52 */ s16 imageNo;
    /* 0x54 */ u8 frameOfsX;
    /* 0x55 */ u8 frameOfsY;
    /* 0x56 */ u8 frameFlip;
    /* 0x58 */ f32 animTime;
    /* 0x5C */ u8 animFlags;
    /* 0x5E */ s16 nextSibling;
    /* 0x60 */ s16 firstChild;
    /* 0x64 */ struct HuSprite *drawNext; // next sprite in the priority-sorted draw list
    /* 0x68 */ struct HuSprite *drawPrev; // previous sprite in the priority-sorted draw list
} HuSprite; // sizeof 0x6C

typedef struct HuSprGrp {
    struct HuSprGrp *next;
    struct HuSprGrp *prev;
    s16 type; // how members follow their parent, SprBegin
    u16 memberNum;
    HuSprite *members[4]; // memberNum entries, see SprAlloc
} HuSprGrp;

#define HUSPR_GRP_MAX 256

#define HUSPR_PALANM_MAX 256

#define HUSPR_RES_MAX 256

#define HUSPR_ATTR_BILERP 0x8 // smooth texture; bits 2 and 3 are the texture filter

#define HUSPR_ATTR_AA 0x800

#define HUSPR_ATTR_NOPAUSE 0x1000000 // the animation goes on while the game is paused

#define HUSPR_PIX_BITS(pixelBits) ((pixelBits) & 0x7FFF)

#define HUSPR_ATTR_BACK 0x4000 // only drawn in the first pass, SprExec; the others are drawn over the front models again

typedef struct HuSprAnm {
    /* 0x00 */ HuSprRes *res;
    /* 0x04 */ u8 flags;
    /* 0x06 */ s16 mode;
    /* 0x08 */ s16 animNo;
    /* 0x0A */ s16 frame;
    /* 0x0C */ f32 time; // that the frame has been shown
    /* 0x10 */ f32 speed;
    /* 0x14 */ s16 imageNo; // image to show
    /* 0x16 */ u8 flip;
    /* 0x17 */ u8 ofsX;
    /* 0x18 */ u8 ofsY;
} HuSprAnm;

#define HUSPR_ATTR_FLIP_X 0x1

#define HUSPR_ATTR_FLIP_Y 0x2

#define HUSPR_ATTR_RECT 0x10000 // fills the rectangle rectX0 to rectY1

#define HUSPR_ATTR_TILE 0x30000 // the same, repeating the picture

#define HUSPR_ATTR_WRAP_S 0xC0000 // the picture repeats

#define HUSPR_ATTR_WRAP_T 0x300000

#define HUSPR_ATTR_ADDCOL 0x2000000 // the color of the sprite lightens the picture

#define HUSPR_ATTR_BLEND 0x2000 // mixes the picture with a copy of itself, as strong as the alpha

#endif
