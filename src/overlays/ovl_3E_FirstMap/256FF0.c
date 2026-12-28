// First map: start of the overlay.

#include "common.h"

void mbFirst_StartOvl(void);
void mbFirst_SaveInitOvl(void);
void mbFirst_MainOvl(void);

board_overlay_entrypoint mbFirst_OvlEventTbl[] = {
    {0, mbFirst_StartOvl},
    {1, mbFirst_SaveInitOvl},
    {2, mbFirst_MainOvl},
    {-1, 0}
};

// Start of the overlay: calls the function for the current event.
void mbFirst_OvlEntry(void) {
    ExecBoardScene(mbFirst_OvlEventTbl, omovlevtno);
}
