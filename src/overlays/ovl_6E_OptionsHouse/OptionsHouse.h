#include "common.h"

void HuSndStart();
s32 HuSndClose();
void* HuSndSettingsGet();
void HuSndMonoSet(s32);
void HuSndMusRomSet(s32, s32, s32, s32, s32);
s32 HuSndSeStateGet(s16);
void Hu3DMotionSet(s16, s16);
s32 MBSavePadGet();
s32 TownMotionRead(s32);
void TownMotionWait(s16);
void MBSaveInitData();
void omVibrate(s16, s16, s16, s16);
TextWindow* HuWinPtrGet(s16);

void func_800F6750_OptionsHouse();
void func_800F6A78_OptionsHouse(omObjData*);
void func_800F6AFC_OptionsHouse();
void func_800F6BFC_OptionsHouse();
void func_800F6C90_OptionsHouse();

extern Vec3f* townCameraPos;
extern Vec3f* townCameraRot;
extern s16 townCameraPad;

extern Vec3f D_800F7EA0_OptionsHouse[];
extern Vec3f D_800F7F24_OptionsHouse[];
extern s32 D_800F800C_OptionsHouse;
extern s16 D_800F8010_OptionsHouse;
extern s16 D_800F8012_OptionsHouse;
extern s16 D_800F8310_OptionsHouse;
extern omObjData *D_800F8318_OptionsHouse;
extern omObjData *D_800F831C_OptionsHouse;
extern omObjData *D_800F8320_OptionsHouse;
extern omObjData *D_800F8324_OptionsHouse;
extern Process* D_800F8314_OptionsHouse;
