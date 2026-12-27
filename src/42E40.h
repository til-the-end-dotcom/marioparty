// The picture files of a film.
typedef struct MBCharFilmFile {
    /* 0x00 */ s32 file; // of the first picture
    /* 0x04 */ u16 num;
    /* 0x06 */ char pad_06[0x2];
} MBCharFilmFile; // size 0x8

