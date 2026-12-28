#include "common.h"

void func_800F6610_BoardStart(void);
void func_800F6684_BoardStart(void);
void func_800F66D8_BoardStart(void);

// extern board_overlay_entrypoint D_800F6720[];
board_overlay_entrypoint D_800F6720_BoardStart[] = {
    {0, &func_800F6610_BoardStart},
    {1, &func_800F6684_BoardStart},
    {2, &func_800F66D8_BoardStart},
    {-1, 0},
};

void func_800F65E0_BoardStart(void) {
    ExecBoardScene(D_800F6720_BoardStart, omovlevtno);
}
