// Mario's Rainbow Castle: start of the overlay.

#include "common.h"

extern void mb6_StartOvl(void);
extern void mb6_SaveInitOvl(void);
extern void mb6_MainOvl(void);
extern void mb6_ReturnOvl(void);
extern void mb6_NextStarOvl(void);

board_overlay_entrypoint mb6_OvlEventTbl[] = {
{0, mb6_StartOvl},
{1, mb6_SaveInitOvl},
{2, mb6_MainOvl},
{3, mb6_ReturnOvl},
{4, mb6_NextStarOvl},
{-1, 0}
};

// Start of the overlay: calls the function for the current event.
void mb6_OvlEntry(void) {
    ExecBoardScene(mb6_OvlEventTbl, omovlevtno);
}