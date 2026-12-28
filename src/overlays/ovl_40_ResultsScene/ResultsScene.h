#include "common.h"
#include "PR/os.h"

void MBSprSlotInit(void);
void MBSprSetInit(void);
void resultsScene_RankCreate(void);
void resultsScene_Main(void);
extern s32 resultsScene_PlayerCoin[4];
// Coins of the human players that still have to go into the box.
extern s32 resultsScene_CoinTotal;
extern s32 resultsScene_StarTotal;
void resultsScene_ExitWatch(omObjData*);
extern s16 resultsScene_Char1GroupNo;
extern s32 resultsScene_Char1Anim[4];
extern s16 resultsScene_Char2GroupNo;
extern s32 resultsScene_Char2Anim[4];
extern s16 resultsScene_BoardNameGroupNo;
extern s16 resultsScene_BoardNameAnimNo;
extern s16 resultsScene_CursorGroupNo;
extern s16 resultsScene_CursorAnimNo;
extern s16 resultsScene_PlayTypeGroupNo;
extern s16 resultsScene_PlayTypeAnimNo;
extern s16 resultsScene_ArrowGroupNo;
extern s32 resultsScene_ArrowAnim[2];
extern s16 resultsScene_ListIconGroupNo;
extern s32 resultsScene_ListIconAnim[11];
extern MBGuide* resultsScene_GuideWin;
extern s32 resultsScene_ListWin[11];
extern void* resultsScene_CursorObj;
extern s16 D_800ED144;

// Lower half of the second entry of SumNumGroup.
extern s16 resultsScene_SumStarGroupNo;
void MBBackTPLvlSet(s32);
extern s32 resultsScene_BackNoTbl[];
void resultsScene_BackInit(void);

extern Object* resultsScene_BoxObj;
extern Object* resultsScene_CoinObj[0x14];
extern Object* resultsScene_StarObj[7];
extern Process* resultsScene_NumProc[2];
extern s32 resultsScene_SumNumGroup[2];
extern s32 resultsScene_SumNumAnim[1];
extern GAMEMES resultsScene_CrossMes[];
// Second entry of CrossMes.
extern GAMEMES resultsScene_CrossMes2[];
void resultsScene_ExitMain(omObjData *arg0);
