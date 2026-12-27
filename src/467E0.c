// The small window at the edge of the screen that says what the buttons do.
// Mario Party 2: the MBHelpWin functions.

// The prototype in functions.us.h does not fit the definition, but other files only match with it.
#define MBHelpWinCreate func_80045D84_header
#define MBHelpWinKill func_80045E6C_header
#include "common.h"
#include "game/object.h"
#undef MBHelpWinCreate
#undef MBHelpWinKill

typedef struct MBHelpWin {
    u8 type;
    u8 hideF;
    s16 y;
    omObjData* obj;
    s16 winID;
    char unk_0A[2];
    char* mesBuf; //messageID / pointer to message?
    char* insertMes;
} MBHelpWin;

void sMBHelpWinClose(MBHelpWin *work);

void sMBHelpWinMain(omObjData *obj);
extern u8 omAllPauseF;
void sMBHelpWinOpen(MBHelpWin *msg);

void MBHelpWinKill(MBHelpWin *work);

typedef struct HelpWinMes {
    u8 *text;
    s16 length;
} HelpWinMes;
extern s32 mbDiceMoveNum;

MBHelpWin *MBHelpWinCreate(s16 type, s16 y, u8 hideable);

HelpWinMes mbHelpWinMesTbl[] = {
    { "\x81\xA7\x81\x40\x82\x62\x82\x88\x82\x8F\x82\x8F\x82\x93\x82\x85", 4 }, // "〒　Ｃｈｏｏｓｅ"
    { "\x83\xBF\x81\x40\x82\x63\x82\x85\x82\x83\x82\x89\x82\x84\x82\x85", 4 }, // "α　Ｄｅｃｉｄｅ"
    { "\x83\xBF\x81\x40\x82\x61\x82\x8C\x82\x8F\x82\x83\x82\x8B", 3 }, // "α　Ｂｌｏｃｋ"
    { "\x83\xC0\x81\x40\x82\x6C\x82\x81\x82\x90", 3 }, // "β　Ｍａｐ"
    { "\x83\xC0\x81\x40\x82\x61\x82\x81\x82\x83\x82\x8B", 3 }, // "β　Ｂａｃｋ"
    { "\x8E\x6E\x81\x40\x82\x61\x82\x81\x82\x83\x82\x8B\x81\x40\x82\x94\x82\x8F\x81\x40\x82\x66\x82\x81\x82\x8D\x82\x85", 7 }, // "始　Ｂａｃｋ　ｔｏ　Ｇａｍｅ"
    { "\x87\x40\x81\x40\x82\x6C\x82\x8F\x82\x96\x82\x85\x82\x93", 4 }, // "①　Ｍｏｖｅｓ"
    { "\x83\xC0\x81\x63\x83\x50\x81\x4A\x81\x5B\x83\x80\x82\xF0\x82\xE2\x82\xDF\x82\xE9", 9 }, // "β…ケ゛ームをやめる"
    { "\x83\xC0\x81\x63\x82\xDC\x82\xA6\x82\xCC\x82\xA9\x81\x4A\x82\xDF\x82\xF1\x82\xC9\x82\xE0\x82\xC6\x81\x4A\x82\xE9", 12 }, // "β…まえのか゛めんにもと゛る"
    { "\x83\xBF\x81\x40\x82\x72\x82\x85\x82\x94\x82\x94\x82\x89\x82\x8E\x82\x87\x82\x93", 5 }, // "α　Ｓｅｔｔｉｎｇｓ"
    { "\x83\xBF\x81\x63\x82\xBB\x82\xA4\x82\xB3\x82\xCC\x82\xAB\x82\xE8\x82\xA9\x82\xA6", 10 }, // "α…そうさのきりかえ"
    { "\x89\x45\x81\x40\x82\x6E\x82\x96\x82\x85\x82\x92\x82\x96\x82\x89\x82\x85\x82\x97", 5 }, // "右　Ｏｖｅｒｖｉｅｗ"
    { "\x89\x45\x81\x63\x83\x50\x81\x4A\x81\x5B\x83\x80\x82\xC9\x82\xE0\x82\xC6\x81\x4A\x82\xE9", 9 } // "右…ケ゛ームにもと゛る"
};

// Open the window with its text.
void sMBHelpWinOpen(MBHelpWin *msg) {
    HelpWinMes *mess = &mbHelpWinMesTbl[msg->type];
    s32 length = mess->length;
    s32 width = length * 11 + 16;

    msg->winID = HuWinCreate(160 - width / 2, msg->y, width, 20, 0, 0);
    if (msg->insertMes != NULL) {
        HuWinInsertMesSet(msg->winID, msg->insertMes, 0);
    }
    HuWinPriSet(msg->winID, 5);
    HuWinBGTPLvlSet(msg->winID, 0);
    msg->mesBuf = MallocTemp(mess->length * 2 + 1);
    HuWinStrConvert(msg->mesBuf, mess->text);
    LoadStringIntoWindow(msg->winID, msg->mesBuf, -1, -1);
    HuWinMesSpeedSet(msg->winID, 0);
}

// Close the window.
void sMBHelpWinClose(MBHelpWin *work) {
    HuWinKill(work->winID);
    FreeTemp(work->mesBuf);
    work->winID = -1;
}

// Each frame: close the window in a pause if that is wanted, and open it again.
void sMBHelpWinMain(omObjData *obj) {
    MBHelpWin *work;

    work = (MBHelpWin *)obj->data;
    if ((work->hideF == 1) && (omAllPauseF != 0)) {
        if (work->winID >= 0) {
            sMBHelpWinClose(work);
        }
    } else if (work->winID < 0) {
        sMBHelpWinOpen(work);
    }
}

// Make the window. Type 6 also shows the number of moves that are left.
MBHelpWin *MBHelpWinCreate(s16 type, s16 y, u8 hideable) {
    MBHelpWin *help;
    omObjData *obj;

    help = MallocTemp(sizeof(MBHelpWin));
    if (help != NULL) {
        help->type = type;
        help->y = y;
        help->hideF = hideable;
        obj = omAddObj(0x100, 0, 0, -1, sMBHelpWinMain);
        help->obj = obj;
        obj->data = help;
        omSetStatBit(help->obj, OM_STAT_NO_ALL_PAUSE);
        help->winID = -1;
        if (type != 6) {
            help->insertMes = NULL;
        } else {
            help->insertMes = MallocTemp(8);
            sprintf(help->insertMes, "\t%2d\x08", (s16) mbDiceMoveNum);
            return help;
        }
    }
    return help;
}

// Remove the window. The number of moves is only freed while the window is open.
void MBHelpWinKill(MBHelpWin *work) {
    if (work != NULL) {
        work->obj->data = NULL;
        omDelObj(work->obj);
        if (work->winID >= 0) {
            HuWinKill(work->winID);
            FreeTemp(work->mesBuf);
            if (work->insertMes != NULL) {
                FreeTemp(work->insertMes);
            }
        }
        FreeTemp(work);
    }
}
