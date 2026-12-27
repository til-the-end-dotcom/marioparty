// The black frame that closes and opens around the picture between turns.
// Mario Party 2: the MBScissor functions.

#include "common.h"

void sMBScissorWipeOutProc(void);

extern MBSprSet *mbSprSetHead;

MBSprSet *sMBSprSetAlloc(s16 amount);
extern u16 mbSprSetNum;

typedef struct MBScissorRect {
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
} MBScissorRect;

void MBScissorFullSet(void);

void MBScissorClosedSet(void);

void sMBScissorWipeInProc(void);

MBSprSet *MBSprSetCreate(s16 memberNum, s16 type);

MBScissorRect mbScissorRect = { 16.0f, 12.0f, 304.0f, 228.0f };

// Show the whole board view.
void MBScissorFullSet(void) {
    mbScissorRect.x1 = 16.0f;
    mbScissorRect.y1 = 12.0f;
    mbScissorRect.x2 = 304.0f;
    mbScissorRect.y2 = 228.0f;
    CameraScissorSet(0, &mbScissorRect);
}

// Shrinks the view to nothing, hiding the board.
void MBScissorClosedSet(void) {
    mbScissorRect.x1 = 16.0f;
    mbScissorRect.y1 = 120.0f;
    mbScissorRect.x2 = 304.0f;
    mbScissorRect.y2 = 120.0f;
    CameraScissorSet(0, &mbScissorRect);
}

// Move the top and bottom edges together over 9 frames until nothing is visible.
void sMBScissorWipeOutProc(void) {
    s32 i;

    mbScissorRect.y1 = 12.0f;
    mbScissorRect.y2 = 228.0f;
    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        mbScissorRect.y1 += 12.0f;
        mbScissorRect.y2 -= 12.0f;
        CameraScissorSet(0, &mbScissorRect);
    }
    EndProcess(NULL);
}

// Starts to close the frame.
Process *MBScissorWipeOutCreate(void) {
    return omAddPrcObj(sMBScissorWipeOutProc, 0x1002, 0, 0);
}

// Move the top and bottom edges apart over 9 frames until the whole view is visible.
void sMBScissorWipeInProc(void) {
    s32 i;

    mbScissorRect.y1 = 120.0f;
    mbScissorRect.y2 = 120.0f;

    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        mbScissorRect.y1 -= 12.0f;
        mbScissorRect.y2 += 12.0f;
        CameraScissorSet(0, &mbScissorRect);
    }
    EndProcess(NULL);
}

// Starts to open the frame.
Process *MBScissorWipeInCreate(void) {
    return omAddPrcObj(sMBScissorWipeInProc, 0x1002, 0, 0);
}

// Forget all sets.
void MBSprSetInit(void) {
    mbSprSetHead = NULL;
    mbSprSetNum = 0;
}

// Remove every set.
void MBSprSetCloseAll(void) {
    while (mbSprSetHead != NULL) {
        MBSprSetKill(mbSprSetHead);
    }
}

// Allocate a set for this many members and link it into the list.
MBSprSet *sMBSprSetAlloc(s16 amount) {
    MBSprSet *sprites = MallocTemp(sizeof(MBSprSet));
    s32 i;

    if (sprites != NULL) {
        mbSprSetNum++;
        sprites->prev = mbSprSetHead;
        sprites->next = NULL;
        if (mbSprSetHead != NULL) {
            mbSprSetHead->next = sprites;
        }
        mbSprSetHead = sprites;
        sprites->amount = amount;
        sprites->model = MallocTemp(amount * sizeof(s16));
        for (i = 0; i < amount; i++) {
            sprites->model[i] = -1;
        }
    }
    return sprites;
}

// Make a set with a new sprite group of memberNum members.
MBSprSet *MBSprSetCreate(s16 memberNum, s16 type) {
    MBSprSet *set;

    set = sMBSprSetAlloc(memberNum);
    if (set != NULL) {
        set->spriteGroup = SprCreate((u16)memberNum, (u16)type);
    }
    return set;
}

// Unlink a set and free its sprites, group and memory.
void MBSprSetKill(MBSprSet *set) {
    s32 i;

    if (set->prev != NULL) {
        set->prev->next = set->next;
    }
    if (set->next != NULL) {
        set->next->prev = set->prev;
    } else {
        mbSprSetHead = set->prev;
    }
    for (i = 0; i < set->amount; i++) {
        if (set->model[i] >= 0) {
            SprAnimKill(set->model[i]);
        }
    }
    SprKill(set->spriteGroup);
    FreeTemp(set->model);
    FreeTemp(set);
    mbSprSetNum -= 1;
}
