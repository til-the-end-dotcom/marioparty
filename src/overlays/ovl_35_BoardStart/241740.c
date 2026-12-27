// Start of a board game: start of the overlay.

#include "common.h"

void boardStart_StartOvl(void);
void boardStart_ExecOvl(void);
void boardStart_ReturnOvl(void);

board_overlay_entrypoint boardStart_OvlEventTbl[] = {
    {0, &boardStart_StartOvl},
    {1, &boardStart_ExecOvl},
    {2, &boardStart_ReturnOvl},
    {-1, 0},
};

// Start of the overlay: calls the function for the current event.
void boardStart_OvlEntry(void) {
    ExecBoardScene(boardStart_OvlEventTbl, omovlevtno);
}
