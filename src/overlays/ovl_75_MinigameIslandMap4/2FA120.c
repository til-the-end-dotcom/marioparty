// Entry of the fourth map of Minigame Island, the 2nd floor of the castle.

#include "common.h"

void minigameIslandMap4_Enter(void);
void minigameIslandMap4_EnterFront(void);
void minigameIslandMap4_EnterBack(void);

board_overlay_entrypoint minigameIslandMap4_EntryTbl[] = {
    {2, minigameIslandMap4_Enter},
    {5, minigameIslandMap4_EnterFront},
    {6, minigameIslandMap4_EnterBack},
    {-1, 0}
};

// Starts the scene for the event number the overlay was called with.
void minigameIslandMap4_OvlEntry(void) {
    ExecBoardScene(minigameIslandMap4_EntryTbl, omovlevtno);
}
