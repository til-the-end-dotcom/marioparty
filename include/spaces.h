#ifndef _SPACES_H_
#define _SPACES_H_

#include "common.h"

#define EVENT_INDEX_PLAYERDICE   -5
#define EVENT_INDEX_PLAYERTURN   -4
#define EVENT_INDEX_UNUSED       -3
#define EVENT_INDEX_NEWTURN      -2
#define SPACE_INDEX_INVALID      -1

#define SPACE_TYPE_INVISIBLE   0
#define SPACE_TYPE_BLUE        1
#define SPACE_TYPE_RED         2
#define SPACE_TYPE_MINIGAME    3
#define SPACE_TYPE_HAPPENING   4
#define SPACE_TYPE_STAR        5
#define SPACE_TYPE_CHANCE      6
#define SPACE_TYPE_START       7
#define SPACE_TYPE_MUSHROOM    8
#define SPACE_TYPE_BOWSER      9
#define SPACE_TYPE_TOTAL      10

typedef struct {
    s16 activationType;
    s16 executionType;
    void (*eventFunc)();
} EventListEntry;

typedef struct EventTableEntry {
    s16 spaceIndex;
    EventListEntry* eventList;
} EventTableEntry;

typedef struct BoardSpace {
/* 0x00 */ s8 dispF; // bit 0 = draw it
/* 0x01 */ u8 spaceType;
/* 0x02 */ s16 flags; // 0x8000 = the player jumps to this space
/* 0x04 */ Vec3f coords;
/* 0x10 */ f32 sx, sy, sz;
/* 0x1C */ EventListEntry *eventList;
} BoardSpace;

typedef struct ChainData {
    u16 len;
    s16* spaceIndices;
} ChainData;

void LoadInitialSpaceTextures();
void ChangeSpaceTextures(s16 type);
s32 LoadBoardSpaces(s16 dir, s16 file);
void FreeBoardSpaces();
void BoardSpaceTypeSet(s16, u8);
void EventTableHydrate(EventTableEntry *table);
BoardSpace* BoardSpaceGet(s16 spaceID);
void SetCurrentSpaceIndex(s16 spaceIndex);
s16 GetCurrentSpaceIndex();
void SetEventReturnFlag(s32 flags);
void SetSpaceStepAnim(s16 spaceIndex);
void SetSpaceSpawnAnim(s16 spaceIndex);
void SetSpaceDisappearAnim(s16 spaceIndex);


extern u8 *mbMasuFileData; // Space data bytestream

extern u8 mbMasuTypeBitTbl[SPACE_TYPE_TOTAL]; // Space type mapping?

extern EventListEntry* mbMasuEventList2; // EVENT_INDEX_NEWTURN
extern EventListEntry* mbMasuEventList3; // EVENT_INDEX_UNUSED
extern EventListEntry* mbMasuEventList4; // EVENT_INDEX_PLAYERTURN
extern EventListEntry* mbMasuEventList5; // EVENT_INDEX_PLAYERDICE

extern u16 spaceCnt; // Size of mbMasuData (Total spaces in board)
extern u16 mbMasuLinkNum; // Size of mbMasuLinkData
extern u16 mbMasuRandomLinkNum; // Size of mbMasuRandomLinkData

extern BoardSpace* mbMasuData;
extern ChainData* mbMasuLinkData;
extern ChainData* mbMasuRandomLinkData;

extern u32 mbMasuEventResultCur; // Optional event completion flags

extern u16 mbMasuDispF; // mbMasuFileData is loaded (boolean)

extern s16 mbMasuBmpMode; // Space texture set type
extern u32 mbMasuBmpFileTbl[SPACE_TYPE_TOTAL]; // Space Texture Files Set 0
extern u32 mbMasuBmpMapFileTbl[SPACE_TYPE_TOTAL]; // Space Texture Files Set 1
extern u32 mbMasuBmpIslandFileTbl[SPACE_TYPE_TOTAL]; // Space Texture Files Set Default
extern void* mbMasuBmpTbl[SPACE_TYPE_TOTAL]; // Loaded Space Texture bytestreams

extern Gfx mbMasuInitDL[];
extern Vtx mbMasuVtx[];
extern Vtx mbMasuMapVtx[];
extern f32 mbMasuScaleTbl[];
extern f32 mbMasuIslandScaleTbl[];

#endif
