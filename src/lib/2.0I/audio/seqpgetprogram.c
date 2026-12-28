#include "common.h"
#include "lib/2.0I/audio/synthInternals.h"
#include "lib/2.0I/audio/seqp.h"

s32 alSeqpGetChlProgram(ALSeqPlayer *seqp, u8 chan);

// Mario Party 2: alCSPGetChlProgram
// Libultra alCSPGetChlProgram.
s32 alSeqpGetChlProgram(ALSeqPlayer *seqp, u8 chan) {
    ALBank *bank = seqp->bank;
    ALChanState chanState = seqp->chanState[chan];
    s32 i;

    for (i = 0; i < bank->instCount; i++) {
        if (bank->instArray[i] == chanState.instrument) {
            return i;
        }
    }

    return -1;
}
