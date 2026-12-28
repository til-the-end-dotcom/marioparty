// Wario's Battle Canyon: start of the overlay.

#include "common.h"

void mb4_StartOvl();
void mb4_SaveInitOvl();
void mb4_MainOvl();
void mb4_ReturnOvl();
void mb4_NextStarOvl();

board_overlay_entrypoint mb4_OvlEventTbl[] = {
    { 0, mb4_StartOvl },
    { 1, mb4_SaveInitOvl },
    { 2, mb4_MainOvl },
    { 3, mb4_ReturnOvl },
    { 4, mb4_NextStarOvl },
    { -1, NULL }
};

// Start of the overlay: calls the function for the current event.
void mb4_OvlEntry(void) {
    ExecBoardScene(mb4_OvlEventTbl, omovlevtno);
}
