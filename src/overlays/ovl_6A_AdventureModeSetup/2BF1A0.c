// Game settings: the entries of the overlay.

#include "AdventureModeSetup.h"

void adventureModeSetup_NewGameEntry(void);
void adventureModeSetup_RuleEntry(void);
void adventureModeSetup_SaveGameEntry(void);
void adventureModeSetup_StadiumEntry(void);

board_overlay_entrypoint adventureModeSetup_EntryTbl[] = {
    { 0, adventureModeSetup_NewGameEntry },
    { 1, adventureModeSetup_RuleEntry },
    { 2, adventureModeSetup_SaveGameEntry },
    { 3, adventureModeSetup_StadiumEntry },
    { -1, NULL }
};

// Starts one of the four modes.
void adventureModeSetup_OvlEntry(void) {
    ExecBoardScene(adventureModeSetup_EntryTbl, omovlevtno);
}
