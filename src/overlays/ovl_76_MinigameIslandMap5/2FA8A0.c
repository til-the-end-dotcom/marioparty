// Entry of the fifth map of Minigame Island, the 3rd floor of the castle.

#include "common.h"

void minigameIslandMap5_Enter(void);
void minigameIslandMap5_EnterFront(void);
void minigameIslandMap5_EnterBack(void);

board_overlay_entrypoint minigameIslandMap5_EntryTbl[] = {
    {2, minigameIslandMap5_Enter},
    {5, minigameIslandMap5_EnterFront},
    {6, minigameIslandMap5_EnterBack},
    {-1, 0},
};

// Starts the scene for the event number the overlay was called with.
void minigameIslandMap5_OvlEntry(void) {
    ExecBoardScene(minigameIslandMap5_EntryTbl, omovlevtno);
}
