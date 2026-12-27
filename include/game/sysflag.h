#ifndef _GAME_SYSFLAG_H_
#define _GAME_SYSFLAG_H_

// Flags for _CheckFlag, SetBoardFeatureFlag and ClearBoardFeatureFlag. Those from 0x40 on belong to the board game and are cleared when it starts.
// The boards use 0x46 to 0x4C for the spaces of the star, and 0x4F to 0x51 for their own events.
enum SYSTEM_FLAGS {
    FLAG_BOARD_SAVED = 0, // the board game that is played has a save: it is loaded at the start
    FLAG_RULES_HEARD = 1, // the rules of the game have been explained
    FLAG_VILLAGE_GREETING = 2, // the greeting in the Mushroom Village was given
    FLAG_STARS_STOLEN = 3, // Bowser stole the stars from the bank
    FLAG_STARS_STOLEN_SCENE = 4, // the scene about the stolen stars in the bank is still to come
    FLAG_ITEM_USE_DICE = 7, // items from the shop that are switched on: 7 to 0xB are the five special dice blocks
    FLAG_ITEM_USE_KAKUSI = 0xC, // hidden blocks
    FLAG_ITEM_USE_BOWSER = 0xD, // Bowser's place on the boards
    FLAG_ITEM_USE_KOOPA = 0xE, // Koopa Troopa's place on the boards
    FLAG_ITEM_USE_BOO = 0xF, // Boo's place on the boards
    FLAG_STEREO = 0x10, // the sound is stereo, not mono
    FLAG_BOARD_CLEAR = 0x11, // 0x11 to 0x16: a game on this board was played to the end
    FLAG_MAGMA_CLEAR = 0x17, // the same for Bowser's Magma Mountain
    FLAG_ETERNAL_CLEAR = 0x18, // the same for Eternal Star
    FLAG_ITEM_HAVE = 0x19, // 0x19 to 0x28: items that were bought in the shop
    FLAG_HOUSE_RESULT = 0x29, // Mini-Game House: the results between the minigames of a set
    FLAG_ETERNAL_RESULT = 0x2A, // the results of Eternal Star were shown
    FLAG_ISLAND = 0x2B, // Minigame Island is being played
    FLAG_STADIUM = 0x2C, // Mini-Game Stadium is being played
    FLAG_ISLAND_GOAL = 0x2D, // Slot Car Derby at the goal of Minigame Island
    FLAG_ISLAND_CLEARED = 0x2E, // the goal of Minigame Island was won before
    FLAG_ISLAND_MG_WON = 0x2F, // the last minigame of Minigame Island was won
    FLAG_HOUSE = 0x30, // Mini-Game House is being played
    FLAG_SLOT_CAR_1 = 0x31, // course of Slot Car Derby
    FLAG_SLOT_CAR_2 = 0x32,
    FLAG_MAZE_1 = 0x33, // maze of Bumper Ball Maze
    FLAG_MAZE_2 = 0x34,
    FLAG_MAZE_3 = 0x35,
    FLAG_BOARD_EXIT = 0x36, // a board was left
    FLAG_MAZE_1_CLEAR = 0x38, // these two add a minigame to Mini-Game House
    FLAG_MAZE_2_CLEAR = 0x39,
    FLAG_BOARD_SAVE_EXISTS = 0x40, // there is a save of a board game to go on with
    FLAG_BOARD_LOADED = 0x41, // the board was just loaded from the save
    FLAG_LAST_TURNS = 0x42, // the last five turns
    FLAG_STAR_MOVES = 0x43, // the star of the board moves to another space after someone got it
    FLAG_STAR_ROUND_DONE = 0x44, // the star has been on all of its spaces once
    FLAG_BOWSER_GAME = 0x45, // the minigame or Chance Time was chosen by Bowser
    FLAG_KOOPA_BONUS_GIVEN = 0x4D, // Koopa Troopa gave the big bonus of this board once
    FLAG_STAR_BOUGHT = 0x4E // a star was just bought, so the board picks the next space
};

#endif
