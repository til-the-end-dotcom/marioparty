#ifndef _GAME_GAMEMES_H_
#define _GAME_GAMEMES_H_

#include "common.h"

#define GMES_STAT_KILL (1 << 2)

#define GMES_STAT_DONE (1 << 1) // the game may go on, although the message can still be seen

// Messages for GMesCreate. 1 and 3 do nothing.
enum GMES_MES {
    GMES_MES_START_A, // "START": the letters turn while they grow
    GMES_MES_FINISH_A = 2, // "FINISH"
    GMES_MES_WINNER = 4, // name of the character and "WINS!"
    GMES_MES_LOSER, // name of the character and "LOSES"
    GMES_MES_TEXT_ZOOM, // given text that stretches in and shrinks out
    GMES_MES_TEXT, // given text, shown still
    GMES_MES_TIMER, // two digits that count down
    GMES_MES_GREAT, // "GREAT!"
    GMES_MES_BRAVO, // "BRAVO!"
    GMES_MES_STRIKE, // "STRIKE!"
    GMES_MES_RECORD, // "NEW RECORD"
    GMES_MES_READY_GO, // "READY", then "GO!"
    GMES_MES_GAME_OVER, // "GAME OVER"
    GMES_MES_WINNERS_2, // two names and "WINS!"
    GMES_MES_TIME_UP, // "TIME UP"
    GMES_MES_DRAW, // "DRAW"
    GMES_MES_GOAL, // "GOAL"
    GMES_MES_WINNERS_3, // three names and "WINS!"
};

#endif
