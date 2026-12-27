// Platform Peril: the course, the coins and the players.
// The course is made of 15 or 16 parts by chance. For the computer players there is a map of it with 12 columns.
#include "PlatformPeril.h"

void platformPeril_CloudMain(omObjData *obj);
void platformPeril_PartMain(void);
void platformPeril_PlatformMain(omObjData *obj);
void platformPeril_StartMain(omObjData *obj);

f32 platformPeril_FrontZ = 0.0f; // how far the first player has got
s32 platformPeril_StartX[] = { -300, -100, 100, 300 };

PartMap platformPeril_PartMaps[] = { // map of each kind of part, for the computer players
    {
        48,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        60,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        72,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x03, 0x03, 0x03,
            0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        60,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        60,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x03, 0x03, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        60,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x03, 0x03, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        60,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01,
            0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        60,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01,
            0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        60,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02,
            0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x02, 0x02, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        72,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03,
            0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        72,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x03, 0x02, 0x02,
            0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        72,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x03, 0x03, 0x03,
            0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        72,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x03, 0x03, 0x03, 0x03,
            0x03, 0x03, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        72,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x03, 0x03, 0x03, 0x03,
            0x03, 0x03, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
    {
        72,
        {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
            0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02,
            0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03,
            0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x02, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        },
    },
};

// the parts of the course: 1: ground far below, 2: short platform, 3: long platform, 4 and 10: the same with a wall, 16: background, 17: start, 18:
// goal
CoursePart platformPeril_Course[] = {
    { { 1 }, 0, platformPeril_PartMain, 0.0f, 50.0f, 100.0f, 0.0f, 0.0f, 0.0f },
    { { 17 }, 0, platformPeril_StartMain, 0.0f, 50.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 16 }, 0, platformPeril_CloudMain, -2500.0f, 50.0f, 3000.0f, 0.0f, 0.0f, 0.0f },
    { { 16 }, 0, platformPeril_CloudMain, -2500.0f, 50.0f, 2000.0f, 0.0f, 0.0f, 0.0f },
    { { 16 }, 0, platformPeril_CloudMain, -2500.0f, 50.0f, 1000.0f, 0.0f, 0.0f, 0.0f },
    { { 16 }, 0, platformPeril_CloudMain, -2500.0f, 50.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 16 }, 0, platformPeril_CloudMain, -2500.0f, 50.0f, -1000.0f, 0.0f, 0.0f, 0.0f },
    { { 16 }, 0, platformPeril_CloudMain, -2500.0f, 50.0f, -2000.0f, 0.0f, 0.0f, 0.0f },
    { { 16 }, 0, platformPeril_CloudMain, -2500.0f, 50.0f, -3000.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0 }, 0, NULL, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};

CoursePart platformPeril_CourseParts[] = { // the parts to choose from
    { { 18 }, 0, platformPeril_PartMain, 0.0f, 50.0f, 2000.0f, 0.0f, 0.0f, 0.0f },
    { { 2 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 500.0f, 10000.0f, 0.0f, 150.0f },
    { { 3 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 600.0f, 10000.0f, 0.0f, 200.0f },
    { { 4 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 500.0f, -500.0f, 0.0f, 150.0f },
    { { 4 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 500.0f, -300.0f, 0.0f, 150.0f },
    { { 4 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 500.0f, -100.0f, 0.0f, 150.0f },
    { { 4 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 500.0f, 100.0f, 0.0f, 150.0f },
    { { 4 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 500.0f, 300.0f, 0.0f, 150.0f },
    { { 4 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 500.0f, 500.0f, 0.0f, 150.0f },
    { { 10 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 600.0f, -500.0f, 0.0f, 200.0f },
    { { 10 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 600.0f, -300.0f, 0.0f, 200.0f },
    { { 10 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 600.0f, -100.0f, 0.0f, 200.0f },
    { { 10 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 600.0f, 100.0f, 0.0f, 200.0f },
    { { 10 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 600.0f, 300.0f, 0.0f, 200.0f },
    { { 10 }, 0, platformPeril_PlatformMain, 0.0f, 51.0f, 600.0f, 500.0f, 0.0f, 200.0f },
};

CoinPlace platformPeril_CoinPlaces[30] = { 0 };
s32 platformPeril_Coins[5] = { 0 };

// Has no code in it.
void platformPeril_CoinMain(void) {
}

// Sets the camera to its first place.
void platformPeril_CameraInit(void) {
    u8 view;

    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    Center.x = platformPeril_IntroCameraKeys[0].x;
    Center.y = platformPeril_IntroCameraKeys[0].y;
    Center.z = platformPeril_IntroCameraKeys[0].z;
    CRot.x = platformPeril_IntroCameraKeys[0].rotX;
    CRot.y = platformPeril_IntroCameraKeys[0].rotY;
    CRot.z = platformPeril_IntroCameraKeys[0].rotZ;
    CZoom = platformPeril_IntroCameraKeys[0].zoom;
}

// Chooses the parts of the course, sets up to three coins on them and makes the map for the computer players.
void platformPeril_CourseMake(CoursePart *course) {
    u8 *map = (u8 *) platformPeril_CourseMap;
    s32 mapPos = 0;
    PartOrder order = { { 5, 6, 7, 8, 9, 10 } };
    s32 coinKinds[3] = { 5, 1, 1 };
    s32 i;
    s32 j;
    s32 k;
    f32 z;

    for (i = 0; i < 6; i++) {
        k = rand8() % 6;
        j = order.no[i];
        order.no[i] = order.no[k];
        order.no[k] = j;
    }
    for (i = 0; i < 3; i++) {
        k = rand8() % 3;
        j = coinKinds[i];
        coinKinds[i] = coinKinds[k];
        coinKinds[k] = j;
    }
    platformPeril_CoinNum = 0;
    for (i = 0, z = 0.0f; i < (((rand8() << 8) | rand8()) & 1) + 15; i++) {
        if (i >= 4) {
            k = ((rand8() << 8) | rand8()) % 10 + 3;
        } else {
            k = ((rand8() << 8) | rand8()) % 1 + 1;
        }
        course[i] = platformPeril_CourseParts[k];
        z -= course[i].z;
        course[i].z = z;
        if (k >= 3 && platformPeril_CourseParts[k].wallX != 0.0f) {
            for (j = 0; j < 3; j++) {
                if (platformPeril_CoinNum < 3 && order.no[j] == i) {
                    platformPeril_CoinPlaces[platformPeril_CoinNum].x = -platformPeril_CourseParts[k].wallX * (((rand8() << 8) | rand8()) % 4 + 5) * 0.1f;
                    platformPeril_CoinPlaces[platformPeril_CoinNum].y = 100.0f;
                    platformPeril_CoinPlaces[platformPeril_CoinNum].z = z + platformPeril_CourseParts[k].wallZ + (((rand8() << 8) | rand8()) % 101 - 50);
                    platformPeril_CoinPlaces[platformPeril_CoinNum].kind.signed32 = coinKinds[platformPeril_CoinNum];
                    ((CoinPlaceFunc *) platformPeril_CoinPlaces)[platformPeril_CoinNum].mainFunc = platformPeril_CoinShadowMain;
                    platformPeril_CoinNum++;
                    break;
                }
            }
        }
        for (j = 0; j < platformPeril_PartMaps[k].num; j++) {
            map[mapPos] = platformPeril_PartMaps[k].tiles[j];
            mapPos++;
        }
    }
    k = 0;
    platformPeril_CoinPlaces[platformPeril_CoinNum].kind.signed32 = 0;
    course[i] = platformPeril_CourseParts[k];
    z -= course[i].z;
    course[i].z = z;
    platformPeril_GoalZ = z + 1500.0f;
    for (j = 0; j < platformPeril_PartMaps[k].num; j++) {
        map[mapPos] = platformPeril_PartMaps[k].tiles[j];
        mapPos++;
    }
    course[i + 1].kind.signed32 = 0;
}

// Shuffles the start places, makes the course and adds its objects.
void platformPeril_CourseCreate(void) {
    s32 i;
    s32 j;

    platformPeril_CourseObjNo = 0;
    platformPeril_CourseObjNum = 0;
    MgStageObjSet(MgFloorObjNum);
    for (i = 0; i < 4; i++) {
        platformPeril_StartOrder[i] = ((rand8() << 8) | rand8()) % 4;
        for (j = 0; j < i; j++) {
            if (platformPeril_StartOrder[j] == platformPeril_StartOrder[i]) {
                i--;
                break;
            }
        }
    }
    for (i = 0; platformPeril_Course[i].kind.signed32 != 0; i++) {
    }
    platformPeril_CourseMake(&platformPeril_Course[i]);
    for (i = 0; platformPeril_Course[i].kind.signed32 != 0; i++) {
        omAddObj(0xA, 5, 5, -1, platformPeril_CourseObjInit);
    }
}

// Loads a part of the course.
void platformPeril_CourseObjInit(omObjData *obj) {
    PartInitWork *work;
    s32 i;

    obj->trans.x = platformPeril_Course[platformPeril_CourseObjNo].x;
    obj->trans.y = platformPeril_Course[platformPeril_CourseObjNo].y;
    obj->trans.z = platformPeril_Course[platformPeril_CourseObjNo].z;
    obj->func_ptr = platformPeril_Course[platformPeril_CourseObjNo].mainFunc;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    obj->model[0] = -1;
    platformPeril_CourseObjs[platformPeril_CourseObjNum++] = obj;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = platformPeril_CourseObjNo;
    switch (*(s32 *) &platformPeril_Course[platformPeril_CourseObjNo].kind) {
    case 1:
        MgFloorObjs[MgFloorObjNum++] = obj;
        MgFloorSlowdownSet(obj, 0.8f);
        MgObjBoxWallSet(obj, obj->trans.y + 0.0f, obj->trans.y + 1.0f, obj->trans.x + -2000.0f, obj->trans.z + -15000.0f, obj->trans.x + 2000.0f, obj->trans.z + 200.0f);
        for (i = 0; i < 4; i++) {
            MgPlayerHitFlagSet(platformPeril_PlayerObjs[i], platformPeril_CourseObjNo, 2);
        }
        break;
    case 2:
        obj->model[0] = ModelRead(0x2A0000, 0x99);
        obj->model[1] = -1;
        break;
    case 4:
        obj->model[0] = ModelRead(0x2A0000, 0x99);
        obj->model[1] = ModelRead(0x2A0004, 0x99);
            Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z * 1.5f);
            Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
            Hu3DModelPosSet(obj->model[1], obj->trans.x + platformPeril_Course[platformPeril_CourseObjNo].wallX, obj->trans.y + platformPeril_Course[platformPeril_CourseObjNo].wallY, obj->trans.z + platformPeril_Course[platformPeril_CourseObjNo].wallZ);
        break;
    case 3:
        obj->model[0] = ModelRead(0x2A0001, 0x99);
        obj->model[1] = -1;
        break;
    case 10:
        obj->model[0] = ModelRead(0x2A0001, 0x99);
        obj->model[1] = ModelRead(0x2A0004, 0x99);
            Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z * 2.0f);
            Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
            Hu3DModelPosSet(obj->model[1], obj->trans.x + platformPeril_Course[platformPeril_CourseObjNo].wallX, obj->trans.y + platformPeril_Course[platformPeril_CourseObjNo].wallY, obj->trans.z + platformPeril_Course[platformPeril_CourseObjNo].wallZ);
        break;
    case 17:
        obj->model[0] = ModelRead(0x2A0002, 0x99);
        break;
    case 18:
        obj->model[0] = ModelRead(0x2A0003, 0x99);
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        break;
    case 16:
        switch (((rand8() << 8) | rand8()) % 4) {
        case 0:
            obj->model[0] = ModelRead(0x2A0005, 0x99);
            obj->trans.x = (((rand8() << 8) | rand8()) % 401) - 0x1F4;
            obj->trans.y = (((rand8() << 8) | rand8()) % 401) - 0x3E8;
            break;
        case 1:
            obj->model[0] = ModelRead(0x2A0006, 0x99);
            obj->trans.x = (((rand8() << 8) | rand8()) % 901) - 0x3E8;
            obj->trans.y = (((rand8() << 8) | rand8()) % 501) - 0x5DC;
            break;
        case 2:
            obj->model[0] = ModelRead(0x2A0007, 0x99);
            obj->trans.x = (((rand8() << 8) | rand8()) % 1901) - 0x7D0;
            obj->trans.y = (((rand8() << 8) | rand8()) % 501) - 0x7D0;
            break;
        default:
            obj->model[0] = ModelRead(0x2A0008, 0x99);
            obj->trans.x = (((rand8() << 8) | rand8()) % 2901) - 0xBB8;
            obj->trans.y = (((rand8() << 8) | rand8()) % 1001) - 0xBB8;
            break;
        }
        obj->work[0] = ((rand8() << 8) | rand8()) % 6;
        obj->work[1] = ((rand8() << 8) | rand8()) % 11;
        obj->work[2] = ((rand8() << 8) | rand8()) % 256;
        obj->work[3] = ((rand8() << 8) | rand8()) % 256;
        break;
    }
    platformPeril_CourseObjNo++;
}

// Moves a thing in the background, which comes back from the front.
void platformPeril_CloudMain(omObjData *obj) {
    obj->scale.x = 2.0f;
    obj->scale.y = 2.0f;
    obj->scale.z = 2.0f;
    obj->trans.z += 12.0f;
    if ((Center.z - 800.0f) < (obj->trans.z - 3250.0f)) {
        obj->trans.z -= 9750.0f;
    }
    if (platformPeril_State == 5) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    }
}

// Has no code in it.
void platformPeril_PartMain(void) {
}

// A platform shakes and falls after somebody has stood on it.
void platformPeril_PlatformMain(omObjData *obj) {
    PlatformWork *work;

    work = obj->data;
    switch (platformPeril_Course[work->no].state) {
    case 1:
        if ((obj->work[1] == 0) && (obj->work[2] == 0)) {
            obj->work[1] = 0;
            obj->work[2] = 0;
            obj->work[3] = 0;
        }
        obj->rot.x = ((((rand8() << 8) | rand8()) % 31 - 0xF) * obj->work[0]) / 1200.0f;
        obj->rot.y = ((((rand8() << 8) | rand8()) % 31 - 0xF) * obj->work[0]) / 1200.0f;
        obj->rot.z = ((((rand8() << 8) | rand8()) % 31 - 0xF) * obj->work[0]) / 1200.0f;
        if (obj->model[1] != -1) {
            Hu3DModelPosSet(obj->model[1], obj->trans.x + platformPeril_Course[work->no].wallX + obj->rot.x * 5.0f, obj->trans.y + platformPeril_Course[work->no].wallY + obj->rot.y * 10.0f, obj->trans.z + platformPeril_Course[work->no].wallZ + obj->rot.z * 5.0f);
        }
        if (obj->work[0]++ < 0x33) {
            break;
        }
        platformPeril_Course[work->no].state = 2;
    case 0:
        obj->work[0] = 0;
        obj->work[1] = 0;
        obj->work[2] = 0;
        obj->work[3] = 0;
        break;
    case 2:
        obj->work[0]++;
        obj->work[1] += 5;
        obj->trans.y -= obj->work[1];
        if (obj->model[1] != -1) {
            Hu3DModelPosSet(obj->model[1], obj->trans.x + platformPeril_Course[work->no].wallX, obj->trans.y + platformPeril_Course[work->no].wallY, obj->trans.z + platformPeril_Course[work->no].wallZ);
        }
        if (obj->trans.y < -300.0f) {
            platformPeril_Course[work->no].state = 3;
            PlaySound(0x28B);
        }
        break;
    case 3:
        obj->work[0]++;
        obj->work[1] += 5;
        obj->trans.y -= obj->work[1];
        if (obj->model[1] != -1) {
            Hu3DModelPosSet(obj->model[1], obj->trans.x + platformPeril_Course[work->no].wallX, obj->trans.y + platformPeril_Course[work->no].wallY, obj->trans.z + platformPeril_Course[work->no].wallZ);
        }
        if (obj->trans.y < -5000.0f) {
            platformPeril_Course[work->no].state = 4;
        }
        break;
    case 4:
        obj->trans.x = obj->trans.y = obj->trans.z = -5000.0f;
        if (obj->model[1] != -1) {
            Hu3DModelPosSet(obj->model[1], obj->trans.x + platformPeril_Course[work->no].wallX + obj->rot.x * 5.0f, obj->trans.y + platformPeril_Course[work->no].wallY + obj->rot.y * 10.0f, obj->trans.z + platformPeril_Course[work->no].wallZ + obj->rot.z * 5.0f);
        }
        break;
    }
}

// The start does the same, but only during the race.
void platformPeril_StartMain(omObjData *obj) {
    StartWork *work;

    work = obj->data;
    if (platformPeril_State != 4) {
        return;
    }
    switch (platformPeril_Course[work->no].state) {
    case 1:
        if ((obj->work[1] == 0) && (obj->work[2] == 0)) {
            obj->work[1] = 0;
            obj->work[2] = 0;
            obj->work[3] = 0;
        }
        obj->rot.x = ((((rand8() << 8) | rand8()) % 31 - 0xF) * obj->work[0]) / 1200.0f;
        obj->rot.y = ((((rand8() << 8) | rand8()) % 31 - 0xF) * obj->work[0]) / 1200.0f;
        obj->rot.z = ((((rand8() << 8) | rand8()) % 31 - 0xF) * obj->work[0]) / 1200.0f;
        if (obj->work[0]++ < 0x47) {
            break;
        }
        platformPeril_Course[work->no].state = 2;
    case 0:
        obj->work[0] = 0;
        obj->work[1] = 0;
        obj->work[2] = 0;
        obj->work[3] = 0;
        break;
    case 2:
        obj->work[0]++;
        obj->work[1] += 5;
        obj->trans.y -= obj->work[1];
        if (obj->trans.y < -300.0f) {
            platformPeril_Course[work->no].state = 3;
        }
        break;
    case 3:
        obj->work[0]++;
        obj->work[1] += 5;
        obj->trans.y -= obj->work[1];
        if (obj->trans.y < -5000.0f) {
            platformPeril_Course[work->no].state = 4;
        }
        break;
    case 4:
        obj->trans.x = obj->trans.y = obj->trans.z = -5000.0f;
        break;
    }
}

// Unused in the game: a coin falls with its platform. The address is stored, but CoinInit does not use it.
void platformPeril_CoinShadowMain(omObjData* obj) {
    obj->trans.y = platformPeril_CourseObjs[obj->work[0]]->trans.y + 50.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, platformPeril_CourseObjs[obj->work[0]]->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.7f, 0.7f, 0.7f);
}

// Adds the objects of the coins.
void platformPeril_CoinCreate(void) {
    s32 i;
    platformPeril_CoinNum = 0;

    for (i = 0; platformPeril_CoinPlaces[i].kind.signed32 != 0; i++) {
        MgObjs[MgObjNum++] = omAddObj(0xA, 5, 5, -1, &platformPeril_CoinInit);
    }
}

// Loads a coin or a coin bag.
void platformPeril_CoinInit(omObjData *obj) {
    CoinWork *work;
    f32 partZ;
    s32 i;

    obj->trans.x = platformPeril_CoinPlaces[platformPeril_CoinNum].x;
    obj->trans.y = platformPeril_CoinPlaces[platformPeril_CoinNum].y;
    obj->trans.z = platformPeril_CoinPlaces[platformPeril_CoinNum].z;
    obj->func_ptr = platformPeril_CoinMain;
    obj->work[3] = 0;
    obj->work[2] = 0;
    obj->work[1] = 0;
    obj->work[0] = 0;
    for (i = platformPeril_CourseObjNum - 1; i > 0; i--) {
        partZ = ((f32 *) platformPeril_CourseObjs[i])[8];
        if (((partZ - 200.0f) < obj->trans.z) && (obj->trans.z < (partZ + 550.0f)) && (obj->trans.y > 50.0f)) {
            obj->work[0] = i;
            break;
        }
    }
    work = obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(work, 0, 0x6C);
    switch (*(s32 *) &platformPeril_CoinPlaces[platformPeril_CoinNum]) {
    case 1:
        MgObjSpriteModelSet((s32) obj, 0x21, 0x289, 8);
        MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
        MgObjSpriteModelAdd(obj, 3, 0x2A, 0x689, 8);
        HmfSprColorSet(work->star, 0xFF, 0xFF, 0xBE);
        MgObjScaleSet(obj, 3.0f, 3.0f, 3.0f);
        Hu3DModelScaleSet(obj->model[3], 2.0f, 2.0f, 2.0f);
        work->type = 3;
        obj->work[0] = 1;
        break;
    case 2:
        MgObjSpriteModelSet((s32) obj, 0x22, 0x289, 8);
        MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
        MgObjSpriteModelAdd(obj, 3, 0x34, 0x689, 8);
        MgObjScaleSet(obj, 3.0f, 3.0f, 3.0f);
        work->type = 4;
        break;
    case 3:
        MgObjSpriteModelSet((s32) obj, 0x23, 0x289, 8);
        MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
        MgObjSpriteModelAdd(obj, 3, 0x34, 0x689, 8);
        MgObjScaleSet(obj, 3.0f, 3.0f, 3.0f);
        work->type = 5;
        break;
    case 4:
        obj->model[0] = ModelRead(0xA, 0x99);
        MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
        MgObjScaleSet(obj, 1.4f, 1.4f, 1.4f);
        work->type = 7;
        break;
    case 5:
        MgObjSpriteModelSet((s32) obj, 0x37, 0xA89, 8);
        MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
        MgObjSpriteModelAdd(obj, 3, 0x2A, 0x689, 8);
        MgObjScaleSet(obj, 4.0f, 4.0f, 4.0f);
        Hu3DModelScaleSet(obj->model[3], 2.0f, 2.0f, 2.0f);
        work->type = 6;
        obj->work[0] = 5;
        HmfSprColorSet(work->star, 0xFF, 0xFF, 0xBE);
        break;
    }
    obj->model[1] = LoadFormFile(6, 0x699);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 50.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    work->unk_5C = 0;
    work->unk_60 = 0x3C;
    work->unk_44 = 0.1f;
    work->radius = 80.0f;
    work->height = 50.0f;
    work->angle = 0;
    work->isActive = 1;
    platformPeril_CoinNum++;
}

// Adds the objects of the players.
void platformPeril_PlayerCreate(void) {
    platformPeril_FrontZ = 300.0f;
    platformPeril_IsGoalReached[0] = 0;
    platformPeril_IsGoalReached[1] = 0;
    platformPeril_IsGoalReached[2] = 0;
    platformPeril_IsGoalReached[3] = 0;
    MgPhysicsInit();
    MgShadowTypeSet(0);
    MgKnockbackF = 0;
    omMakeGroup(2, 4);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 0x3C, 2, &platformPeril_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 0x3C, 2, &platformPeril_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 0x3C, 2, &platformPeril_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 0x3C, 2, &platformPeril_Player4Init);
}

// Loads a player and the motions.
void platformPeril_PlayerInit(omObjData* obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    unkGlobalStruct_00* work;
    s32 i;
    s32 temp = 0x699;

    MgPlayerCreate(obj, dir, file, playerNo, temp, temp);
    platformPeril_ComLevels[playerNo] = GwPlayer[playerNo].cpu_difficulty;
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);

    if (!(rand8() & 1)) {
        MotionRead(obj, 0xD, dir | 0xF);
        MotionRead(obj, 0xE, dir | 0x10);
    } else {
        MotionRead(obj, 0xD, dir | 0x38);
        MotionRead(obj, 0xE, dir | 0x3C);
    }

    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    MtxRotate(HmfModelData[obj->model[0]].mtx, 0, 180.0f, 0);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = obj->data;
    MgPlayerRadiusSet(obj, 30.0f);
    obj->func_ptr = &platformPeril_PlayerMain;
    obj->work[0] = playerNo;

    if (GwPlayer[playerNo].flags & 1) { //checking if CPU?
        obj->work[1] = 1;
    } else {
        obj->work[1] = 0;
    }

    obj->work[2] = 0;

    for (i = 0; i < 4; i++) {
        platformPeril_PlayerStates[i].fall = 0;
        platformPeril_PlayerStates[i].state = 0;
    }
    work->unk_3C = 180.0f;
}

// Makes the first player.
void platformPeril_Player1Init(omObjData *obj) {
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[0].character].model[0];
    dir = CharFileNoTbl[GwPlayer[0].character].motionDir;
    *platformPeril_PlayerObjs = obj;
    platformPeril_PlayerInit(obj, dir, file, 0, platformPeril_StartX[*platformPeril_StartOrder], 51.0f, 295.0f);
    ((PlayerWork *) obj->data)->stateFlags = 0x200;
}

// Makes the second player.
void platformPeril_Player2Init(omObjData *obj) {
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[1].character].model[0];
    dir = CharFileNoTbl[GwPlayer[1].character].motionDir;
    *platformPeril_PlayerObj2 = obj;
    platformPeril_PlayerInit(obj, dir, file, 1, platformPeril_StartX[platformPeril_StartOrder2], 51.0f, 295.0f);
    ((PlayerWork *) obj->data)->stateFlags = 0x200;
}

// Makes the third player.
void platformPeril_Player3Init(omObjData *obj) {
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[2].character].model[0];
    dir = CharFileNoTbl[GwPlayer[2].character].motionDir;
    platformPeril_PlayerObj3 = obj;
    platformPeril_PlayerInit(obj, dir, file, 2, platformPeril_StartX[platformPeril_StartOrder3], 51.0f, 295.0f);
    ((PlayerWork *) obj->data)->stateFlags = 0x200;
}

// Makes the fourth player.
void platformPeril_Player4Init(omObjData *obj) {
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[3].character].model[0];
    dir = CharFileNoTbl[GwPlayer[3].character].motionDir;
    platformPeril_PlayerObj4 = obj;
    platformPeril_PlayerInit(obj, dir, file, 3, platformPeril_StartX[platformPeril_StartOrder4], 51.0f, 295.0f);
    ((PlayerWork *) obj->data)->stateFlags = 0x200;
}

// Runs a player: finds the part below, keeps the player out of the walls, and lets the player fall.
void platformPeril_PlayerMain(omObjData *obj) {
    PlayerWork *work;
    s32 i;
    s32 j;
    s32 partNo;
    s32 index;
    s32 player;
    s32 pad;
    f32 wallX;
    f32 wallY;
    f32 wallZ;
    f32 size;
    f32 x1;
    f32 x2;
    f32 z1;
    f32 z2;
    f32 stickX;
    f32 stickY;

    index = obj->work[0];
    work = obj->data;
    partNo = -1;
    player = work->playerNo;
    pad = work->padNo;
    if (platformPeril_PlayerStates[player].state == -1) {
        return;
    }
    platformPeril_Coins[index] = GwPlayer[index].coins_mg;
    if (platformPeril_FrontZ > obj->trans.z) {
        platformPeril_FrontZ = obj->trans.z;
        Center.z = obj->trans.z + 100.0f;
    }
    for (i = 0, partNo = -1; platformPeril_Course[i].kind.signed32 != 0; i++) {
        if (platformPeril_Course[i].kind.signed32 == 18 || platformPeril_Course[i].state < 3) {
            switch (platformPeril_Course[i].kind.signed32) {
                case 2:
                    if (platformPeril_Course[i].x - 600.0f - 0.0f < obj->trans.x
                        && obj->trans.x < platformPeril_Course[i].x + 600.0f + 0.0f
                        && platformPeril_Course[i].z - 0.0f - 20.0f < obj->trans.z
                        && obj->trans.z < platformPeril_Course[i].z + 300.0f + 20.0f) {
                        partNo = i;
                    }
                    break;
                case 4:
                    if (platformPeril_Course[i].x - 600.0f - 0.0f < obj->trans.x
                        && obj->trans.x < platformPeril_Course[i].x + 600.0f + 0.0f
                        && platformPeril_Course[i].z - 0.0f - 20.0f < obj->trans.z
                        && obj->trans.z < platformPeril_Course[i].z + 300.0f + 20.0f) {
                        partNo = i;
                        wallX = platformPeril_Course[i].x + platformPeril_Course[i].wallX;
                        wallY = platformPeril_Course[i].y + platformPeril_Course[i].wallY;
                        wallZ = platformPeril_Course[i].z + platformPeril_Course[i].wallZ;
                        size = 1.0f - (obj->trans.y - wallY) / 150.0f;
                        x1 = wallX - size * 100.0f;
                        x2 = wallX + size * 100.0f;
                        z1 = wallZ - size * 130.0f;
                        z2 = wallZ + size * 170.0f;
                        if (x1 < obj->trans.x && obj->trans.x < x2 && z1 < obj->trans.z && obj->trans.z < z2 && obj->trans.y >= 0.0f && obj->trans.y < 150.0f) {
                            wallX = (z1 - z2) / (x2 - x1) * (obj->trans.x - x1) + z2 - obj->trans.z;
                            wallZ = (z2 - z1) / (x2 - x1) * (obj->trans.x - x1) + z1 - obj->trans.z;
                            if (wallX > 0.0f) {
                                if (wallZ > 0.0f) {
                                    obj->trans.z = z1;
                                } else {
                                    obj->trans.x = x1;
                                }
                            } else {
                                if (wallZ > 0.0f) {
                                    obj->trans.x = x2;
                                } else {
                                    obj->trans.z = z2;
                                }
                            }
                        }
                    }
                    break;
                case 3:
                    if (platformPeril_Course[i].x - 600.0f - 0.0f < obj->trans.x
                        && obj->trans.x < platformPeril_Course[i].x + 600.0f + 0.0f
                        && platformPeril_Course[i].z - 0.0f - 20.0f < obj->trans.z
                        && obj->trans.z < platformPeril_Course[i].z + 400.0f + 20.0f) {
                        partNo = i;
                    }
                    break;
                case 10:
                    if (platformPeril_Course[i].x - 600.0f - 0.0f < obj->trans.x
                        && obj->trans.x < platformPeril_Course[i].x + 600.0f + 0.0f
                        && platformPeril_Course[i].z - 0.0f - 20.0f < obj->trans.z
                        && obj->trans.z < platformPeril_Course[i].z + 400.0f + 20.0f) {
                        partNo = i;
                        wallX = platformPeril_Course[i].x + platformPeril_Course[i].wallX;
                        wallY = platformPeril_Course[i].y + platformPeril_Course[i].wallY;
                        wallZ = platformPeril_Course[i].z + platformPeril_Course[i].wallZ;
                        size = 1.0f - (obj->trans.y - wallY) / 150.0f;
                        x1 = wallX - size * 100.0f;
                        x2 = wallX + size * 100.0f;
                        z1 = wallZ - size * 180.0f;
                        z2 = wallZ + size * 220.0f;
                        if (x1 < obj->trans.x && obj->trans.x < x2 && z1 < obj->trans.z && obj->trans.z < z2 && obj->trans.y >= 0.0f && obj->trans.y < 150.0f) {
                            wallX = (z1 - z2) / (x2 - x1) * (obj->trans.x - x1) + z2 - obj->trans.z;
                            wallZ = (z2 - z1) / (x2 - x1) * (obj->trans.x - x1) + z1 - obj->trans.z;
                            if (wallX > 0.0f) {
                                if (wallZ > 0.0f) {
                                    obj->trans.z = z1;
                                } else {
                                    obj->trans.x = x1;
                                }
                            } else {
                                if (wallZ > 0.0f) {
                                    obj->trans.x = x2;
                                } else {
                                    obj->trans.z = z2;
                                }
                            }
                        }
                    }
                    break;
                case 17:
                    if (platformPeril_Course[i].x - 600.0f - 0.0f < obj->trans.x
                        && obj->trans.x < platformPeril_Course[i].x + 600.0f + 0.0f
                        && platformPeril_Course[i].z - 0.0f - 20.0f < obj->trans.z
                        && obj->trans.z < platformPeril_Course[i].z + 600.0f + 20.0f) {
                        partNo = i;
                    }
                    break;
                case 18:
                    if ((platformPeril_Course[i].x - 600.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x + 600.0f + 0.0f && platformPeril_Course[i].z - 0.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1800.0f + 20.0f)
                        || (platformPeril_Course[i].x - 650.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x - 600.0f + 0.0f && platformPeril_Course[i].z + 1550.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1750.0f + 20.0f)
                        || (platformPeril_Course[i].x + 600.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x + 650.0f + 0.0f && platformPeril_Course[i].z + 1550.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1750.0f + 20.0f)
                        || (platformPeril_Course[i].x - 700.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x - 650.0f + 0.0f && platformPeril_Course[i].z + 1400.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1600.0f + 20.0f)
                        || (platformPeril_Course[i].x + 650.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x + 700.0f + 0.0f && platformPeril_Course[i].z + 1400.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1600.0f + 20.0f)
                        || (platformPeril_Course[i].x - 750.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x - 700.0f + 0.0f && platformPeril_Course[i].z + 1250.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1450.0f + 20.0f)
                        || (platformPeril_Course[i].x + 700.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x + 750.0f + 0.0f && platformPeril_Course[i].z + 1250.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1450.0f + 20.0f)
                        || (platformPeril_Course[i].x - 800.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x - 750.0f + 0.0f && platformPeril_Course[i].z + 1150.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1350.0f + 20.0f)
                        || (platformPeril_Course[i].x + 750.0f - 0.0f < obj->trans.x && obj->trans.x < platformPeril_Course[i].x + 800.0f + 0.0f && platformPeril_Course[i].z + 1150.0f - 20.0f < obj->trans.z && obj->trans.z < platformPeril_Course[i].z + 1350.0f + 20.0f)) {
                        if (!(((PlayerWork *) obj->data)->actionFlags & 0x20)) {
                            for (j = 0; j < 4; j++) {
                                if (player == j) {
                                    platformPeril_PlayerStates[player].state = 2;
                                }
                            }
                            platformPeril_IsGoalReached[player] = 1;
                        }
                        partNo = i;
                    }
                    break;
            }
        }
    }
    switch (platformPeril_PlayerStates[player].state) {
    case 0:
        stickX = ContStkX[pad];
        stickY = ContStkY[pad];
        ContStkX[pad] = sinf(0.785375f) * stickX - cosf(0.785375f) * stickY;
        ContStkY[pad] = cosf(0.785375f) * stickX + sinf(0.785375f) * stickY;
        platformPeril_PlayerControl(obj);
        Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 50.0f, obj->trans.z);
        if (partNo == -1) {
            if (!(((PlayerWork *) obj->data)->actionFlags & 0x20)) {
                platformPeril_PlayerStates[player].state = 1;
            }
        } else if (!(((PlayerWork *) obj->data)->actionFlags & 0x20)) {
            if (platformPeril_Course[partNo].state == 0) {
                platformPeril_Course[partNo].state = 1;
            }
        }
        break;
    case 1:
        if (platformPeril_PlayerStates[player].fall == 0.0) {
            CharFXPlayPlayer(0x45F, index);
        }
        platformPeril_PlayerStates[player].fall += 5.0f;
        obj->trans.y -= platformPeril_PlayerStates[player].fall;
        if (obj->trans.y <= -5000.0f) {
            platformPeril_PlayerStates[player].state = 3;
        }
        Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 10000.0f, obj->trans.z);
        break;
    case 3:
        platformPeril_PlayersLeft &= ~platformPeril_PlayerBits[index];
        obj->work[2] = 0xFF;
        obj->trans.x = 5000.0f;
        obj->trans.y = -5000.0f;
        obj->trans.z = 5000.0f;
        Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 10000.0f, obj->trans.z);
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        break;
    case 2:
        platformPeril_StartObj[0].y = -5000.0f;
        ContStkX[pad] = 0;
        ContStkY[pad] = 0;
        platformPeril_PlayerControl(obj);
        Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 50.0f, obj->trans.z);
        break;
    }
    if (obj->trans.z > 300.0f) {
        platformPeril_PlayerStates[player].state = 3;
    }
}

// Sets a camera on a smooth curve through three keys.
void platformPeril_CameraKeyBlend(f32 rate, CameraKey *key, CameraPlace *out) {
    f32 weight2;
    f32 weight0;
    f32 weight1;

    weight0 = ((1.0f - rate) * (1.0f - rate)) / 2.0f;
    weight1 = ((1.0f - rate) * rate) + 0.5f;
    weight2 = (rate * rate) / 2.0f;
    if (key[2].zoom < 0.0f) {
        out->zoom = (weight0 * key->zoom) + (weight1 * key[1].zoom) + (weight2 * key[1].zoom);
        out->rotX = (weight0 * key->rotX) + (weight1 * key[1].rotX) + (weight2 * key[1].rotX);
        out->rotY = (weight0 * key->rotY) + (weight1 * key[1].rotY) + (weight2 * key[1].rotY);
        out->rotZ = (weight0 * key->rotZ) + (weight1 * key[1].rotZ) + (weight2 * key[1].rotZ);
        out->x = (weight0 * key->x) + (weight1 * key[1].x) + (weight2 * key[1].x);
        out->y = (weight0 * key->y) + (weight1 * key[1].y) + (weight2 * key[1].y);
        out->z = (weight0 * key->z) + (weight1 * key[1].z) + (weight2 * key[1].z);
        return;
    }
    out->zoom = (weight0 * key->zoom) + (weight1 * key[1].zoom) + (weight2 * key[2].zoom);
    out->rotX = (weight0 * key->rotX) + (weight1 * key[1].rotX) + (weight2 * key[2].rotX);
    out->rotY = (weight0 * key->rotY) + (weight1 * key[1].rotY) + (weight2 * key[2].rotY);
    out->rotZ = (weight0 * key->rotZ) + (weight1 * key[1].rotZ) + (weight2 * key[2].rotZ);
    out->x = (weight0 * key->x) + (weight1 * key[1].x) + (weight2 * key[2].x);
    out->y = (weight0 * key->y) + (weight1 * key[1].y) + (weight2 * key[2].y);
    out->z = (weight0 * key->z) + (weight1 * key[1].z) + (weight2 * key[2].z);
}
