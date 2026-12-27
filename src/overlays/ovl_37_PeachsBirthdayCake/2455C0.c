// Peach's Birthday Cake: start of the overlay.

#include "common.h"

void mb2_StartOvl(void);
void mb2_SaveInitOvl(void);
void mb2_MainOvl(void);
void mb2_ReturnOvl(void);
void mb2_NextStarOvl(void);

board_overlay_entrypoint mb2_OvlEventTbl[] = {
    {0, mb2_StartOvl},
    {1, mb2_SaveInitOvl},
    {2, mb2_MainOvl},
    {3, mb2_ReturnOvl},
    {4, mb2_NextStarOvl},
    {-1, 0}
};

// Start of the overlay: calls the function for the current event.
void mb2_OvlEntry(void) {
    ExecBoardScene(mb2_OvlEventTbl, omovlevtno);
}
