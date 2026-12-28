#include "common.h"
#include "lib/2.0I/os/osint.h"

typedef struct {
    /* 0x00 */ s32 (*handler)(void);
    /* 0x04 */ void *sp;
} __osHwInt;

__osHwInt __osHwIntTable[5] = {
    { NULL, NULL },
    { NULL, NULL },
    { NULL, NULL },
    { NULL, NULL },
    { NULL, NULL }
};

// Not used by the game. The library has no name for it here.
__osHwInt __osHwIntDummy = { NULL, NULL };

void __osSetHWIntrRoutine(OSHWIntr interrupt, s32 (*handler)(void), void *sp) {
    register u32 saveMask = __osDisableInt();

    __osHwIntTable[interrupt].handler = handler;
    __osHwIntTable[interrupt].sp = sp;
    __osRestoreInt(saveMask);
}
