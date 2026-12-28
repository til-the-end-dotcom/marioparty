#ifndef _GAME_MGNO_H_
#define _GAME_MGNO_H_

#include "common.h"

enum MINIGAME_TYPES {
    MG_TYPE_4P, // everyone for themselves
    MG_TYPE_1VS3, // one against three
    MG_TYPE_2VS2, // two against two
    MG_TYPE_BATTLE, // battle for the coins in the pot
    MG_TYPE_ITEM, // one player for an item
    MG_TYPE_DUEL, // two players
    MG_TYPE_CHANCE_TIME, // not a minigame: Chance Time
    MG_TYPE_BOARD_DUEL // the duel of one of the boards
};

#endif
