// Entry of the Minigame Stadium board. Mario Party 2 has the same board as "stadium".

#include "common.h"
#include "311E90.h"

board_overlay_entrypoint minigameStadiumStart_EntryTbl[] = {
    {0, minigameStadiumStart_Init},
    {1, minigameStadiumStart_PlayerPosInit},
    {2, minigameStadiumStart_OvlEntry1},
    {3, minigameStadiumStart_OvlEntry2},
    {-1, 0}
};


// Starts the scene for the event number the overlay was called with.
void minigameStadiumStart_OvlEntry(void) {
    ExecBoardScene(minigameStadiumStart_EntryTbl, omovlevtno);
}
