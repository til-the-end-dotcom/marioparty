#include "common.h"

// One item for sale. pos.w is the angle. hideCheck returns TRUE while the item is not for sale yet.
typedef struct ShopItem {
/* 0x00 */ s32 ownFlag;
/* 0x04 */ s32 modelFile;
/* 0x08 */ s32 animFile;
/* 0x0C */ Vec4f pos;
/* 0x1C */ s32 explainMes;
/* 0x20 */ s32 nameMes;
/* 0x24 */ s32 price;
/* 0x28 */ void* (*hideCheck)();
} ShopItem;

extern ShopItem mushroomShop_ItemTbl[];

extern s32 mushroomShop_BoardClearFlagTbl[];
void mushroomShop_CoinNumMain(void);
void mushroomShop_MenuMain(void);
void mushroomShop_RoomInit(void);
void mushroomShop_ObjInit(void);
void mushroomShop_ExitWatch(omObjData*);
void mushroomShop_CameraSet(s32);
extern omObjData* mushroomShop_RoomObj;
void mushroomShop_RoomObjInit(omObjData*);
extern s16 townCameraPad;
extern char D_800F8D10_MushroomShop[];
extern char D_800F8D18_MushroomShop[];
extern s16 mushroomShop_MesWin;
extern Process* mushroomShop_MainProcess;
extern GAMEMES mushroomShop_CoinGMes[];
extern s16 mushroomShop_CoinSprGrp[];
extern s16 mushroomShop_CoinLineNo;
extern s16 mushroomShop_CoinAnim;
extern u16 mushroomShop_CoinSprite;
extern Vec3f* townCameraPos;
extern Vec3f* townCameraRot;
extern Vec3f mushroomShop_CameraPosTbl[];
extern Vec3f mushroomShop_CameraRotTbl[];
extern s16 D_800F3B74;
void mushroomShop_ExitMain(void);
