// Entry of the first map of Minigame Island, the main part of the island.

#include "common.h"

void minigameIslandMap1_Start(void);
void minigameIslandMap1_PlayerPosInit(void);
void minigameIslandMap1_Enter(void);
void minigameIslandMap1_EnterCave1(void);
void minigameIslandMap1_EnterCave2(void);
void minigameIslandMap1_EnterCastle1(void);
void minigameIslandMap1_EnterCastle2(void);

board_overlay_entrypoint minigameIslandMap1_EntryTbl[] = {
    { 0, minigameIslandMap1_Start },
    { 1, minigameIslandMap1_PlayerPosInit },
    { 2, minigameIslandMap1_Enter },
    { 5, minigameIslandMap1_EnterCave1 },
    { 6, minigameIslandMap1_EnterCave2 },
    { 7, minigameIslandMap1_EnterCastle1 },
    { 8, minigameIslandMap1_EnterCastle2 },
    { -1, NULL }
};

// Starts the scene for the event number the overlay was called with.
void minigameIslandMap1_OvlEntry(void) {
    ExecBoardScene(minigameIslandMap1_EntryTbl, omovlevtno);
}
