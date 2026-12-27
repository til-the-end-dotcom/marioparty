// Rumble of the players' controllers on the board.

#include "common.h"
#include "game/board.h"

void sMBPlayerVibrateProc(void);

void omVibrate(s16 player, s16 duration, s16 off, s16 on);

// Rumble a player's controller with one of six preset patterns.
void MBPlayerVibrate(s32 playerNo, s32 vibrationStrength) {
    s16 duration;
    s16 off;
    s16 on;
    s16 playerIndex;

    playerIndex = playerNo;
    if ((s16) playerNo == -1) {
        playerIndex = GetCurrentPlayerIndex();
    }
    switch ((s16) vibrationStrength) {
    case 0:
        duration = 5;
        off = 0;
        on = 5;
        omVibrate(playerIndex, duration, off, on);
        break;
    case 1:
        duration = 2;
        off = 3;
        on = 0xA;
        omVibrate(playerIndex, duration, off, on);
        break;
    case 2:
        duration = 0xA;
        off = 0;
        on = 0xA;
        omVibrate(playerIndex, duration, off, on);
        break;
    case 3:
        duration = 0x14;
        off = 0;
        on = 0x14;
        omVibrate(playerIndex, duration, off, on);
        break;
    case 4:
        duration = 2;
        off = 2;
        on = 0x14;
        omVibrate(playerIndex, duration, off, on);
        break;
    case 5:
        duration = 0x1E;
        off = 0;
        on = 0x1E;
        omVibrate(playerIndex, duration, off, on);
        break;
    }
}

// Repeat the pattern with a pause in between.
void sMBPlayerVibrateProc(void) {
    MBVibrateWork* work;

    work = HuPrcCurrentGet()->user_data;
    while (1) {
        MBPlayerVibrate(work->playerNo, work->vibrateStrength);
        HuPrcSleep(work->sleepTime);        
    }
}

// Start a rumble that repeats. sleepTime is the pause between two patterns.
MBVibrateWork* MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime) {
    Process* proc;
    MBVibrateWork* work;

    work = MallocTemp(sizeof(MBVibrateWork));
    if (work != NULL) {
        work->playerNo = playerNo;
        work->vibrateStrength = vibrateStrength;
        work->sleepTime = sleepTime - 1;
        proc = omAddPrcObj(sMBPlayerVibrateProc, 0x1005, 0, 0);
        work->proc = proc;
        proc->user_data = work;
    }
    return work;
}

// Stop a controller vibration process and free its work memory. NULL is ignored.
void MBPlayerVibrateObjKill(MBVibrateWork* work) {
    if (work != NULL) {
        EndProcess(work->proc);
        FreeTemp(work);
    }
}
