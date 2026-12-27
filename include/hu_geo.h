#ifndef _HU_GEO_H_
#define _HU_GEO_H_

// Types of the maths library (9CCA0.c to B2350.c).

// A fixed-point matrix of the RSP. Every word has the halves of two neighbouring numbers of a row:
// first the whole parts of the 16 numbers, then the parts after the point.
typedef struct HuMtxL {
    /* 0x00 */ s32 int00;
    /* 0x04 */ s32 int02;
    /* 0x08 */ s32 int10;
    /* 0x0C */ s32 int12;
    /* 0x10 */ s32 int20;
    /* 0x14 */ s32 int22;
    /* 0x18 */ s32 int30;
    /* 0x1C */ s32 int32;
    /* 0x20 */ s32 frac00;
    /* 0x24 */ s32 frac02;
    /* 0x28 */ s32 frac10;
    /* 0x2C */ s32 frac12;
    /* 0x30 */ s32 frac20;
    /* 0x34 */ s32 frac22;
    /* 0x38 */ s32 frac30;
    /* 0x3C */ s32 frac32;
} HuMtxL; // sizeof 0x40

// Sine and cosine of one angle.
typedef struct HuSinCos {
    /* 0x00 */ f32 s;
    /* 0x04 */ f32 c;
} HuSinCos; // sizeof 0x08

// Sines and cosines of the angles around x, y and z.
typedef struct HuSinCosXYZ {
    /* 0x00 */ f32 sx;
    /* 0x04 */ f32 cx;
    /* 0x08 */ f32 sy;
    /* 0x0C */ f32 cy;
    /* 0x10 */ f32 sz;
    /* 0x14 */ f32 cz;
} HuSinCosXYZ; // sizeof 0x18

// Edges of the picture for HuGuOrthoVF and HuGuFrustumVF.
typedef struct HuGuEdgeParam {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 right;
    /* 0x08 */ f32 bottom;
    /* 0x0C */ f32 top;
    /* 0x10 */ f32 near;
    /* 0x14 */ f32 far;
    /* 0x18 */ f32 scale;
} HuGuEdgeParam; // sizeof 0x1C

// Arguments of HuGuPerspectiveVF.
typedef struct HuGuPerspectiveParam {
    /* 0x00 */ f32 fovy;
    /* 0x04 */ f32 aspect;
    /* 0x08 */ f32 near;
    /* 0x0C */ f32 far;
    /* 0x10 */ f32 scale;
} HuGuPerspectiveParam; // sizeof 0x14

// Arguments of HuGuLookAtHiliteVF.
typedef struct HuGuHiliteParam {
    /* 0x00 */ Vec3f eye;
    /* 0x0C */ Vec3f at;
    /* 0x18 */ Vec3f up;
    /* 0x24 */ Vec3f light1;
    /* 0x30 */ Vec3f light2;
    /* 0x3C */ s32 twidth;
    /* 0x40 */ s32 theight;
} HuGuHiliteParam; // sizeof 0x44

#endif
