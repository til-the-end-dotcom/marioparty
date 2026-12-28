// DK's Jungle Adventure: start of the overlay.

#include "common.h"

void mb1_StartOvl(void);
void mb1_SaveInitOvl(void);
void mb1_MainOvl(void);
void mb1_ReturnOvl(void);
void mb1_NextStarOvl(void);

board_overlay_entrypoint mb1_OvlEventTbl[] = {
    {0, mb1_StartOvl},
    {1, mb1_SaveInitOvl},
    {2, mb1_MainOvl},
    {3, mb1_ReturnOvl},
    {4, mb1_NextStarOvl},
    {-1, 0}
};

// Start of the overlay: calls the function for the current event.
void mb1_OvlEntry(void) {
    ExecBoardScene(mb1_OvlEventTbl, omovlevtno);
}