// The matrix of one object of a model, without the camera.
typedef struct HmfObjMtxHook {
    /* 0x00 */ s16 objNo;
    /* 0x02 */ s16 hookId;
    /* 0x04 */ Matrix4f mtx;
    /* 0x44 */ HmfData *hmf;
} HmfObjMtxHook; // sizeof 0x48

typedef struct Unk_800F3F48 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char pad_02[0xE];
} Unk_800F3F48; // size 0x10

extern u16 Hu3DLayerModelCur;
extern s16 HuCharFaceAnimTbl[][8];

