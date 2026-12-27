#include "common.h"

void func_800F6744_MinigameIslandMap5(void);
void func_800F6760_MinigameIslandMap5(void);
void func_800F678C_MinigameIslandMap5(void);

board_overlay_entrypoint D_800F69C0_MinigameIslandMap5[] = {
    {2, func_800F6744_MinigameIslandMap5},
    {5, func_800F6760_MinigameIslandMap5},
    {6, func_800F678C_MinigameIslandMap5},
    {-1, 0},
};

void func_800F65E0_MinigameIslandMap5(void) {
    ExecBoardScene(D_800F69C0_MinigameIslandMap5, omovlevtno);
}