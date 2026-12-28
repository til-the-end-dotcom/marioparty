#include "common.h"

// One item on the shelf. useNo >= 0 is the flag of an item that is in use; -1 to -3 stand for GwCommon.boardItem 2 to
// 0.
typedef struct BankItem {
s32 ownFlag;
s32 file;
Vec pos;
s32 useNo;
s32 explainMes;
s32 nameMes;
} BankItem;

s32 GWItemHaveCheck(s32);
extern BankItem mushroomBank_ItemTbl[];

extern s16 townCameraPad;
extern s32 mushroomBank_RobbedF;
extern s32 mushroomBank_DustEff;
extern Process* mushroomBank_MainProcess;
extern Vec3f* townCameraPos;
extern Vec3f* townCameraRot;
extern Vec3f mushroomBank_CameraPosTbl[];
extern Vec3f mushroomBank_CameraRotTbl[];
extern s32 mushroomBank_RobbedF;
extern s32 mushroomBank_CreditsF;
extern s32 mushroomBank_CreditsF;
extern s32 mushroomBank_RobbedF;
extern char D_800F8B58_MushroomBank[];
extern omObjData* mushroomBank_RoomObj;
void mushroomBank_CameraSet(s32);
void mushroomBank_RoomObjInit(omObjData*);
void mushroomBank_ExitWatch(omObjData*);
void mushroomBank_ExitMain(void);
void mushroomBank_MenuMain(void);
void mushroomBank_RobbedMain(void);
void mushroomBank_RoomInit(void);
void mushroomBank_ObjInit(void);
