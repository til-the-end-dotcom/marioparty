#include "common.h"
#include "2BB390.h"

typedef struct unk_800F5460 {
/* 0x00 */ s16 unk_00;
/* 0x00 */ s16 unk_02;
/* 0x00 */ s16 unk_04;
/* 0x00 */ s16 unk_06;
} unk_800F5460;

void func_800F6610_SaveDataCorrupted(void) {
    s16 temp_s2;
    s16 new_var;
    
    HuWinInit();
    temp_s2 = HuWinCreate(0x34, 0x41, 0xD9, 0x22, 0, 0);
    HuWinBGTPLvlSet(temp_s2, 0xFF);
    HuWinColorTblSet(temp_s2);
    LoadStringIntoWindow(temp_s2, (void*)0x38, -1, -1);
    HuWinMesSpeedSet(temp_s2, 0);
    new_var = HuWinCreate(0x3E, 0x8C, 0xC3, 0x14, 0, 0);
    HuWinBGTPLvlSet(new_var, 0xFF);
    HuWinColorTblSet(new_var);
    LoadStringIntoWindow(new_var, (void*)0x39, -1, -1);
    HuWinMesSpeedSet(new_var, 0);
    SetFadeInTypeAndTime(0xFF, 8);
    
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    do {
        HuPrcVSleep();
    } while (((((ContBtnTrg[0] | ContBtnTrg[1]) | ContBtnTrg[2]) | ContBtnTrg[3]) & 0xF00F) == 0);
  
    InitFadeOut(0xFF, 8);
    
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    HuWinKill(temp_s2);
    HuWinKill(new_var);
    HuWinAllKill();
    omOvlGotoEx(0x67, 0, 0x91);
    omOvlKill();
    HuPrcVSleep();
}

void func_800F67C0_SaveDataCorrupted(void) {
    omInitObjMan(0xA, 0xA);
    omSysObjInit();
    omAddPrcObj(&func_800F6610_SaveDataCorrupted, 0x1005, 0, 0);
}
