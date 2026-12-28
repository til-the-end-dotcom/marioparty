// Eternal Star: start of the overlay.

#include "EternalStar.h"

static board_overlay_entrypoint mb8_OvlEventTbl[] = {
    {0, &mb8_StartOvl},
    {1, &mb8_SaveInitOvl},
    {2, &mb8_MainOvl},
    {3, &mb8_ReturnOvl},
    {4, &mb8_NextStarOvl},
    {-1, 0},
};

// Start of the overlay: calls the function for the current event.
void mb8_OvlEntry(void) {
    ExecBoardScene(mb8_OvlEventTbl, omovlevtno);
}