extern s16 mbOvlBoardF;
extern s16 mbovlhisidx;
extern s16 mbOvlExitF;
extern s32 mbTurnStep;
extern s32 mbMasuEventResult;
extern s16 mbExitReq;
extern s16 mbExitWipeType;
extern s16 mbExitMusFadeF;
extern s32 mbExitOvlId;
extern s16 mbExitOvlEvent;
extern s16 mbPlayerBtnF;
extern u16 mbMgNum2vs2;
extern s16 mbPauseEnableF;
extern s16 mbKakusiMasuNo;
extern u16 mbMgNum1vs3;
extern u16 mbYobidasiNum;
extern s32 mbDiceMoveNum;
extern u16 mbMgNum4P;
extern u16 mbMgNum1P;

#define PLAYER_SPACE(p) GetAbsSpaceIndexFromChainSpaceIndex((p)->cur_chain, (p)->cur_space)
