// Yoshi's Tropical Island: start of the overlay.

#include "common.h"

void mb3_StartOvl();
void mb3_SaveInitOvl();
void mb3_MainOvl();
void mb3_ReturnOvl();
void mb3_NextStarOvl();

board_overlay_entrypoint mb3_OvlEventTbl[] = {
    { 0, mb3_StartOvl },
    { 1, mb3_SaveInitOvl },
    { 2, mb3_MainOvl },
    { 3, mb3_ReturnOvl },
    { 4, mb3_NextStarOvl },
    { -1, NULL }
};

// Start of the overlay: calls the function for the current event.
void mb3_OvlEntry(void) {
    ExecBoardScene(mb3_OvlEventTbl, omovlevtno);
}
