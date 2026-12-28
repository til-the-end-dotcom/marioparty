// Luigi's Engine Room: start of the overlay.

#include "common.h"

void mb5_StartOvl();
void mb5_SaveInitOvl();
void mb5_MainOvl();
void mb5_ReturnOvl();
void mb5_NextStarOvl();

board_overlay_entrypoint mb5_OvlEventTbl[] = {
    { 0, mb5_StartOvl },
    { 1, mb5_SaveInitOvl },
    { 2, mb5_MainOvl },
    { 3, mb5_ReturnOvl },
    { 4, mb5_NextStarOvl },
    { -1, NULL }
};

// Start of the overlay: calls the function for the current event.
void mb5_OvlEntry(void) {
    ExecBoardScene(mb5_OvlEventTbl, omovlevtno);
}
