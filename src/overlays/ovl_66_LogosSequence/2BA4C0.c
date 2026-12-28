// Entry of the logo sequence that runs after power-on. Mario Party 2 has the same code in its boot overlay.

#include "common.h"

void logosSequence_Start(void);
void logosSequence_StartSkippable(void);

board_overlay_entrypoint logosSequence_EntryTbl[] = {
    {0, logosSequence_Start},
    {1, logosSequence_StartSkippable},
    {-1, 0},
};

// Starts the scene for the event number the overlay was called with.
void logosSequence_OvlEntry(void) {
    ExecBoardScene(logosSequence_EntryTbl, omovlevtno);
}
