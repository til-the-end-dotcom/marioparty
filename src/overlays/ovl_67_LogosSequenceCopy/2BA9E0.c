// Entry of the overlay that looks for a 64DD disk drive and starts a disk.
// The folder is called LogosSequenceCopy, but the code has nothing to do with the logos.

#include "common.h"

void logosSequenceCopy_DriveCheck(void);
void logosSequenceCopy_DiskCheck(void);

board_overlay_entrypoint logosSequenceCopy_EntryTbl[] = {
    {0, logosSequenceCopy_DriveCheck},
    {1, logosSequenceCopy_DiskCheck},
    {-1, 0},
};

// Starts the scene for the event number the overlay was called with.
void logosSequenceCopy_OvlEntry(void) {
    ExecBoardScene(logosSequenceCopy_EntryTbl, omovlevtno);
}
