// Entry of the overlay from which Minigame Island is started and continued.

#include "common.h"

void minigameIslandOverworld_Init(void);
void minigameIslandOverworld_CallExec(void);

board_overlay_entrypoint minigameIslandOverworld_EntryTbl[] = {
    {0, minigameIslandOverworld_Init},
    {1, minigameIslandOverworld_CallExec},
    {-1, 0},
};

// Starts the scene for the event number the overlay was called with.
void minigameIslandOverworld_OvlEntry(void) {
    ExecBoardScene(minigameIslandOverworld_EntryTbl, omovlevtno);
}
