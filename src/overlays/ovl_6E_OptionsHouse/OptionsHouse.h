#include "common.h"

void HuSndStart(void);
s32 HuSndClose(void);
void* HuSndSettingsGet(void);
void HuSndMonoSet(s32);
void HuSndMusRomSet(s32, s32, s32, s32, s32);
s32 HuSndSeStateGet(s16);
void Hu3DMotionSet(s16, s16);
s32 MBSavePadGet(void);
s32 TownMotionRead(s32);
void TownMotionWait(s16);
void MBSaveInitData(void);
void omVibrate(s16, s16, s16, s16);
TextWindow* HuWinPtrGet(s16);
void HuWinMesColSet(s16, u8);

void optionsHouse_MenuMain(void);
void optionsHouse_ExitWatch(omObjData*);
void optionsHouse_ExitMain(void);
void optionsHouse_RoomInit(void);
void optionsHouse_ObjInit(void);

extern Vec3f* townCameraPos;
extern Vec3f* townCameraRot;
extern s16 townCameraPad;

extern Vec3f optionsHouse_CameraPosTbl[];
extern Vec3f optionsHouse_CameraRotTbl[];
extern s32 optionsHouse_EraseF;
extern s16 optionsHouse_PlayNo;
extern s16 optionsHouse_SongSet;
extern s16 optionsHouse_MesWin;
// The character that erases the saved data.
extern omObjData *optionsHouse_EraserObj;
extern omObjData *optionsHouse_ParrotObj;
extern omObjData *optionsHouse_SoundLeverObj;
extern omObjData *optionsHouse_EraseButtonObj;
extern Process* optionsHouse_MainProcess;
