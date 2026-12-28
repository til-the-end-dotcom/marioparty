// Maths library: camera matrices (HuGuLookAtReflectBasisVF and HuGuLookAtVF).

#include "common.h"

// The three axes of the camera, and 4 bytes that nothing uses.
typedef struct HuGuBasis {
    /* 0x00 */ Vec3f axis[3];
    /* 0x24 */ s32 unk_24;
} HuGuBasis; // sizeof 0x28
void HuGuLookAtBasisVF(Matrix4f m, Vec3f *eye, Vec3f *basis);

// HuGuLookAtBasisVF with the two directions for reflections.
void HuGuLookAtReflectBasisVF(void *m, LookAt *l, void *eye, Vec3f *basis) {
    HuGuLookAtBasisVF((s32) m, (s32) eye, (HuGuBasis *) basis);
    l->l[0].l.dir[0] = basis[0].x * 127.0f;
    l->l[0].l.dir[1] = basis[0].y * 127.0f;
    l->l[0].l.dir[2] = basis[0].z * 127.0f;
    l->l[1].l.dir[0] = basis[1].x * 127.0f;
    l->l[1].l.dir[1] = basis[1].y * 127.0f;
    l->l[1].l.dir[2] = basis[1].z * 127.0f;
    l->l[0].l.col[0] = 0;
    l->l[0].l.col[1] = 0;
    l->l[0].l.col[2] = 0;
    l->l[0].l.pad1 = 0;
    l->l[0].l.colc[0] = 0;
    l->l[0].l.colc[1] = 0;
    l->l[0].l.colc[2] = 0;
    l->l[0].l.pad2 = 0;
    l->l[1].l.col[0] = 0;
    l->l[1].l.col[1] = 0x80;
    l->l[1].l.col[2] = 0;
    l->l[1].l.pad1 = 0;
    l->l[1].l.colc[0] = 0;
    l->l[1].l.colc[1] = 0x80;
    l->l[1].l.colc[2] = 0;
    l->l[1].l.pad2 = 0;
}

// HuGuLookAtF with vectors.
void HuGuLookAtVF(s32 m, s32 eye) {
    HuGuBasis basis;

    HuGuLookAtBasisVF(m, eye, &basis);
}