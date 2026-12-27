// Minigame instructions: the entries of the overlay.

#include "common.h"
#include "MinigameInstructions.h"

void minigameInstructions_Init(void);
void minigameInstructions_Entry1(void);

board_overlay_entrypoint minigameInstructions_EntryTbl[] = {
    {0, &minigameInstructions_Init},
    {1, &minigameInstructions_Entry1},
    {1, &minigameInstructions_Entry1},
    {-1, 0}
};

// Runs the entry of the table for the event number.
void minigameInstructions_OvlEntry(void) {
    ExecBoardScene(minigameInstructions_EntryTbl, omovlevtno);
}
