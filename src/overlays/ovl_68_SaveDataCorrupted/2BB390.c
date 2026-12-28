// Entry of the message that is shown after power-on when the saved game was damaged.

#include "common.h"

void saveDataCorrupted_Init(void);

board_overlay_entrypoint saveDataCorrupted_EntryTbl[] = {
    {0, &saveDataCorrupted_Init},
    {-1, 0},
};

// Starts the scene for the event number the overlay was called with.
void saveDataCorrupted_OvlEntry(void) {
    ExecBoardScene(saveDataCorrupted_EntryTbl, omovlevtno);
}
