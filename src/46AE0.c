// The warp block: two players change places.
// Mario Party 2: the MBItemWarpBlock functions.

#include "common.h"
#include "spaces.h"
#include "game/wipe_defs.h"
#include "game/board.h"

extern s16 mbWarpSwapPlayer1;
extern s16 mbWarpSwapPlayer2;

void sMBItemWarpBlockSwapSet(s16 playerNo1, s16 playerNo2);

void MBItemWarpBlockSwapCreate(void);
void MBItemWarpBlockSwap(void);

s32 sMBItemWarpBlockRivalGet(void);
s32 MBItemWarpBlockSwapCheck(s16 player1, s16 player2);

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

void MBCameraFocusModeSet(s16 arg0);
void SwapPlayerLocationData(s16 playerNo1, s16 playerNo2);
void MBBackDecodeStop(void);
void MBBackDecodeStart(void);
f32 MBCameraSpeedGet(void);
f32 MBCameraScrollDivGet(void);

// Forget the two players who change places.
void MBItemWarpBlockSwapInit(void) {
    mbWarpSwapPlayer1 = -1;
    mbWarpSwapPlayer2 = -1;
}

// Returns 0 if both players stand on the same space, or if anyone stands on a space of type 0, 5 or 7, so nobody can change places.
s32 MBItemWarpBlockSwapCheck(s16 player1, s16 player2) {
    s32 i;
    GW_PLAYER *a;
    GW_PLAYER *b;

    for (i = 0; i < 4; i++) {
        a = GetPlayerStruct(i);
        switch (BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(a->cur_chain, a->cur_space))->spaceType) {
            case 0:
            case 5:
            case 7:
                return 0;
        }
    }
    a = GetPlayerStruct(player1);
    b = GetPlayerStruct(player2);
    if (a->cur_chain != b->cur_chain) {
        return 1;
    }
    if ((s16) a->cur_space != (s16) b->cur_space) {
        return 1;
    }
    return 0;
}

// Remember the two players to swap, putting the current player first.
void sMBItemWarpBlockSwapSet(s16 playerNo1, s16 playerNo2) {
    if (playerNo2 == GetCurrentPlayerIndex()) {
        mbWarpSwapPlayer1 = playerNo2;
        mbWarpSwapPlayer2 = playerNo1;
        return;
    }
    mbWarpSwapPlayer1 = playerNo1;
    mbWarpSwapPlayer2 = playerNo2;
}

// Picks another player at random for the Warp Block and remembers the pair.
s32 sMBItemWarpBlockRivalGet(void) {
    s16 order[4];
    GW_PLAYER *player = GetPlayerStruct(-1);
    s32 i;
    s32 a;
    s32 b;
    s16 temp;

    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 30; i++) {
        a = rand8() & 3;
        b = rand8() & 3;
        temp = order[a];
        order[a] = order[b];
        order[b] = temp;
    }
    for (i = 0; i < 4; i++) {
        a = order[i];
        if (player->player_index != a && MBItemWarpBlockSwapCheck(player->player_index, a) != 0) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    sMBItemWarpBlockSwapSet(player->player_index, a);
    return 1;
}

// The two players shrink into warp blocks and come out at each other's spaces.
void MBItemWarpBlockSwap(void) {
    GW_PLAYER *player1;
    GW_PLAYER *player2;
    GW_PLAYER *player;
    Object *obj1;
    Object *obj2;
    Object *warp;
    Vec *pos;
    f32 camSpeed;
    f32 zoom;
    f32 rise;
    f32 shrink;
    s32 i;

    MBCameraFocusModeSet(0);
    player1 = GetPlayerStruct(mbWarpSwapPlayer1);
    player2 = GetPlayerStruct(mbWarpSwapPlayer2);
    player1->flags |= PLAYER_UNK_04;
    player2->flags |= PLAYER_UNK_04;
    obj1 = player1->player_obj;
    obj2 = player2->player_obj;
    PlaySound(0x47);
    warp = MBModelCreate(0x64, NULL);
    MBMotionSet(warp, -1, 0);
    HuVecCopy3F(&warp->coords, &obj1->coords);

    for (i = 0; i < 15; i++) {
        rise = i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj1->xScale = shrink;
        obj1->yScale = rise;
        obj1->zScale = shrink;
        obj1->height += 6.0f;
        HuPrcVSleep();
    }

    obj1->xScale = 0.0f;
    obj1->yScale = 0.0f;
    obj1->zScale = 0.0f;
    HuPrcVSleep();
    obj1->flags &= ~2;
    MBModelDispOff(obj1);
    MBModelKill(warp);
    PlaySound(0x47);
    warp = MBModelCreate(0x64, NULL);
    MBMotionSet(warp, -1, 0);
    HuVecCopy3F(&warp->coords, &obj2->coords);

    for (i = 0; i < 15; i++) {
        rise = i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj2->xScale = shrink;
        obj2->yScale = rise;
        obj2->zScale = shrink;
        obj2->height += 6.0f;
        HuPrcVSleep();
    }

    player = player1;
    MBModelKill(warp);
    SwapPlayerLocationData(mbWarpSwapPlayer1, mbWarpSwapPlayer2);
    MBPlayerPosMasuSet(mbWarpSwapPlayer1, GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player1->cur_space));
    MBPlayerPosMasuSet(mbWarpSwapPlayer2, GetAbsSpaceIndexFromChainSpaceIndex(player2->cur_chain, player2->cur_space));
    PlaySound(0x47);
    warp = MBModelCreate(0x64, NULL);
    MBMotionSet(warp, -1, 0);
    HuVecCopy3F(&warp->coords, &obj2->coords);

    for (i = 14; i >= 0; i--) {
        rise = i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj2->xScale = shrink;
        obj2->yScale = rise;
        obj2->zScale = shrink;
        obj2->height -= 6.0f;
        HuPrcVSleep();
    }

    MBModelKill(warp);
    InitFadeOut(WIPE_MASK26, 16);
    HuPrcSleep(16);
    pos = &obj1->coords;
    MBBackDecodeStop();
    MBBackDecodeStart();
    camSpeed = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    zoom = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    MBCameraPos3DSet(pos);
    HuPrcVSleep();
    MBBackThreadPriSet();
    MBCameraScrollDivSet(zoom);
    MBCameraSpeedSet(camSpeed);
    SetFadeInTypeAndTime(WIPE_MASK26, 16);
    HuPrcSleep(16);
    PlaySound(0x47);
    obj1->flags |= 2;
    MBModelDispOn(obj1);
    warp = MBModelCreate(0x64, NULL);
    MBMotionSet(warp, -1, 0);
    HuVecCopy3F(&warp->coords, pos);

    for (i = 14; i >= 0; i--) {
        rise = i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj1->xScale = shrink;
        obj1->yScale = rise;
        obj1->zScale = shrink;
        obj1->height -= 6.0f;
        HuPrcVSleep();
    }

    MBModelKill(warp);
    player->flags &= ~PLAYER_UNK_04;
    player2->flags &= ~PLAYER_UNK_04;

    if (mbWarpSwapPlayer1 != GetCurrentPlayerIndex()) {
        HuPrcSleep(15);
        InitFadeOut(WIPE_MASK26, 16);
        HuPrcSleep(16);
        MBBackDecodeStop();
        MBBackDecodeStart();
        camSpeed = MBCameraSpeedGet();
        MBCameraSpeedSet(-1.0f);
        zoom = MBCameraScrollDivGet();
        MBCameraScrollDivSet(1.0f);
        MBBackDecodeFast();
        MBCameraPos3DSet(&GetPlayerStruct(CUR_PLAYER)->player_obj->coords);
        HuPrcVSleep();
        MBBackThreadPriSet();
        MBCameraScrollDivSet(zoom);
        MBCameraSpeedSet(camSpeed);
        SetFadeInTypeAndTime(WIPE_MASK26, 16);
        HuPrcSleep(16);
    }

    HuPrcSleep(15);
    MBCameraFocusModeSet(1);
    MBItemWarpBlockSwapInit();
    EndProcess(NULL);
}

// Run the Warp Block swap as a child process and wait for it to end.
void MBItemWarpBlockSwapCreate(void) {
    Process *proc;

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, omAddPrcObj(MBItemWarpBlockSwap, 0x1003, 0, 0));
    HuPrcChildWatch();
}

// The first of the two players who change places, -1 for none.
s16 MBItemWarpBlockSwapPlayerGet(void) {
    return mbWarpSwapPlayer1;
}
