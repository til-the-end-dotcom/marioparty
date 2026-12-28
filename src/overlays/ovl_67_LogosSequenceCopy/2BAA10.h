extern s32 logosSequenceCopy_LeoError;
extern s16 D_800F6F72_LogosSequenceCopy;
extern s32 D_80400000;
extern s32 D_80400004;

typedef struct UnkDiskID {
    /* 0x00 */ u8 gameName[4];
    /* 0x04 */ u8 unk_04[0x1C];
} UnkDiskID; // sizeof 0x20

extern OSMesg logosSequenceCopy_LeoMesgBuf[];
