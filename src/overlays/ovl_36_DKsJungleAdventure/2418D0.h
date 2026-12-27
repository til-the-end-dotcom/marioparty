extern Object *mb1_ToadObj3; // ToadObj[2]
extern Object *mb1_ToadObj5; // ToadObj[4]
extern Object *mb1_WhompBaseObj;
extern Object *mb1_WhompObj[];
extern Object *mb1_BooBaseObj;
extern Object *mb1_BooObj[];
extern Object *mb1_GateBaseObj;
extern Object *mb1_GateObj[];
extern void *mb1_GateObj2; // GateObj[1]
extern f32 mb1_CameraSpeedOld;
extern f32 mb1_CameraScrollDivOld;
extern s16 mb1_BoulderEndF;

// Work of a Whomp that changes its place.
typedef struct MB1WhompMove {
    /* 0x00 */ Object *obj;
    /* 0x04 */ BoardSpace *space;
    /* 0x08 */ BoardSpace *lookSpace;
} MB1WhompMove;
