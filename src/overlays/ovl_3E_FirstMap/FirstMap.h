#include "common.h"
#include "spaces.h"

void mbFirst_PlayerComSet(void);
void mbFirst_ToadCreate(void);
void mbFirst_KoopaTroopaCreate(void);
void mbFirst_BooCreate(void);
void mbFirst_BowserCreate(void);
void mbFirst_HelpWinOpen(void);
void mbFirst_HelpWinClose(void);
s16 mbFirst_QuitWinExec(s32);
void mbFirst_ToadInit(void);
void mbFirst_KoopaTroopaInit(void);
void mbFirst_BooInit(void);
void mbFirst_BowserInit(void);
void mbFirst_CameraProc(void);
void mbFirst_MainProc(void);
void mbFirst_QuitProc(void);

extern s16 mbFirst_CameraMasuNo;
extern s8 HmfPauseF;
extern board_overlay_entrypoint mbFirst_OvlEventTbl[];
extern s16 mbFirst_CameraMasuNo;
extern Object* mbFirst_ToadObj;
extern Object* mbFirst_KoopaTroopaObj;
extern Object* mbFirst_BooObj;
extern Object* mbFirst_BowserObj;
extern GW_SYSTEM D_800ED154;
// Big picture of a kind of space.
typedef struct MBFirstMasuSpr {
    s16 grpId;
    s16 frameAnim;
    s16 frameColorAnim;
    s16 masuAnim;
} MBFirstMasuSpr;

