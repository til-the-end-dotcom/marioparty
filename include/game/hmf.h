#ifndef _GAME_HMF_H_
#define _GAME_HMF_H_

#include "common.h"

enum {
    HMF_TRACK_COLOR = 8,
    HMF_TRACK_SHAPE = 0xA,
    HMF_TRACK_GROUP = 0xD,
    HMF_TRACK_SKELETON = 'N'
};

#define HMF_INTERP_LINEAR 'I'

#define HMF_INTERP_BEZIER '#' // with tangents

enum {
    HMF_CHANNEL_POS = 0x17,
    HMF_CHANNEL_SCALE = 0x1B,
    HMF_CHANNEL_ROT = 0x4C,
    HMF_CHANNEL_SKL_POS = 0x4F
};

#define HMF_AXIS_X 'E'

#define HMF_AXIS_Y 'F'

#define HMF_AXIS_Z 'G'

enum {
    HMF_FACE_TRIANGLE = 0x16,
    HMF_FACE_QUAD = 0x35
};

#endif
