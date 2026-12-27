// Tells the player that the saved game was damaged and has been erased.

#include "common.h"
#include "2BB390.h"

// Shows both windows until a button is pressed, then goes on to the 64DD check (ovl_67).
void saveDataCorrupted_MesMain(void) {
    s16 mesWin;
    s16 keyWin;
    
    HuWinInit();
    mesWin = HuWinCreate(0x34, 0x41, 0xD9, 0x22, 0, 0);
    HuWinBGTPLvlSet(mesWin, 0xFF);
    HuWinColorTblSet(mesWin);
    LoadStringIntoWindow(mesWin, (void*)0x38, -1, -1);
    HuWinMesSpeedSet(mesWin, 0);
    keyWin = HuWinCreate(0x3E, 0x8C, 0xC3, 0x14, 0, 0);
    HuWinBGTPLvlSet(keyWin, 0xFF);
    HuWinColorTblSet(keyWin);
    LoadStringIntoWindow(keyWin, (void*)0x39, -1, -1);
    HuWinMesSpeedSet(keyWin, 0);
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

    HuWinKill(mesWin);
    HuWinKill(keyWin);
    HuWinAllKill();
    omOvlGotoEx(0x67, 0, 0x91);
    omOvlKill();
    HuPrcVSleep();
}

// Sets up the scene.
void saveDataCorrupted_Init(void) {
    omInitObjMan(0xA, 0xA);
    omSysObjInit();
    omAddPrcObj(&saveDataCorrupted_MesMain, 0x1005, 0, 0);
}
