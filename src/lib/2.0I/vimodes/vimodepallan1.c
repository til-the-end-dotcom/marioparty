#include "common.h"

// PAL, 320 points per line, 16 bit colour, no interlace, antialiased
OSViMode osViModePalLan1 = {
    16, // type
    {
        0x311E, // ctrl
        320, // width
        0x4541E3A, // burst
        625, // vSync
        0x170C69, // hSync
        0xC6F0C6D, // leap
        0x800300, // hStart
        512, // xScale
        0, // vCurrent
    },
    {
        { // field 0
            0x280, // origin
            0x400, // yScale
            0x5F0239, // vStart
            0x9026B, // vBurst
            0x2, // vIntr
        },
        { // field 1
            0x280, // origin
            0x400, // yScale
            0x5F0239, // vStart
            0x9026B, // vBurst
            0x2, // vIntr
        }
    }
};
