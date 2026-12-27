#include "common.h"

void func_800F6758_MinigameIslandMap3(void);
void func_800F6774_MinigameIslandMap3(void);
void func_800F67A0_MinigameIslandMap3(void);

board_overlay_entrypoint D_800F6EE0_MinigameIslandMap3[] = {
    {2, func_800F6758_MinigameIslandMap3},
    {5, func_800F6774_MinigameIslandMap3},
    {6, func_800F67A0_MinigameIslandMap3},
    {-1, 0}
};

void func_800F65E0_MinigameIslandMap3(void) {
    ExecBoardScene(D_800F6EE0_MinigameIslandMap3, omovlevtno);
}