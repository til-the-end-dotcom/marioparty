#ifndef _GAME_HMFMAN_H_
#define _GAME_HMFMAN_H_

#include "common.h"

#define HU3D_ATTR_DISPOFF 0x4 // not drawn

typedef struct Hu3DGrid {
    /* 0x00 */ s32 numX;
    /* 0x04 */ s32 numZ;
    /* 0x08 */ f32 cellW;
    /* 0x0C */ f32 cellD;
    /* 0x10 */ void *hitFaces;
    /* 0x14 */ s16 *objNo;
    /* 0x18 */ s16 *objNo2;
    /* 0x1C */ s16 *objNo3;
    /* 0x20 */ void *cells;
} Hu3DGrid;

#define HU3D_MODEL_MAX 128

// The area of a camera: only what is inside is drawn.
typedef struct HmfGridCone {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 len;
    /* 0x14 */ f32 dist;
} HmfGridCone;

typedef struct HmfBakedMotion {
    /* 0x00 */ s16 length;
    /* 0x02 */ s16 step;
    /* 0x04 */ s16 *mtxNo;
    /* 0x08 */ f32 (*mtx)[4][4];
} HmfBakedMotion;

typedef struct HmfMotionCurve {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 axis;
    /* 0x02 */ u8 interp; // 'I' linear, '#' with tangents
    /* 0x03 */ u8 attr;
    /* 0x04 */ s16 flags; // HMF_CURVE_OFF
    /* 0x06 */ s16 unk06;
    /* 0x08 */ u16 target;
    /* 0x0A */ s16 timeIdx;
    /* 0x0C */ s16 valueIdx;
    /* 0x0E */ s16 count;
} HmfMotionCurve;

typedef struct Hu3DMotionInfo {
    /* 0x00 */ u8 trackNum;
    /* 0x01 */ char unk01[1];
    /* 0x02 */ s16 length;
    /* 0x04 */ HmfMotionCurve **tracks;
    /* 0x08 */ u8 *trackTypes;
    /* 0x0C */ s16 *times;
    /* 0x10 */ f32 *values;
    /* 0x14 */ s32 hookData;
} Hu3DMotionInfo; // sizeof 0x18

// A prepared motion file. The offsets count from the start of the file.
typedef struct {
    /* 0x00 */ s32 tag;
    /* 0x04 */ s32 size; // without the tag and this field
    /* 0x08 */ char unk08[1];
    /* 0x09 */ u8 trackNum;
    /* 0x0A */ u16 length;
    /* 0x0C */ s32 trackTypesOfs;
    /* 0x10 */ s32 timesOfs;
    /* 0x14 */ s32 valuesOfs;
    /* 0x18 */ s32 trackOfs[1]; // trackNum entries, each leads to a HmfMotionCurve
} Hu3DMotionFile;

typedef struct HmfAnimBmp {
    /* 0x00 */ void *data;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ s16 centerX;
    /* 0x0A */ s16 centerY;
} HmfAnimBmp; /* 0x0C */

typedef struct HmfAnimFrame {
    /* 0x00 */ s16 imageNo;
    /* 0x02 */ s16 time;
    /* 0x04 */ u8 ofsX;
    /* 0x05 */ u8 ofsY;
    /* 0x06 */ u8 flip;
    /* 0x07 */ char unk7;
} HmfAnimFrame;

typedef struct HmfAnimBank {
    /* 0x00 */ s16 frameNum;
    /* 0x02 */ s16 totalTime;
    /* 0x04 */ HmfAnimFrame *frames;
} HmfAnimBank;

typedef struct HmfAnimData {
    /* 0x00 */ s16 bmpNum;
    /* 0x02 */ s16 bankNum;
    /* 0x04 */ s16 colorNum;
    /* 0x06 */ s16 flags;
    /* 0x08 */ s16 refCount;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ HmfAnimBmp *images;
    /* 0x10 */ HmfAnimBank *banks;
    /* 0x14 */ void *palette;
} HmfAnimData;

typedef struct {
    /* 0x00 */ s16 **faces;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 index; // next face to read
} HmfHitList;

typedef s32 (*Hu3DAnimHitFunc)();

#define HU3D_MOTATTR_PAUSE 1

#define HU3D_MOTATTR_STOP 8 // the same as PAUSE

#define HU3D_MOTATTR_REV 4 // backwards

#define HU3D_MOTATTR_LOOP 2

typedef struct HmfAnimPlayer {
    /* 0x00 */ s16 dataNo;
    /* 0x02 */ s16 frameNo;
    /* 0x04 */ s16 bankNo;
    /* 0x06 */ s16 time;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ u8 attr;
    /* 0x0B */ u8 speed;
} HmfAnimPlayer;

#define HMFANIM_ATTR_STOP 1

#define HMFANIM_ATTR_ONCE 2 // stays on the last frame

#define HU3D_ATTR_UCODE_MASK 0x1C00U // microcode that draws the model, HU3D_ATTR_UCODE

#define HU3D_ATTR_UCODE(attr) (((attr) >> 10) & 7)

#define HMFSPR_ATTR_HIDE_END 0x4 // is hidden after the last frame

#define HU3D_LAYER_MASK 6

#define HU3D_LAYER_SCREEN 6 // once, after all cameras

#define HU3D_MOTION_MAX 128

#define HU3D_MOTION_TAG(motion) ((motion) + 10356)

#define HU3D_MODEL_TAG(modelId) (10000 + (modelId) * 2)

#define HU3D_ATTR_STATIC 0x1 // the display lists are built once; without it they are made again for every frame

#define HU3D_LAYER_SORT 4 // among the other models, with a position of its own

#define HU3D_LAYER_BACK 0 // before the other models

#define HU3D_LAYER_FRONT 2 // after the other models

#define HU3D_ATTR_HOOK 0x4000 // placed on an object of another model, Hu3DModelHookSet

#define HU3D_ATTR_FREE_FILE 0x8 // free the file after loading it

#define HMF_OBJATTR_BILLBOARD 0x70000000 // turned to the camera

#define HMFSPR_ATTR_NO_ZBUF 0x100

#define HU3D_ATTR_ZBUF_MASK 0x180 // 0 and 0x100 leave the depth buffer out

#define HU3D_ATTR_BLANK 0x80000 // color and alpha are always 0

#define HU3D_ATTR_COLOR 0x10000 // colored with Hu3DModelColorSet

#define HMF_OBJATTR_VTXCOLOR 0x200000 // only the shade color and alpha, translucent

#define HU3D_ATTR_AA_MASK 0x60 // antialiasing: AA_FULL, AA_EDGE or none

#define HU3D_ATTR_AA_FULL 0x20

#define HU3D_ATTR_AA_EDGE 0x40

#define HMF_OBJATTR_CUTOUT 0x8000 // dithered alpha, written to the depth buffer

#define HU3D_ATTR_TEX_OPAQUE 0x20000 // textures have no holes

#define HMFSPR_ATTR_ENDED 0x80 // the last frame has been shown

#define HMFSPR_ATTR_COLOR 0x40 // changes color, HmfSprColorFadeSet and HmfSprColorKeySet

#define HMF_OBJATTR_XLU 0x10000 // translucent: drawn after the others, far ones first

#define HMFSPR_ATTR_FILTER_MASK 0x18 // texture filter, an index into HmfSprFilterTbl

#define HMFSPR_ATTR_STOP 0x1

#define HU3D_ATTR_NOPAUSE 0x8000 // the motion goes on while the game is paused

#define HMFSPR_ATTR_HOLD 0x2 // stays on the last frame

typedef struct {
    /* 0x00 */ f32 unk00;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 r;
} HmfGridCircle;

#endif
