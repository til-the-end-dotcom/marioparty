#include "common.h"

// MPAL, 320 points per line, 16 bit colour, no interlace, antialiased
OSViMode osViModeMpalLan1 = {
    30, // type
    {
        0x311E, // ctrl
        320, // width
        0x4651E39, // burst
        525, // vSync
        0x40C11, // hSync
        0xC190C1A, // leap
        0x6C02EC, // hStart
        512, // xScale
        0, // vCurrent
    },
    {
        { // field 0
            0x280, // origin
            0x400, // yScale
            0x2501FF, // vStart
            0xE0204, // vBurst
            0x2, // vIntr
        },
        { // field 1
            0x280, // origin
            0x400, // yScale
            0x2501FF, // vStart
            0xE0204, // vBurst
            0x2, // vIntr
        }
    }
};
