extern f64 D_800CB290;

typedef struct Unk_800C5610 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} Unk_800C5610;

#define STATUS_SWING(obj) (sinf((obj)->rot.x * 0.017453292519943295) * 0.15f)
