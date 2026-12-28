extern Object *mb4_Bomb1BaseObj;
extern Object *mb4_Bomb2BaseObj;
extern Object *mb4_CannonObj[];

// A cloud of smoke. stat 0: free.
typedef struct MB4Smoke {
    /* 0x00 */ s16 stat;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f vel;
} MB4Smoke; // sizeof 0x1C

extern MB4Smoke mb4_SmokeWork[20];
extern Vec3f mb4_FlyVel;
