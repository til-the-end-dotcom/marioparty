#include "common.h"

void func_800F6748_MinigameIslandMap4(void);
void func_800F6764_MinigameIslandMap4(void);
void func_800F6790_MinigameIslandMap4(void);

board_overlay_entrypoint D_800F6C20_MinigameIslandMap4[] = {
    {2, func_800F6748_MinigameIslandMap4},
    {5, func_800F6764_MinigameIslandMap4},
    {6, func_800F6790_MinigameIslandMap4},
    {-1, 0}
};

void func_800F65E0_MinigameIslandMap4(void) {
    ExecBoardScene(D_800F6C20_MinigameIslandMap4, omovlevtno);
}