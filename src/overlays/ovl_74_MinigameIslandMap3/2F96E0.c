// Entry of the third map of Minigame Island, the ground floor of the castle.

#include "common.h"

void minigameIslandMap3_Enter(void);
void minigameIslandMap3_EnterFront(void);
void minigameIslandMap3_EnterBack(void);

board_overlay_entrypoint minigameIslandMap3_EntryTbl[] = {
    {2, minigameIslandMap3_Enter},
    {5, minigameIslandMap3_EnterFront},
    {6, minigameIslandMap3_EnterBack},
    {-1, 0}
};

// Starts the scene for the event number the overlay was called with.
void minigameIslandMap3_OvlEntry(void) {
    ExecBoardScene(minigameIslandMap3_EntryTbl, omovlevtno);
}
