// Entry of the second map of Minigame Island, the cavern.

#include "common.h"

void minigameIslandMap2_Enter(void);
void minigameIslandMap2_EnterFront(void);
void minigameIslandMap2_EnterBack(void);

board_overlay_entrypoint minigameIslandMap2_EntryTbl[] = {
    { 2, minigameIslandMap2_Enter },
    { 5, minigameIslandMap2_EnterFront },
    { 6, minigameIslandMap2_EnterBack },
    { -1, NULL }
};

// Starts the scene for the event number the overlay was called with.
void minigameIslandMap2_OvlEntry(void) {
    ExecBoardScene(minigameIslandMap2_EntryTbl, omovlevtno);
}
