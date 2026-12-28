#include "common.h"

s32 moveDoorsLuigiBoard_ChoiceGet(s32 winId, u8 *enabled);
void sMBWinInputExec(s32 winId, s32 playerNo);
void moveDoorsLuigiBoard_Main(void);
void moveDoorsLuigiBoard_ModelInit(void);
void moveDoorsLuigiBoard_BackInit(void);
void moveDoorsLuigiBoard_ExitCheck(omObjData*);
void moveDoorsLuigiBoard_ModelKill(void);
void moveDoorsLuigiBoard_BackKill(void);
void moveDoorsLuigiBoard_ExitWait(void);
extern s16 D_800ED156;
extern s32 moveDoorsLuigiBoard_IsMapRequested;
extern s32 moveDoorsLuigiBoard_IsMapRequested;
extern s32 moveDoorsLuigiBoard_IsMapRequested;
extern omObjData* mbPlayerMotTbl[];
extern Vec3f moveDoorsLuigiBoard_KeeperPos;
extern Vec3f moveDoorsLuigiBoard_PlayerPos;
extern s32 moveDoorsLuigiBoard_KeeperMotions[];
extern Object* moveDoorsLuigiBoard_KeeperModel;
extern Object* moveDoorsLuigiBoard_PlayerModel;

typedef struct MoveDoorsChanceTbl {
    /* 0x00 */ u8 *rows[8];
} MoveDoorsChanceTbl;

extern MoveDoorsChanceTbl moveDoorsLuigiBoard_ComChanceTbl;
extern u8 moveDoorsLuigiBoard_PlayerNo; // the player of this scene
