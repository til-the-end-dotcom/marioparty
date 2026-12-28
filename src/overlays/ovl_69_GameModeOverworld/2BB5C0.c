// Entry of Mushroom Village, the main menu of the game.

#include "common.h"

void gameModeOverworld_VillageInit(void);

board_overlay_entrypoint gameModeOverworld_EntryTbl[] = {
    {0, &gameModeOverworld_VillageInit},
    {-1, NULL},
};

// Starts the scene for the event number the overlay was called with.
void gameModeOverworld_OvlEntry(void) {
    ExecBoardScene(gameModeOverworld_EntryTbl, omovlevtno);
}
