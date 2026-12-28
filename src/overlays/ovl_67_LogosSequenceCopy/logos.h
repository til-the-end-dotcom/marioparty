#include "PR/os.h"
#include "common.h"

//typing issues all over 2BAA10.c where this header file is included
//global functions defined in this file are not typed correctly, fix later (before removing definitions from this file)

extern board_overlay_entrypoint logosSequenceCopy_EntryTbl[];

typedef struct LogoSprite {
s16 unk0;
s16 unk2;
s32 unk4;
s16 unk8;
s16 sprGrp;
s16* animNo;
} LogoSprite;

typedef struct LeoCommand {
char unk_00[0x20];
} LeoCommand;

void logosSequenceCopy_DriveCheck(void);
void logosSequenceCopy_DiskCheck(void);
s32 LeoReadWrite(LeoCommand*, s32 direction, u32 lba, void *vaddr, u32 count, OSMesgQueue*);

s32 LeoCACreateLeoManager(OSPri comPri, OSPri intPri, OSMesg *cmdBuf, s32 cmdMsgCnt);
s32 LeoDriveExist(void);
void logosSequenceCopy_ErrorMain(void);
extern s32 LeoDriveExistBool;
extern s32 D_800ECDE8;
extern s32 logosSequenceCopy_LeoError;
void LeoReset(void);

extern const char D_800F6F80_LogosSequenceCopy[];
extern OSMesgQueue logosSequenceCopy_ResetQueue;
extern OSMesgQueue logosSequenceCopy_LeoQueue;
extern OSMesg logosSequenceCopy_ResetMesgBuf;
