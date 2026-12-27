// Bowser's Magma Mountain: start of the overlay.

#include "common.h"

void mb7_StartOvl(void);
void mb7_SaveInitOvl(void);
void mb7_MainOvl(void);
void mb7_ReturnOvl(void);
void mb7_NextStarOvl(void);

board_overlay_entrypoint mb7_OvlEventTbl[] = {
{0, mb7_StartOvl},
{1, mb7_SaveInitOvl},
{2, mb7_MainOvl},
{3, mb7_ReturnOvl},
{4, mb7_NextStarOvl},
{-1, 0}
};

// Start of the overlay: calls the function for the current event.
void mb7_OvlEntry(void) {
    ExecBoardScene(mb7_OvlEventTbl, omovlevtno);
}
