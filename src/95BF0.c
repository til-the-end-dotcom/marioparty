// Nintendo 64 library (libultra): alSynSetPriority.

#include "common.h"
#include "PR/libaudio.h"

void alSynSetPriority(ALSynth *synth, ALVoice *voice, s16 priority) {
    voice->priority = priority;
}
