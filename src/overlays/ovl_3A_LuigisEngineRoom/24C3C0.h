// State of a door.
typedef struct MB5DoorState {
    /* 0x00 */ s16 closedF;
    /* 0x04 */ f32 height;
} MB5DoorState; // sizeof 0x8

extern Object *mb5_BowserObj;
extern Object *mb5_KoopaTroopaObj;
extern Object *mb5_PipeBaseObj;
extern Object *mb5_PipeObj[];
extern Object *mb5_BooBaseObj;
extern Object *mb5_BooObj[];
extern f32 mb5_SmokeWorkVelX; // SmokeWork[0].vel.x
extern f32 mb5_SmokeWorkVelY; // SmokeWork[0].vel.y
extern f32 mb5_SmokeWorkVelZ; // SmokeWork[0].vel.z
extern Object *mb5_SmokeObj;
extern Process *mb5_SmokeTrail;

// A cloud. stat 0: free.
typedef struct MB5Smoke {
    /* 0x00 */ s16 stat;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f vel;
} MB5Smoke;

extern MB5Smoke mb5_SmokeWork[];
