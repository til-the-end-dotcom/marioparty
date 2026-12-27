// Rumble Pak control, and the text windows: printing messages, choices and styled windows.
// Mario Party 2: part of 84FF0.c. Mario Party 3: vibrator.c, window.c.

#include "common.h"
#include "game/vibrator.h"
#include "game/sprite.h"
#include "game/window.h"
#include "6D4E0.h"

#define mp1SpaceCharacter 0x10
#define mp1UnkCharacter 0x20

extern TextWindow* HuWinData;
extern u8 HuWinComKeyWriteIdx;
extern u8 HuWinComKeyReadIdx;

void HuWinComKeyAdd(s16 pad0, s16 pad1, s16 pad2, s16 pad3, s16 frames);

void PRENMICallbackVibrator(void);
extern s16 vibratorActiveF;
void _StopVibrator(s16 *contId);

s32 _InitVibrator(void);
s32 _ResetVibrator(s16 *contId);

#define SI_WAIT_BLOCK 1 // the whole thread waits

#define SI_CLIENT_RETRACE 0 // after every retrace

#define SI_CLIENT_RESET 1 // when the reset button is pressed

void InitVibrator(void);
s32 RequestSIFunction(HuSiMessage * siMessg, HuSiFunc func, void * arg, s32 type);
void AddSIClient(functionListEntry *entry, s16 type, void *func);
extern functionListEntry sVibratorRetraceClient;
void RetraceCallbackVibrator(void);
extern functionListEntry sVibratorPreNmiClient;

void ResetVibrator(s16 contId);

void _StartVibrator(s16 *contId);
extern VibratorState HuVibratorTbl[4];

void _RepeatVibrator(VibratorSetting *setting);

void RepeatVibrator(s16 contId, s16 onTime, s16 offTime, s16 duration);

void HuWinStrStripBreaks(u8 *src, u8 *dst);

void HuWinInsertMesSetStrip(s16 winId, u32 mess, s8 slot);

void HuWinFrameRound(u8 *buf, s32 w, s32 h);

typedef struct HuWinScriptKey {
    s16 pad[4];
    s16 frames;
} HuWinScriptKey;
extern HuWinScriptKey HuWinComKeyQueue[32];
extern u16 ContBtnRep[];

s16 HuWinPadButtonGet(TextWindow *window);
void HuWinComKeyRead(u16 *buf);

void HuWinStyledTPLvlSet(s32 winId, s32 alpha);

extern OSPfs HuVibPfs[4];

#define WIN_COMKEY_MAX 32

// Sets the selected item of a window (a macro in Mario Party 2 as well)
#define SET_CHOICE(window, no) \
    do { \
        (window)->choiceNo = (no); \
    } while (0)

void HuWinStyledDispOn(s32 winId);

void HuWinStyledPriSet(s16 winId, s32 priority);

s32 __osMotorAccess(OSPfs *pfs, s32 flag);
typedef struct HuWinStyle {
    s32 file;
    s32 backFile;
    s16 width;
    s16 height;
    s16 textX;
    s16 textY;
    s16 textWidth;
    s16 textHeight;
    s16 centerX;
    s16 centerY;
    u8 textColor;
} HuWinStyle;

enum {
    WIN_CURSOR_HIDDEN,
    WIN_CURSOR_APPEAR,
    WIN_CURSOR_IDLE,
    WIN_CURSOR_MOVE,    // to another choice
    WIN_CURSOR_CHOSEN,
    WIN_CURSOR_WAIT
};

void HuWinCursorProc(TextWindow *window, HuWinChoice *choice);

s32 HuWinChoiceProc(s16);

s32 HuWinStyledCreate(s32 x, s32 y, s32 type);
HuSprite *HuSprGet(s16 group, s16 member);
void *sHuWinLayerGet(s16 winId, u8 color);
s32 HuWinCursorAdvance(TextWindow *window);
void HuWinPageClear(TextWindow *window);
void *DataReadTemp(s32);
void HuWinProc(void);

extern u8 *HuWinCharTbls[16];
extern HuWinStyle HuWinStyleTbl[];

// Counts the updates, for blinking.
u8 HuWinTimer = 0;
u8 HuWinInitF = 0;
// 0: all characters have the same width, for Japanese. 1 to 3: each character has its own width.
u8 HuWinLanguage = 1;

// Colors of the background and of the nine text colors.
HuWinColor HuWinColorTbl[] = {
    { 64, 64, 128 },
    { 0, 0, 0 },
    { 32, 14, 113 },
    { 231, 0, 20 },
    { 255, 0, 255 },
    { 0, 171, 41 },
    { 0, 62, 249 },
    { 255, 255, 0 },
    { 255, 255, 255 },
    { 128, 255, 128 }
};

// Brighter colors, HuWinColorTblSet.
HuWinColor HuWinColorTbl2[] = {
    { 64, 64, 128 },
    { 0, 0, 0 },
    { 32, 14, 113 },
    { 255, 0, 0 },
    { 255, 0, 255 },
    { 0, 255, 0 },
    { 0, 255, 255 },
    { 255, 255, 0 },
    { 255, 255, 255 },
    { 128, 255, 128 }
};

// Character widths in the large font.
u8 HuWinCharWidthTbl[256] = {
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     4,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     4, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
     6,  6,  6,  6,  6,  6,  6,  6,  6,  6, 10, 10,  6,  6,  6,  6,
     4,  6,  6,  6,  6,  6,  6,  8,  6,  4,  6,  8,  6,  8,  8,  6,
     6,  8,  6,  6,  6,  6,  6,  8,  8,  6,  6,  6,  2,  6,  6,  6,
     4,  6,  6,  6,  6,  6,  4,  6,  6,  2,  4,  6,  2,  8,  6,  6,
     6,  6,  6,  6,  4,  6,  6,  8,  6,  6,  6, 10, 10, 10, 10, 10,
    10, 10,  6, 10, 10,  4, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
     6,  6,  6,  6,  8,  8, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,  6, 10
};

// Character widths in the small font.
u8 HuWinSmallCharWidthTbl[256] = {
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     4,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     4, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
     6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  8,  8,  6,  6,  6,  6,
     4,  6,  6,  6,  6,  6,  6,  8,  6,  4,  6,  8,  6,  8,  8,  6,
     6,  8,  6,  6,  6,  6,  6,  8,  8,  6,  6,  6,  2,  6,  6,  6,
     4,  6,  6,  6,  6,  6,  4,  6,  6,  4,  4,  6,  4,  8,  6,  6,
     6,  6,  6,  6,  4,  6,  6,  8,  6,  6,  6,  8,  8,  8,  8,  8,
     8,  8,  6,  8,  8,  4,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,
     8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,
     8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,
     8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,
     6,  6,  6,  6,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,
     8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,
     8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,
     8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  6, 10
};

u8 HuWinCornerMaskTbl[8] = { 4, 0x8C, 0x4C, 0xEF, 0x8E, 0xFF, 0xCF, 0xFF };
// The last text color goes through these.
HuWinColor HuWinBlinkColorTbl[] = { { 255, 64, 64 }, { 255, 255, 32 }, { 255, 64, 64 }, { 255, 255, 32 } };

// Per retrace update of the four motors.
void RetraceCallbackVibrator(void) {
    s16 i;
    VibratorState *state;
    OSPfs *pfs;

    if (vibratorActiveF == 0) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            state = &HuVibratorTbl[i];
            pfs = &HuVibPfs[i];

            if (state->stat != VIB_STAT_NONE) {
                if (state->duration != 0) {
                    state->duration--;
                    __osMotorAccess(pfs, 0);
                }
            }
        }
    } else {
        for (i = 0; i < MAX_PLAYERS; i++) {
            state = &HuVibratorTbl[i];
            pfs = &HuVibPfs[i];

            switch (state->mode) {
                case VIB_MODE_STOP:
                    state->duration--;
                    if (state->duration == 0) {
                        state->stat = VIB_STAT_OFF;
                        state->mode = VIB_MODE_NONE;
                    }
                    __osMotorAccess(pfs, 0);
                    break;

                case VIB_MODE_START:
                    __osMotorAccess(pfs, 1);
                    state->stat = VIB_STAT_ON;
                    state->mode = VIB_MODE_NONE;
                    break;

                case VIB_MODE_REPEAT:
                    if (state->timer <= 0) {
                        switch (state->stat) {
                            case VIB_STAT_OFF:
                                if (state->onTime != 0) {
                                    __osMotorAccess(pfs, 1);
                                    state->stat = VIB_STAT_ON;
                                    state->timer = state->onTime;
                                }
                                break;
                            case VIB_STAT_ON:
                                if (state->offTime != 0) {
                                    __osMotorAccess(pfs, 0);
                                    state->stat = VIB_STAT_OFF;
                                    state->timer = state->offTime;
                                }
                                break;
                        }
                    }
                    state->timer--;

                    // Stop at the end of the time.
                    if (state->duration != 0) {
                        state->duration--;
                        if (state->duration == 0) {
                            state->mode = VIB_MODE_STOP;
                            state->duration = 3;
                        }
                    }
                    break;
            }
        }
    }
}

// Stop all motors when the reset button is pressed.
void PRENMICallbackVibrator(void) {
    s16 i;
    s16 id;

    vibratorActiveF = 0;

    for (i = 0; i < MAX_PLAYERS; ++i) {
        id = i;
        _StopVibrator(&id);
    }
}

// SI thread part of InitVibrator: sets up the motors of all controllers.
s32 _InitVibrator(void) {
    s16 i;

    for (i = 0; i < MAX_PLAYERS; ++i) {
        _ResetVibrator(&i);
    }

    return 0;
}

// Initialize the motors and register the retrace and reset callbacks.
void InitVibrator(void) {
    HuSiMessage siMesg;

    vibratorActiveF = 1;
    RequestSIFunction(&siMesg, &_InitVibrator, NULL, SI_WAIT_BLOCK);
    AddSIClient(&sVibratorRetraceClient, SI_CLIENT_RETRACE, &RetraceCallbackVibrator);
    AddSIClient(&sVibratorPreNmiClient, SI_CLIENT_RESET, &PRENMICallbackVibrator);
}

// Set up one controller's motor and stop it.
s32 _ResetVibrator(s16 *contId) {
    s16 id;
    s32 result;

    id = *contId;
    result = osMotorInit(&siEventMesgQ, &HuVibPfs[id], id);
    if (result == 0) {
        HuVibratorTbl[*contId].stat = VIB_STAT_OFF;
        __osMotorAccess(&HuVibPfs[*contId], 0);
    } else {
        HuVibratorTbl[*contId].stat = VIB_STAT_NONE;
    }
    HuVibratorTbl[*contId].mode = VIB_MODE_NONE;
    return result;
}

// Ask the SI thread to reset one controller's rumble.
void ResetVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _ResetVibrator, &contId, SI_WAIT_BLOCK);
}

// SI thread part of StartVibrator: the motor goes on at the next retrace.
void _StartVibrator(s16 *contId) {
    VibratorState *state;

    state = &HuVibratorTbl[*contId];
    if (state->stat != VIB_STAT_NONE) {
        state->mode = VIB_MODE_START;
    }
}

// Turns on the motor of a controller.
void StartVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _StartVibrator, &contId, SI_WAIT_BLOCK);
}

// SI thread part of StopVibrator: the motor is told to stop for three frames.
void _StopVibrator(s16 *contId) {
    VibratorState *state;

    state = &HuVibratorTbl[*contId];
    if (state->stat != VIB_STAT_NONE) {
        state->mode = VIB_MODE_STOP;
        state->duration = 3;
    }
}

// Turns off the motor of a controller.
void StopVibrator(s16 contId) {
    HuSiMessage siMesg;
    RequestSIFunction(&siMesg, _StopVibrator, &contId, SI_WAIT_BLOCK);
}

// Start pulsing: onTime frames on, offTime frames off, for duration frames (0 = until stopped).
void _RepeatVibrator(VibratorSetting *setting) {
    VibratorState *state;

    state = &HuVibratorTbl[setting->stateIdx];
    if (state->stat != VIB_STAT_NONE) {
        state->stat = VIB_STAT_OFF;
        state->mode = VIB_MODE_REPEAT;
        state->onTime = setting->onTime;
        state->offTime = setting->offTime;
        state->duration = setting->duration;
        state->timer = 0;
    }
}

// Rumble a controller in an on and off pattern for the given duration.
void RepeatVibrator(s16 contId, s16 onTime, s16 offTime, s16 duration) {
    HuSiMessage siMesg;
    VibratorSetting setting;

    setting.stateIdx = contId;
    setting.onTime = onTime;
    setting.offTime = offTime;
    setting.duration = duration;
    RequestSIFunction(&siMesg, _RepeatVibrator, &setting, SI_WAIT_BLOCK);
}

// Starts the window system: window table, fonts and the update process.
void HuWinInit(void) {
    s16 i;

    if (HuWinInitF == 0) {
        HuWinData = MallocTemp(WIN_MAX * sizeof(TextWindow));
        for (i = 0; i < WIN_MAX; i++) {
            HuWinData[i].listPri = -1;
        }
        HuWinData[0].prev = -1;
        HuWinData[0].next = 1;
        HuWinData[0].listPri = 0;
        HuWinData[1].prev = 0;
        HuWinData[1].next = -1;
        HuWinData[1].listPri = -0x218;
        HuWinComKeyReadIdx = 0;
        HuWinComKeyWriteIdx = 0;
        HuWinPri = 10000;
        switch (HuWinLanguage) {
            case 0:
                HuWinFontData = DataReadTemp(0x7A);
                HuWinSmallFontData = DataReadTemp(0x86);
                break;
            case 1:
            case 2:
            case 3:
                HuWinFontData = DataReadTemp(0x7A);
                HuWinSmallFontData = DataReadTemp(0x86);
                break;
        }
        HuWinUpdateProc = omAddPrcObj(HuWinProc, 0x1001, 0x800, 0);
        omPrcSetStatBit(HuWinUpdateProc, 0xA0);
        HuWinInitF = 1;
        HuWinSizeBreakIgnoreF = 0;
        HuWinPauseF = 0;
        HuWinBGSprData = (s32) DataReadTemp(0x77);
        HuWinTextSprData = (s32) DataReadTemp(0x78);
    }
}

// Opens a window and returns its id, or -1 if all are in use. flags 1 leaves the corners square.
s16 HuWinCreate(s16 x, s16 y, s16 width, s16 height, s32 unused, s16 flags) {
    TextWindow *window;
    HuSprite *sprite;
    s32 size;
    s32 w;
    s32 h;
    s16 winId;
    s16 i;
    s16 group;

    for (winId = 2; winId < WIN_MAX; winId++) {
        if (HuWinData[winId].listPri == -1) {
            break;
        }
    }
    if (winId == WIN_MAX) {
        return -1;
    }
    if (width & 1) {
        width++;
    }
    window = &HuWinData[winId];
    window->next = 1;
    window->prev = HuWinData[1].prev;
    window->listPri = 32000;
    HuWinData[HuWinData[1].prev].next = winId;
    HuWinData[1].prev = winId;
    window->x = x;
    window->y = y;
    window->w = width;
    window->h = height;
    window->bufW = (width + 15) & 0xFFF0;
    window->bufH = height + 16;
    window->scaleX = window->scaleY = 1.0f;
    window->textX = window->textY = window->cursorX = window->cursorY = 4;
    window->textW = width - 8;
    window->textH = height - 8;
    window->stat = WIN_STAT_IDLE;
    window->defaultColor = window->color = 7;
    window->speed = window->charTime = 1;
    window->charW = 10;
    window->charH = 12;
    window->spaceX = 0;
    window->spaceY = 2;
    window->arrowX = window->w - window->charW;
    window->arrowY = window->h - window->charH;
    window->centerX = window->centerY = 0;
    window->fontSize = 0;
    window->bgR = HuWinColorTbl[0].r;
    window->bgG = HuWinColorTbl[0].g;
    window->bgB = HuWinColorTbl[0].b;
    window->padMask = 15;
    window->choiceNo = 0;
    window->attr = 0;
    window->string = NULL;
    window->insertNo = -1;
    window->scrollSpeed = 2;
    for (i = 0; i < 10; i++) {
        window->insertMes[i] = NULL;
    }
    for (i = 0; i < 10; i++) {
        window->layerPixels[i] = NULL;
    }
    window->symbolPixels = NULL;
    window->cursorSprRes = -1;
    for (i = 0; i < 20; i++) {
        window->sprSlots[i] = i >= 12 ? -1 : 0;
    }
    window->cursorStat = 0;
    window->bgSprRes = SprAnimRead((void *) HuWinBGSprData);
    window->textSprRes = SprAnimRead((void *) HuWinTextSprData);
    window->sprGrp = group = SprCreate(20, 5);
    for (i = 0; i < 10; i++) {
        HuSprAlphaSet(group, i, 255);
        SprAttrReset(group, i, 0xFFFF);
        SprAttrSet(group, i, 0x1009000);
        HuSprAnmModeSet(group, i, 0);
        SprAnimSet(group, i, window->bgSprRes, i);
        SprPosSet(group, i, 0, 0);
        HuSprColorSet(group, i, HuWinColorTbl[i].r, HuWinColorTbl[i].g, HuWinColorTbl[i].b);
        HuSprParentSet(group, i, 0);
    }
    HuSprParentSet(group, 0, -1);
    SprPosSet(group, 0, x, y);
    sprite = HuSprGet(group, 0);
    sprite->res->images[0].width = width;
    sprite->res->images[0].height = height;
    HuMemFree(sprite->res->images[0].pixels);
    w = width;
    h = height;
    size = w * h / 2;
    sprite->res->images[0].pixels = window->layerPixels[0] = HuMemAlloc(size);
    memset(window->layerPixels[0], 0xFF, size);
    if (flags != 1) {
        HuWinFrameRound(window->layerPixels[0], w, h);
    }
    HuSprAlphaSet(group, 0, 100);
    SprAttrReset(group, 0, HUSPR_ATTR_DISPOFF);
    HuSprAnmModeSet(group, 0, 0);
    HuSprAlphaSet(group, WIN_SPR_SYMBOL, 256);
    SprAttrReset(group, WIN_SPR_SYMBOL, 0xFFFF);
    SprAttrSet(group, WIN_SPR_SYMBOL, 0x1009000);
    HuSprAnmModeSet(group, WIN_SPR_SYMBOL, 0);
    SprAnimSet(group, WIN_SPR_SYMBOL, window->textSprRes, 0);
    SprPosSet(group, WIN_SPR_SYMBOL, 0, 0);
    HuSprParentSet(group, WIN_SPR_SYMBOL, 0);
    for (i = 0; i < 20; i++) {
        SprPrioSet(group, i, HuWinPri);
    }
    SprPrioSet(group, WIN_SPR_CURSOR, HuWinPri - 1);
    window->prio = HuWinPri;
    HuWinPri -= 32;
    return winId;
}

// Round off the corners of a 4 bit per pixel picture; two bytes of mask per line.
void HuWinFrameRound(u8 *buf, s32 w, s32 h) {
    u8 left;
    u8 right;
    s16 i;

    for (i = 0; i < 4; i++) {
        buf[i * (s16)w / 2] &= HuWinCornerMaskTbl[i * 2];
        buf[i * (s16)w / 2 + 1] &= HuWinCornerMaskTbl[i * 2 + 1];
        buf[((s16)h - i - 1) * (s16)w / 2] &= HuWinCornerMaskTbl[i * 2];
        buf[((s16)h - i - 1) * (s16)w / 2 + 1] &= HuWinCornerMaskTbl[i * 2 + 1];
        right = (HuWinCornerMaskTbl[i * 2] >> 4) | (HuWinCornerMaskTbl[i * 2] << 4);
        left = (HuWinCornerMaskTbl[i * 2 + 1] >> 4) | (HuWinCornerMaskTbl[i * 2 + 1] << 4);
        *(buf + ((s16)w - 4) / 2 + i * (s16)w / 2) &= left;
        *(buf + (((s16)w - 4) / 2 + 1) + i * (s16)w / 2) &= right;
        *(buf + ((s16)w - 4) / 2 + ((s16)h - i - 1) * (s16)w / 2) &= left;
        *(buf + (((s16)w - 4) / 2 + 1) + ((s16)h - i - 1) * (s16)w / 2) &= right;
    }
}

// Starts printing a message (a number or a pointer) in a window. x or y of -2 centers the text, -1 keeps the current place.
// Mario Party 2: HuWinMesSet
void LoadStringIntoWindow(s16 winId, void* mes, s16 x, s16 y) {
    void* text;
    s32 height;
    TextWindow* window = &HuWinData[winId];

    if (window->string != NULL) {
        if (window->usingStringIDBool != 0) {
            HuStrFree(window->string);
        }
    }
    
    window->timer = 1;
    
    if ((u32) mes > 0x80000000U) { // x pointer to x text, not x number
        window->usingStringIDBool = 0;
        window->stringPtr = mes;
    } else {
        window->usingStringIDBool = 1;
        text = HuStrRead((u32)mes);
        window->string = text;
        window->stringPtr = text;
    }
    
    if (!(x < 0)) {
        window->cursorX = x;
    }
    
    else if (x == -2) {
        window->cursorX = (window->w - HuWinMesWidthGet(window->stringPtr, window->fontSize)) / 2;
    }
    
    if (y >= 0) {
        window->cursorY = y;
    } else if (y == -2) {
        height = -(window->fontSize < 1);
        height = height & 0x0C;
        window->cursorY = (window->h - (height | 8)) / 2;
    }
    
    window->stat = WIN_STAT_PRINT;
    window->choiceNum = 0;
}

// Number of characters in a text. A voicing mark belongs to the character before it.
s16 HuWinStrLen(u8* str) {
    s16 len = 0;

    for (; *str != 0; str++) {
        if ((*str >= mp1UnkCharacter) | (*str == mp1SpaceCharacter)) {
            len += 1;
        }
        
        if (((*str + 0x80) & 0xFF) < 2U) {
            len -= 1;
        }
    }
    return len;
}

// Width of a text in pixels.
s16 HuWinMesWidthGet(u8* str, s16 fontSize) {
    s16 width = 0;

    for (; *str != 0; str++) {
        if ((u8)(*str + 0x80) >= 2) {
                width += (fontSize == 0) ? HuWinCharWidthTbl[*str] : HuWinSmallCharWidthTbl[*str];
        }
    }
    return width;
}

// Clears, then sets window flags (WIN_ATTR_*).
void HuWinAttrChange(s16 id, s32 mask, s32 flags) {
    TextWindow* window = &HuWinData[id];

    window->attr &= ~mask;
    window->attr |= flags;
}

// Sets one of the ten texts that the codes 0x11 to 0x1A insert.
void HuWinInsertMesSet(s16 winId, void* mess, s8 slot) {
    TextWindow* window = &HuWinData[winId];

    if (window->insertMes[slot] != NULL) {
        if (window->insertFreeF[slot] != 0) {
            HuStrFree(window->insertMes[slot]);
        }
    }
    
    if (0x80000000U < (u32) mess) { // a pointer to a text, not a number
        window->insertFreeF[slot] = 0;
        window->insertMes[slot] = mess;
        return;
    }
    
    window->insertFreeF[slot] = 1;
    window->insertMes[slot] = HuStrRead((s32)mess);
}

// Adds a picture to a window at x, y. Returns its sprite slot, or -1.
s16 HuWinSprAdd(s16 win_id, s32 spriteMainFsPair, s16 x, s16 y, s16 bank) {
    TextWindow* window = &HuWinData[win_id];
    s16 spriteId;
    s16 i;
    void* file;

    for (i = 12; i < 20; i++) {
       if (window->sprSlots[i] == -1) {
           break;
        }
    }

    if (i == 20) {
        return -1;
    }
 
    file = DataRead(spriteMainFsPair);
    spriteId = SprAnimRead(file);
    window->sprSlots[i] = spriteId;
    HuMemDirectFree(file);
    SprAnimSet(window->sprGrp, i, spriteId, bank);
    SprPosSet(window->sprGrp, i, x, y);
    HuSprParentSet(window->sprGrp, i, 0);
    return i;
}

// Adds a picture that is also a choice.
s16 HuWinChoiceSprAdd(s16 winId, s32 dataId, s16 x, s16 y, s16 bank) {
    TextWindow* window = &HuWinData[winId];
    HuWinChoice* choice;
    s32 slot;

    slot = HuWinSprAdd(winId, dataId, x, y, bank);
    choice = &window->choices[window->choiceNum];
    choice->x = x;
    choice->y = y;
    choice->w = 0;
    choice->h = 0;
    choice->stat = 1;
    window->choiceNum += 1;
    return slot;
}

// Selects the large (0) or the small font (8).
void HuWinFontSizeSet(s16 winId, u8 size) {
    TextWindow* window = &HuWinData[winId];
    window->fontSize = size;
}

// Returns the window with this id.
TextWindow* HuWinPtrGet(s16 winId) {
    return &HuWinData[winId];
}

// Sprite resource in a slot of the window.
s16 HuWinSprIdGet(s16 winId, s16 slot) {
    TextWindow* window = &HuWinData[winId];
    return window->sprSlots[slot];
}

// Move a window.
void HuWinPosSet(s16 winId, s32 x, s16 y) {
    TextWindow* textWindow = &HuWinData[winId];
    SprPosSet(textWindow->sprGrp, 0, x, y);
}

// Scale the whole window.
void HuWinScaleSet(s16 winId, f32 x, f32 y) {
    TextWindow* window = &HuWinData[winId];
    s16 i;

    window->scaleX = x;
    window->scaleY = y;

    for (i = 0; i < 11; i++) {
        SprScaleSet(window->sprGrp, i, x, y);
    }
}

// Sets the center point that the window scales and turns around.
void HuWinCenterPointSet(s16 id, s32 x, s32 y) {
    TextWindow *window = &HuWinData[id];
    HuSprite *sprite;
    s16 i;

    window->centerX = x;
    window->centerY = y;
    sprite = HuSprGet(window->sprGrp, 0);
    for (i = 0; i < sprite->res->animNum; i++) {
        sprite->res->images[i].centerX = x;
        sprite->res->images[i].centerY = y;
    }
    sprite = HuSprGet(window->sprGrp, WIN_SPR_SYMBOL);
    for (i = 0; i < sprite->res->animNum; i++) {
        sprite->res->images[i].centerX = x;
        sprite->res->images[i].centerY = y;
    }
}

// Rotate the window background.
void HuWinZRotSet(s16 winId, f32 degrees) {
    TextWindow* textWindow = &HuWinData[winId];
    SprRotSet(textWindow->sprGrp, 0, degrees);
}

// Set the text speed: frames per character. 0 prints at once.
void HuWinMesSpeedSet(s16 winId, s32 speed) {
    TextWindow* textWindow = &HuWinData[winId];
    
    textWindow->speed = speed;
    textWindow->charTime = speed;
}

// Set the draw priority of the window.
void HuWinPriSet(s16 winId, s32 priority) {
    TextWindow* window = &HuWinData[winId];
    s16 i;

    window->prio = priority;

    for (i = 0; i < 20; i++) {
        SprPrioSet(window->sprGrp, i, priority);
    }

    if (window->cursorSprRes != -1) {
        SprPrioSet(window->sprGrp, WIN_SPR_CURSOR, (priority - 1));
    }
}

// Set the background opacity. 0 hides it.
void HuWinBGTPLvlSet(s16 winId, s16 alpha) {
    TextWindow* window = &HuWinData[winId];
    
    if (alpha == 0) {
        SprAttrSet(window->sprGrp, 0, HUSPR_ATTR_DISPOFF);
    } else {
        SprAttrReset(window->sprGrp, 0, HUSPR_ATTR_DISPOFF);
    }
    
    HuSprAlphaSet(window->sprGrp, 0, alpha);
}

// Sets the opacity of the text. The colored symbols get the opposite value.
void HuWinMesTPLvlSet(s16 winId, s32 alpha) {
    TextWindow* window = &HuWinData[winId];
    s16 i;

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(window->sprGrp, i, alpha);
    }

    HuSprAlphaSet(window->sprGrp, WIN_SPR_SYMBOL, (0xFF - alpha));
}

// Sets the text color.
void HuWinMesColSet(s16 winId, u8 color) {
    TextWindow* window = &HuWinData[winId];
    window->color = color;
}

// Changes the first text color, which is the shadow behind the characters.
void HuWinMesPalFirstSet(s16 winId, u8 r, u8 g, u8 b) {
    TextWindow* window = &HuWinData[winId];
    HuSprColorSet(window->sprGrp, 1, r, g, b);
}

// Prints as much of the message as the text speed allows this frame. Codes below 0x20 change the color, insert another text, start a new line or page, and mark choices. Returns 0 once the message has ended.
s32 HuWinMesProc(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    HuWinChoice *select;

    while (window->timer >= window->charTime) {
        while (*window->stringPtr < 0x21) {
            if (*window->stringPtr == 0) {
                if (window->insertNo >= 0) {
                    window->insertNo = -1;
                    window->stringPtr = window->mesReturnPtr;
                    continue;
                }
                if (window->usingStringIDBool) {
                    HuStrFree(window->string);
                }
                window->string = NULL;
                window->stat = WIN_STAT_IDLE;
                HuWinSizeBreakIgnoreF = 0;
                return 0;
            }
            if (*window->stringPtr < 10) {
                window->color = *window->stringPtr - 1;
            }
            if ((u8) (*window->stringPtr - 0x11) < 10) {
                window->insertNo = *window->stringPtr - 0x11;
                if (window->insertMes[window->insertNo] != NULL) {
                    window->stringPtr++;
                    window->mesReturnPtr = window->stringPtr;
                    window->stringPtr = window->insertMes[window->insertNo];
                    continue;
                }
                window->insertNo = -1;
            }
            if ((window->attr & WIN_ATTR_OVERWRITE) && (*window->stringPtr == 16 || *window->stringPtr == 32)) {
                *window->stringPtr = 64;
                break;
            }
            switch (*window->stringPtr) {
                case 16:
                case 32:
                    window->stringPtr++;
                    window->lastCharW = HuWinLanguage != 0 ? 4 : window->fontSize == 0 ? 10 : 8;
                    if (HuWinCursorAdvance(window) == 0) {
                        window->stat = WIN_STAT_WAIT;
                        return 1;
                    }
                    break;
                case 10:
                    if (HuWinSizeBreakIgnoreF == 0 && HuWinNewLine(window) == 0) {
                        window->stringPtr++;
                        return 1;
                    }
                    window->stringPtr++;
                    break;
                case 11:
                    HuWinPageClear(window);
                    window->stringPtr++;
                    break;
                case 12:
                    select = &window->choices[window->choiceNum];
                    select->x = window->cursorX - window->centerX;
                    select->y = window->cursorY - window->centerY;
                    window->charTime = 0;
                    window->timer = 0;
                    window->stringPtr++;
                    break;
                case 13:
                    select = &window->choices[window->choiceNum];
                    select->w = window->cursorX - select->x;
                    select->h = window->cursorY - select->y + window->charH;
                    select->stat = 0;
                    window->charTime = window->speed;
                    window->choiceNum++;
                    if (window->choiceNum >= 24) {
                        osSyncPrintf("Select Max Over!\n");
                        window->choiceNum--;
                    }
                    window->stringPtr++;
                    break;
                case 14: {
                    s16 x = window->cursorX - window->textX;

                    x = (x + 12) / 12 * 12;
                    if (x < window->textW) {
                        window->cursorX = x + window->textX;
                    }
                    window->stringPtr++;
                    break;
                }
                default:
                    window->stringPtr++;
                    break;
            }
        }
        if (*window->stringPtr == 0xFF) {
            window->stat = WIN_STAT_WAIT;
            window->stringPtr++;
            return 1;
        }
        window->timer -= window->charTime;
        if (window->cursorY + window->charH > window->textY + window->textH) {
            window->stat = WIN_STAT_SCROLL;
            window->scrollY = 0;
            return 1;
        }
        if (*window->stringPtr >= 0x30) {
            HuWinCharDraw(winId, *window->stringPtr, 0, window->cursorX + 1, window->cursorY + 1);
            HuWinCharDraw(winId, *window->stringPtr, window->color, window->cursorX, window->cursorY);
        } else {
            HuWinCharDraw(winId, *window->stringPtr, 9, window->cursorX, window->cursorY);
        }
        window->stringPtr++;
        if (*window->stringPtr == 0x80 || *window->stringPtr == 0x81) {
            HuWinCharDraw(winId, *window->stringPtr, 0, window->charW + window->cursorX - 2, window->cursorY);
            HuWinCharDraw(winId, *window->stringPtr, window->color, window->charW + window->cursorX - 3, window->cursorY - 1);
            window->stringPtr++;
        }
        if (HuWinCursorAdvance(window) == 0) {
            return 1;
        }
        if (*window->stringPtr == 0) {
            return 0;
        }
    }
    window->timer++;
    return 1;
}

// Moves the cursor past the last character and starts a new line if the next one does not fit. Returns 0 if the page is full.
s32 HuWinCursorAdvance(TextWindow* window) {
    s32 width;

    window->cursorX = window->cursorX + (window->lastCharW + window->spaceX);
    
    if (HuWinLanguage == 0) {
        width = window->charW;
    } else if (window->fontSize == 8) {
        width = HuWinSmallCharWidthTbl[*window->stringPtr];
    } else {
        width = HuWinCharWidthTbl[*window->stringPtr];
    }
    
    if ((width + window->cursorX) > (window->textX + window->textW)) {
        if (*window->stringPtr >= 0x20) {
            return HuWinNewLine(window);
        }
    }
    return 1;
}

// Starts a new line. Returns 0 if the page is full.
s32 HuWinNewLine(TextWindow* window) {
    window->cursorX = window->textX;
    window->cursorY = window->cursorY + (window->charH + window->spaceY);
    return ((window->cursorY + window->charH) > (window->textY + window->textH)) ^ 1;
}

// Clears the text of a window and moves the cursor back to the top.
void HuWinPageClear(TextWindow* window) {
    s16 i;
    
    for (i = 1; i < 10; i++) {
        if (window->layerPixels[i] != NULL) {
            memset(window->layerPixels[i], 0, (window->bufW * window->h) / 2);
        }
    }

    if (window->symbolPixels != NULL) {
        memset(window->symbolPixels, 0, window->w * window->h);
    }
    
    window->cursorX = window->textX;
    window->cursorY = window->textY;
    window->cursorStat = 0;
}

// Draws the blinking mark for "press a button".
void sHuWinArrowProc(s16 winId) {
    TextWindow* window = &HuWinData[winId];
    
    if ((HuWinTimer & 7) < 6) {
        HuWinCharDraw(winId, 255, 0, window->arrowX, window->arrowY);
        HuWinCharDraw(winId, 255, window->defaultColor, (window->arrowX - 1), (window->arrowY - 1));
        return;
    }
    
    HuWinCharErase(winId, (window->arrowX - 1), (window->arrowY - 1), (window->charW + 1), window->charH + 1);
}

// Clear the text of a window.
void HuWinMesClear(s16 winId) {
    HuWinPageClear(&HuWinData[winId]);
}

// Ignore line breaks in the next message measurement.
void HuWinSizeIgnoreBreaks(void) {
    HuWinSizeBreakIgnoreF = 1;
}

void HuMemCopy(void* src, void* dst, s32 size);

void HuMemDelayedFree(void* arg0);

// Scrolls the text up by one line, a few pixels a frame. Returns 0 at the end.
s32 sHuWinScrollProc(TextWindow *window) {
    u8 *old;
    u8 *pixels;
    s16 i;

    window->scrollY += window->scrollSpeed;
    if (window->scrollY > window->charH) {
        for (i = 1; i < 10; i++) {
            if (window->layerPixels[i] != NULL) {
                HuSprite *sprite;

                old = window->layerPixels[i];
                sprite = HuSprGet(window->sprGrp, i);
                pixels = sprite->res->images[i].pixels = window->layerPixels[i] = HuMemAlloc(window->bufW * window->bufH / 2);
                memset(pixels, 0, window->bufW * window->bufH / 2);
                HuMemCopy(old + window->bufW * (window->charH + window->spaceY + window->textY) / 2, pixels + window->bufW * window->textY / 2, window->bufW * window->cursorY / 2);
                HuMemDelayedFree(old);
            }
        }
        if (window->symbolPixels != NULL) {
            HuSprite *sprite;

            old = (u8 *) window->symbolPixels;
            sprite = HuSprGet(window->sprGrp, WIN_SPR_SYMBOL);
            pixels = sprite->res->images[0].pixels = (window->symbolPixels = HuMemAlloc(window->bufW * window->bufH));
            memset(pixels, 0, window->bufW * window->bufH);
            HuMemCopy(old + window->bufW * (window->charH + window->spaceY + window->textY), pixels + window->bufW * window->textY, window->bufW * window->cursorY);
            HuMemDelayedFree(old);
        }
        return 0;
    }
    for (i = 1; i < 10; i++) {
        if (window->layerPixels[i] != NULL) {
            HuSprGet(window->sprGrp, i)->res->images[i].pixels = (void *) (window->bufW / 2 * window->scrollY + (u32) window->layerPixels[i]);
        }
    }
    if (window->symbolPixels != NULL) {
        HuSprGet(window->sprGrp, WIN_SPR_SYMBOL)->res->images[0].pixels = (void *) (window->bufW * window->scrollY + (u32) window->symbolPixels);
    }
    return 1;
}

// Draws one character into the picture of its color. Color 9 is for the colored symbols.
void HuWinCharDraw(s16 winId, u8 c, u8 color, s16 x, s16 y) {
    TextWindow *window = &HuWinData[winId];
    u8 *dst;
    u8 *src;
    s16 width;
    s16 height;
    s16 stride;
    s16 pitch;
    s16 i;
    s16 j;
    void *pixels;
    s32 n;

    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    pixels = sHuWinLayerGet(winId, color);
    if (color < 9) {
        if (window->fontSize == 0) {
            n = c;
            src = (u8 *) HuWinFontData + HuWinFontData->charOfs + (n - 0x30) * 0x3C;
            width = 10;
            if (HuWinLanguage != 0) {
                width = HuWinCharWidthTbl[n];
            }
            height = 12;
            stride = 5;
        } else {
            src = (u8 *) HuWinSmallFontData + HuWinSmallFontData->charOfs + (c - 0x30) * 0x20;
            if (HuWinLanguage == 0) {
                width = 8;
            } else {
                width = HuWinSmallCharWidthTbl[c];
                if (width > 8) {
                    width = 8;
                }
            }
            height = 8;
            stride = 4;
        }
        window->lastCharW = width;
        if ((window->attr & WIN_ATTR_OVERWRITE) && c != 0x80 && c != 0x81 && color == 0) {
            HuWinCharErase(winId, x - 1, y - 2, width + (n = window->spaceX + 3), height + 2);
        }
        dst = (u8 *) pixels + (x + y * window->bufW) / 2;
        pitch = window->bufW / 2;
        if (x & 1) {
            for (j = 0; j < height; j++) {
                for (i = 0; i < width / 2; i++) {
                    dst[i] |= *src >> 4;
                    dst[i + 1] |= *src << 4;
                    src++;
                }
                src += stride - i;
                dst += pitch;
            }
        } else {
            for (j = 0; j < height; j++) {
                for (i = 0; i < width / 2; i++) {
                    dst[i] |= *src;
                    src++;
                }
                src += stride - i;
                dst += pitch;
            }
        }
    } else {
        window->lastCharW = 10;
        if ((window->attr & WIN_ATTR_OVERWRITE) && c != 0x80 && c != 0x81) {
            HuWinCharErase(winId, x - 1, y - 2, window->charW + 3, window->charH + 2);
        }
        src = (u8 *) HuWinFontData + HuWinFontData->symbolOfs + (c - 0x20) * 0x78;
        dst = (u8 *) pixels + x + y * window->bufW;
        for (j = 0; j < window->charH; j++) {
            for (i = 0; i < window->charW; i++) {
                dst[i] |= *src;
                src++;
            }
            dst += window->bufW;
        }
    }
}

// Erases a rectangle in the pictures of all colors.
void HuWinCharErase(s16 winId, s16 x, s16 y, s16 width, s16 height) {
    TextWindow *window;
    void *layer;
    u8 *pixels;
    u8 *dst;
    s16 i;
    s16 j;
    s16 k;

    window = &HuWinData[winId];
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    for (i = 1; i < 11; i++) {
        if (i == 10) {
            layer = window->symbolPixels;
        } else {
            layer = window->layerPixels[i];
        }
        if (layer != NULL) {
            pixels = sHuWinLayerGet(winId, i - 1);
            if (i < 10) {
                dst = pixels + (x + y * window->bufW) / 2;
                if (x & 1) {
                    for (j = 0; j < height; j++) {
                        for (k = 0; k < width / 2; k++) {
                            dst[k] &= 0xF0;
                            dst[k + 1] &= 0x0F;
                        }
                        dst += window->bufW / 2;
                    }
                } else {
                    for (j = 0; j < height; j++) {
                        for (k = 0; k < width / 2; k++) {
                            dst[k] = 0;
                        }
                        dst += window->bufW / 2;
                    }
                }
            } else {
                dst = pixels + x + y * window->bufW;
                for (j = 0; j < height; j++) {
                    for (k = 0; k < width; k++) {
                        dst[k] = 0;
                    }
                    dst += window->bufW;
                }
            }
        }
    }
}

// Returns the pixels of the picture for a text color. They are allocated on first use.
void *sHuWinLayerGet(s16 winId, u8 color) {
    TextWindow *window = &HuWinData[winId];
    s16 group = window->sprGrp;
    HuSprite *sprite;
    s16 width;
    s16 stride;
    void *pixels;

    sprite = HuSprGet(group, color + 1);
    if (color < 9 && window->layerPixels[color + 1] != NULL) {
        return sprite->res->images[color + 1].pixels;
    }
    if (color == 9 && window->symbolPixels != NULL) {
        return sprite->res->images[0].pixels;
    }
    color++;
    width = window->bufW;
    stride = window->bufH;
    if (color < 10) {
        HuMemFree(sprite->res->images[color].pixels);
        sprite->res->images[color].width = width;
        sprite->res->images[color].height = window->h;
        { s32 size = width * stride / 2;
        pixels = sprite->res->images[color].pixels = window->layerPixels[color] = HuMemAlloc(size);
        memset(window->layerPixels[color], 0, size); }
    } else {
        HuMemFree(sprite->res->images[0].pixels);
        sprite->res->images[0].width = width;
        sprite->res->images[0].height = window->h;
        { s32 size = width * stride;
        pixels = sprite->res->images[0].pixels = window->symbolPixels = HuMemAlloc(size);
        memset(window->symbolPixels, 0, size); }
        HuMemFree(sprite->res->palette);
        sprite->res->palette = HuMemAlloc(0xC8);
        HuMemCopy(&HuWinFontData->palette, sprite->res->palette, 0xC8);
    }
    if (!(window->attr & WIN_ATTR_HIDDEN)) {
        SprAttrReset(group, color, HUSPR_ATTR_DISPOFF);
    }
    return pixels;
}

// Window process: prints, takes input and animates each open window every frame.
void HuWinProc(void) {
    TextWindow *window;
    s16 i;
    s16 color;

    while (1) {
        HuPrcVSleep();
        i = HuWinData->next;
        while (HuWinData[i].next != -1) {
            window = &HuWinData[i];
            color = HuWinTimer % 4;
            HuSprColorSet(window->sprGrp, 9, HuWinBlinkColorTbl[color].r, HuWinBlinkColorTbl[color].g, HuWinBlinkColorTbl[color].b);
            if ((HuWinPauseF == 0 || (window->attr & WIN_ATTR_PAUSE_IGNORE)) && omPauseChk() + omAllPauseF != 0) {
                i = HuWinData[i].next;
                continue;
            }
            switch (window->stat) {
                case WIN_STAT_PRINT:
                    HuWinMesProc(i);
                    break;
                case WIN_STAT_WAIT:
                    sHuWinArrowProc(i);
                    if (!(window->attr & WIN_ATTR_INPUT_LOCK) && (HuWinPadButtonGet(window) & 0xC000)) {
                        PlaySound((window->attr & WIN_ATTR_ALT_SOUND) ? 0x34 : 0x46);
                        window->stat = WIN_STAT_PRINT;
                        HuWinCharErase(i, window->arrowX - 1, window->arrowY - 1, window->charW + 1, window->charH + 1);
                    }
                    break;
                case WIN_STAT_SCROLL:
                    if (sHuWinScrollProc(window) == 0) {
                        window->cursorY -= window->charH + window->spaceY;
                        window->stat = WIN_STAT_PRINT;
                    }
                    break;
                case WIN_STAT_CHOICE:
                    if (HuWinChoiceProc(i) == 0) {
                        window->stat = WIN_STAT_IDLE;
                    }
                    break;
            }
            HuWinCursorProc(window, &window->choices[window->choiceNo]);
            i = HuWinData[i].next;
        }
        HuWinTimer++;
    }
}

// What a window is doing (WIN_STAT_*).
s16 HuWinStatGet(s16 winId) {
    return HuWinData[winId].stat;
}

// Lets the player pick a choice and waits. Returns its number, or -1 if canceled. noCancel stops B from canceling.
s32 HuWinChoiceWait(s16 id, s16 initial, s32 noCancel) {
    TextWindow *window = &HuWinData[id];
    void *data;

    if (window->cursorSprRes == -1) {
        data = DataRead(0x85);
        window->cursorSprRes = SprAnimRead(data);
        HuMemDirectFree(data);
        SprAnimSet(window->sprGrp, WIN_SPR_CURSOR, window->cursorSprRes, 0);
        HuSprAlphaSet(window->sprGrp, WIN_SPR_CURSOR, 0x100);
        SprAttrReset(window->sprGrp, WIN_SPR_CURSOR, 0xFFFF);
        SprAttrSet(window->sprGrp, WIN_SPR_CURSOR, 0x01009000);
        SprPrioSet(window->sprGrp, WIN_SPR_CURSOR, window->prio - 1);
    }
    if (noCancel != 0) {
        window->attr |= WIN_ATTR_NO_CANCEL;
    }
    window->choiceNo = initial;
    window->stat = WIN_STAT_CHOICE;
    window->cursorStat = 1;
    window->cursorTimer = 0;
    while (HuWinStatGet(id) == WIN_STAT_CHOICE) {
        HuPrcVSleep();
    }
    return window->choiceNo;
}

// Moves the choice with the control stick or buttons: to the nearest one in that direction, or around to the other side. Returns 0 when a choice was made or canceled.
s32 HuWinChoiceProc(s16 winId) {
    TextWindow *window;
    s16 cur;
    s16 sel;
    s16 dir;
    s16 btn;
    s16 cx;
    s16 cy;
    s16 count;
    s16 i;
    s16 best;
    s16 d;
    s16 d2;
    f32 dist;
    f32 dist2;
    f32 f;
    s32 temp; // window number, then entry address, then flags

    temp = winId;
    window = &HuWinData[temp];
    cur = window->choiceNo;
    sel = cur;
    dir = -1;
    if (window->cursorStat != WIN_CURSOR_MOVE) {
        btn = HuWinPadButtonGet(window);
    } else {
        btn = 0;
    }
    if (btn & L_JPAD) {
        dir = 0;
    }
    if (btn & R_JPAD) {
        dir = 2;
    }
    if (btn & U_JPAD) {
        dir = 1;
    }
    if (btn & D_JPAD) {
        dir = 3;
    }
    cx = window->choices[cur].x;
    cy = window->choices[cur].y;
    dist2 = dist = 100000.0f;
    count = window->choiceNum;
    switch (dir) {
    case 0:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y == cy && window->choices[i].x < cx) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x < cx) {
                    f = cx - window->choices[i].x;
                    if (f < dist) {
                        dist = f;
                        sel = i;
                    }
                }
            }
        } else {
            best = -1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x > best) {
                    best = window->choices[i].x;
                    sel = i;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y < cy) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y < cy) {
                    d = cy - window->choices[i].y;
                    f = d;
                    if (f <= dist) {
                        if (f < dist) {
                            dist2 = 100000.0f;
                        }
                        d2 = cx - window->choices[i].x;
                        f = (s16)(d2 * d2);
                        if (f < dist2) {
                            dist = d;
                            dist2 = f;
                            sel = i;
                        }
                    }
                }
            }
        } else {
            best = -1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y > best) {
                    best = window->choices[i].y;
                }
            }
            dist2 = 100000.0f;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == best) {
                    d2 = cx - window->choices[i].x;
                    f = (s16)(d2 * d2);
                    if (f < dist2) {
                        dist2 = f;
                        sel = i;
                    }
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y == cy && cx < window->choices[i].x) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && cx < window->choices[i].x) {
                    f = window->choices[i].x - cx;
                    if (f < dist) {
                        dist = f;
                        sel = i;
                    }
                }
            }
        } else {
            best = 1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x < best) {
                    best = window->choices[i].x;
                    sel = i;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < count; i++) {
            if (i != cur && cy < window->choices[i].y) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && cy < window->choices[i].y) {
                    d = window->choices[i].y - cy;
                    f = d;
                    if (f <= dist) {
                        if (f < dist) {
                            dist2 = 100000.0f;
                        }
                        d2 = cx - window->choices[i].x;
                        f = (s16)(d2 * d2);
                        if (f < dist2) {
                            dist = d;
                            dist2 = f;
                            sel = i;
                        }
                    }
                }
            }
        } else {
            best = 1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y < best) {
                    best = window->choices[i].y;
                }
            }
            dist2 = 100000.0f;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == best) {
                    d2 = cx - window->choices[i].x;
                    f = (s16)(d2 * d2);
                    if (f < dist2) {
                        dist2 = f;
                        sel = i;
                    }
                }
            }
        }
        break;
    }
    if (window->choiceNo != sel) {
        temp = (s32)&window->choices[window->choiceNo];
        SET_CHOICE(window, sel);
        window->cursorStat = 3;
        window->cursorFromX = ((HuWinChoice *)temp)->x - 12;
        window->cursorFromY = ((HuWinChoice *)temp)->y + 8;
        temp = (s32)&window->choices[sel];
        window->cursorToX = ((HuWinChoice *)temp)->x - 12;
        window->cursorToY = ((HuWinChoice *)temp)->y + 8;
        window->cursorTimer = 0;
        PlaySound(0xF5);
    }
    // The B button, unless canceling is not allowed.
    i = !(window->attr & WIN_ATTR_NO_CANCEL) << 14;
    if (btn & A_BUTTON) {
        if (window->choices[window->choiceNo].stat == 2) {
            PlaySound(0xF9);
            return 1;
        } else {
            window->cursorStat = 4;
            window->cursorTimer = 0;
            PlaySound(0xF7);
            return 0;
        }
    } else if ((btn & i)) {
        window->cursorStat = WIN_CURSOR_HIDDEN;
        window->cursorTimer = 0;
        window->choiceNo = -1;
        PlaySound(0xF8);
        return 0;
    }
    return 1;
}

// Animates the hand that points at the selected choice.
void HuWinCursorProc(TextWindow *window, HuWinChoice *choice) {
    f32 dx;
    f32 dy;
    f32 len;
    f32 ox;
    f32 oy;
    f32 sx;
    f32 sy;
    f32 x;
    f32 y;

    sy = 1.0f;
    x = choice->x - 12;
    y = choice->y + 8;
    sx = sy;
    switch (window->cursorStat) {
        case WIN_CURSOR_HIDDEN:
            if (window->cursorSprRes == -1) {
                return;
            }
            SprAttrSet(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
            return;
        case 1:
                sy = window->cursorTimer / 8.0f;
                window->cursorTimer++;
                sx = sy;
                if (window->cursorTimer >= 8) {
                    window->cursorTimer = 0;
                    window->cursorStat = 2;
                }
            break;
        case 3:
            window->cursorTimer++;
            dx = window->cursorToX - window->cursorFromX;
            dy = window->cursorToY - window->cursorFromY;
            len = kmc_sqrtf(dx * dx + dy * dy);
            // Ten pixels a frame along the line between the two choices.
            ox = dx / len * 10.0f * window->cursorTimer;
            oy = dy / len * 10.0f * window->cursorTimer;
            dx = window->cursorFromX + ox - window->cursorToX;
            dy = window->cursorFromY + oy - window->cursorToY;
            if (dx * dx + dy * dy < 100.0f) {
                x = window->cursorToX;
                y = window->cursorToY;
                window->cursorTimer = 0;
                window->cursorStat = 2;
            } else {
                x = window->cursorFromX + ox;
                y = window->cursorFromY + oy;
            }
            break;
        case 2:
            window->cursorTimer = window->cursorTimer + 10.0f;
            if (window->cursorTimer >= 181) {
                window->cursorTimer = 0;
            }
            x += sindf(window->cursorTimer) * 4.0f;
            break;
        case 4:
            if (window->cursorTimer >= 11) {
                sy = 1.3333334f;
            } else {
                sy = ++window->cursorTimer / 30.0f + 1.0f;
            }
            sx = sy;
            break;
        case 5:
            if (--window->cursorTimer == 0) {
                window->cursorTimer = 0;
                window->cursorStat = 2;
            }
            break;
    }
    if (sx == 0.0f || sy == 0.0f) {
        SprAttrSet(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
        return;
    }
    dy = 0.8f;
    dx = sx * dy;
    SprScaleSet(window->sprGrp, WIN_SPR_CURSOR, dx * window->scaleX, (dy = sy * dy) * window->scaleY);
    SprPosSet(window->sprGrp, WIN_SPR_CURSOR, dx = x / dx * window->scaleX, dy = y / dy * window->scaleY);
    SprAttrReset(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
}

// Close a window and free everything it holds.
void HuWinKill(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    if (window->string != NULL && window->usingStringIDBool != 0) {
        HuStrFree(window->string);
    }
    for (i = 0; i < 10; i++) {
        if (window->insertMes[i] != NULL && window->insertFreeF[i] != 0) {
            HuStrFree(window->insertMes[i]);
        }
    }
    SprKill(window->sprGrp);
    SprAnimKill(window->bgSprRes);
    SprAnimKill(window->textSprRes);
    if (window->cursorSprRes != -1) {
        SprAnimKill(window->cursorSprRes);
    }
    window->listPri = -1;
    HuWinData[window->next].prev = window->prev;
    HuWinData[window->prev].next = window->next;
}

void DataCloseTemp(void *file);

// Closes all windows and shuts the window system down.
void HuWinAllKill(void) {
    s16 winId;

    if (HuWinInitF != 0) {
        winId = HuWinData[0].next;
        while (HuWinData[winId].next != -1) {
            HuWinKill(winId);
            winId = HuWinData[winId].next;
        }
        DataCloseTemp(HuWinFontData);
        DataCloseTemp(HuWinSmallFontData);
        DataCloseTemp((void *) HuWinBGSprData);
        DataCloseTemp((void *) HuWinTextSprData);
        FreeTemp(HuWinData);
        EndProcess(HuWinUpdateProc);
        HuWinInitF = 0;
    }
}

// Queues scripted input: nothing for delay frames, then the buttons for one frame. A value of -1 means that controller is read normally.
void HuWinComKeyWait(s16 pad0, s16 pad1, s16 pad2, s16 pad3, u8 delay) {
    HuWinComKeyAdd(-(~pad0 == 0), -(~pad1 == 0), -(~pad2 == 0), -(~pad3 == 0), delay);
    HuWinComKeyAdd(pad0, pad1, pad2, pad3, 1);
}

// Queues scripted input for one frame.
void HuWinComKeyGet(s32 pad0, s32 pad1, s32 pad2, s32 pad3) {
    HuWinComKeyAdd(pad0, pad1, pad2, pad3, 1);
}

// Add one entry to the scripted input queue.
void HuWinComKeyAdd(s16 pad0, s16 pad1, s16 pad2, s16 pad3, s16 frames) {
    HuWinComKeyQueue[HuWinComKeyWriteIdx].pad[0] = pad0;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].pad[1] = pad1;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].pad[2] = pad2;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].pad[3] = pad3;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].frames = frames;
    HuWinComKeyWriteIdx = (HuWinComKeyWriteIdx + 1) & 0x1F;
}

// Read the buttons at the front of the scripted input queue.
void HuWinComKeyRead(u16 *buf) {
    HuWinScriptKey *queue;
    HuWinScriptKey *entry;
    s32 no;
    s16 i;

    if (HuWinComKeyReadIdx == HuWinComKeyWriteIdx) {
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
    } else {
        i = 0;
        no = HuWinComKeyReadIdx;
        queue = HuWinComKeyQueue;
        entry = &queue[no];
        for (; i < 4; i++) {
            buf[i] = entry->pad[i];
            if ((s16)buf[i] == -1) {
                buf[i] = ContBtnRep[i];
            }
        }
        HuWinComKeyQueue[HuWinComKeyReadIdx].frames--;
        if (HuWinComKeyQueue[HuWinComKeyReadIdx].frames == 0) {
            HuWinComKeyReadIdx = (HuWinComKeyReadIdx + 1) & (WIN_COMKEY_MAX - 1);
        }
    }
}

// Empty the scripted input queue.
void HuWinComKeyReset(void) {
    HuWinComKeyWriteIdx = 0;
    HuWinComKeyReadIdx = 0;
}

// Buttons pressed by the controllers that this window listens to.
s16 HuWinPadButtonGet(TextWindow *window) {
    u16 buf[4];
    s16 btns = 0;

    if (window->attr & WIN_ATTR_COM_KEY) {
        HuWinComKeyRead(buf);
    }
    if (window->padMask & 1) {
        if (window->attr & WIN_ATTR_COM_KEY) {
            btns |= buf[0];
        } else {
            btns |= (ContBtnRep[0] & 0x3FFF) | (ContDStkTrg[0] & (A_BUTTON | B_BUTTON));
        }
    }
    if (window->padMask & 2) {
        if (window->attr & WIN_ATTR_COM_KEY) {
            btns |= buf[1];
        } else {
            btns |= (ContBtnRep[1] & 0x3FFF) | (ContDStkTrg[1] & (A_BUTTON | B_BUTTON));
        }
    }
    if (window->padMask & 4) {
        if (window->attr & WIN_ATTR_COM_KEY) {
            btns |= buf[2];
        } else {
            btns |= (ContBtnRep[2] & 0x3FFF) | (ContDStkTrg[2] & (A_BUTTON | B_BUTTON));
        }
    }
    if (window->padMask & 8) {
        if (window->attr & WIN_ATTR_COM_KEY) {
            btns |= buf[3];
        } else {
            btns |= (ContBtnRep[3] & 0x3FFF) | (ContDStkTrg[3] & (A_BUTTON | B_BUTTON));
        }
    }
    return btns;
}

// Turns a two-byte character into its code in the fonts, or 16 (a space) if unknown.
u8 HuWinCharIndexGet(u8 *str) {
    s16 row;
    s16 i;

    for (row = 0; row < 16; row++) {
        for (i = 0; i < 32; i += 2) {
            if (HuWinCharTbls[row][i] == str[0] && HuWinCharTbls[row][i + 1] == str[1]) {
                return i / 2 + row * 16;
            }
        }
    }
    return 16;
}

// Converts a two-byte text into font codes.
void HuWinStrConvert(u8* dst, u8* src) {
    for (; *src != 0; dst++, src += 2) {
        *dst = HuWinCharIndexGet(src);
    }
    *dst = 0;
}

// Sets the background color.
void HuWinBGColSet(s16 win, u8 r, u8 g, u8 b) {
    TextWindow* window = &HuWinData[win];
    
    window->bgR = r;
    window->bgG = g;
    window->bgB = b;
    HuSprColorSet(window->sprGrp, 0, r, g, b);
}

// Choose which controllers can answer a window (bit per port).
void HuWinPadMaskSet(s16 winId, s32 padMask) {
    TextWindow* window = &HuWinData[winId];

    window->padMask = (window->padMask & 0xF0) | padMask;
}

// Hides a window.
void HuWinDispOff(s16 id) {
    TextWindow* window = &HuWinData[id];
    s16 i;

    for (i = 0; i < 10; i++) {
        if (window->layerPixels[i] != NULL) {
            SprAttrSet(window->sprGrp, i, HUSPR_ATTR_DISPOFF);
        }
    }
    
    if (window->symbolPixels != NULL) {
        SprAttrSet(window->sprGrp, WIN_SPR_SYMBOL, HUSPR_ATTR_DISPOFF);
    }
    
    if (window->cursorSprRes != -1) {
        SprAttrSet(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    }
    
    window->attr |= WIN_ATTR_HIDDEN;
}

// Shows a hidden window.
void HuWinDispOn(s16 winId) {
    TextWindow* window = &HuWinData[winId];
    s16 i;

    for (i = 0; i < 10; i++) {
        if (window->layerPixels[i] != NULL) {
            SprAttrReset(window->sprGrp, i, HUSPR_ATTR_DISPOFF);
        }
    }
    
    if (window->symbolPixels != NULL) {
        SprAttrReset(window->sprGrp, WIN_SPR_SYMBOL, HUSPR_ATTR_DISPOFF);
    }
    
    if (window->cursorSprRes != -1) {
        SprAttrReset(window->sprGrp, WIN_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    }
    
    window->attr &= ~WIN_ATTR_HIDDEN;
}

// Stops or allows going on with a button.
void HuWinInputLockSet(s16 winId, s32 lock) {
    TextWindow* window = &HuWinData[winId];

    if (lock != 0) {
        window->attr |= WIN_ATTR_INPUT_LOCK;
    } else {
        window->attr &= ~WIN_ATTR_INPUT_LOCK;
    }
}

// Disables a choice. Picking it only plays a sound.
void HuWinChoiceDisable(s32 winId, s16 choice) {
    TextWindow* window = &HuWinData[winId];
    window->choices[choice].stat = 2;
}

// Gives a window the second, brighter set of text colors.
void HuWinColorTblSet(s32 winId) {
    TextWindow *window = &HuWinData[winId];
    s16 sprite = window->sprGrp;
    s16 i;

    for (i = 0; i < 10; i++) {
        HuSprColorSet(sprite, i, HuWinColorTbl2[i].r, HuWinColorTbl2[i].g, HuWinColorTbl2[i].b);
    }
}

// Number of the selected choice.
s16 HuWinChoiceNoGet(s32 winId) {
    return HuWinData[winId].choiceNo;
}

// Copy a string without its line breaks.
void HuWinStrStripBreaks(u8 *src, u8 *dst) {
    while (*src != 0) {
        if (*src == '\n') {
            src++;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = *src;
}

// Set an insert string and remove its line breaks.
void HuWinInsertMesSetStrip(s16 winId, u32 mess, s8 slot) {
    TextWindow *window = &HuWinData[winId];

    HuWinInsertMesSet(winId, mess, slot);
    HuWinStrStripBreaks(window->insertMes[slot], window->insertMes[slot]);
}

// Creates a hidden window in one of the preset styles (background pictures and layout).
s32 HuWinStyledCreate(s32 x, s32 y, s32 type) {
    HuWinStyle *style = &HuWinStyleTbl[type - 2];
    TextWindow *window;
    HuSprite *sprite;
    s32 winId;
    s32 member;
    s32 i;

    winId = HuWinCreate(x, y, style->width, style->height, 0, 0);
    HuWinMesSpeedSet(winId, 0);
    window = &HuWinData[winId];
    window->cursorX = window->textX = style->textX;
    window->cursorY = window->textY = style->textY;
    window->textW = style->textWidth;
    window->textH = style->textHeight;
    HuWinCenterPointSet(winId, style->centerX, style->centerY);
    window->arrowX = window->cursorX + style->textWidth - window->charW;
    window->arrowY = window->cursorY + style->textHeight - window->charH;
    if (type == 5) {
        window->spaceX = 0;
    }
    member = HuWinSprAdd(winId, style->file, 0, 0, 0);
    window->imageSlot = member;
    SprPrioSet(window->sprGrp, member, 15000);
    SprPosSet(window->sprGrp, member, 0, 0);
    SprScaleSet(window->sprGrp, member, 0.0f, 0.0f);
    sprite = HuSprGet(window->sprGrp, member);
    for (i = 0; i < sprite->res->animNum; i++) {
        sprite->res->images[i].centerX = style->centerX;
        sprite->res->images[i].centerY = style->centerY;
    }
    member = HuWinSprAdd(winId, style->backFile, 0, 0, 0);
    window->imageSlot2 = member;
    SprPrioSet(window->sprGrp, member, 15000);
    SprPosSet(window->sprGrp, member, 0, 0);
    SprScaleSet(window->sprGrp, member, 0.0f, 0.0f);
    SprAttrSet(window->sprGrp, window->imageSlot2, HUSPR_ATTR_XLU);
    HuSprAlphaSet(window->sprGrp, window->imageSlot2, 0xFF);
    HuSprColorSet(window->sprGrp, window->imageSlot2, 0xFF, 0xD3, 0x4F);
    sprite = HuSprGet(window->sprGrp, member);
    for (i = 0; i < sprite->res->animNum; i++) {
        sprite->res->images[i].centerX = style->centerX;
        sprite->res->images[i].centerY = style->centerY;
    }
    HuWinBGTPLvlSet(winId, 0);
    HuWinMesPalFirstSet(winId, 0xC0, 0xC0, 0xC0);
    HuWinMesColSet(winId, style->textColor);
    window->defaultColor = style->textColor;
    HuWinScaleSet(winId, 0.0f, 0.0f);
    return winId;
}

// Opens a styled window by growing it from nothing.
void HuWinStyledOpen(s32 winId, s32 soundF) {
    TextWindow *window = &HuWinData[winId];
    f32 scale;

    HuWinInputLockSet(winId, 1);
    if (soundF != 0) {
        PlaySound(0x3A);
    }
    for (scale = 0.0f; scale <= 1.0f; scale += 0.1f) {
        SprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
        SprScaleSet(window->sprGrp, window->imageSlot2, scale, scale);
        HuWinScaleSet(winId, scale, scale);
        HuPrcVSleep();
    }
    SprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
    SprScaleSet(window->sprGrp, window->imageSlot2, 1.0f, 1.0f);
    HuWinScaleSet(winId, 1.0f, 1.0f);
    HuWinInputLockSet(winId, 0);
}

// Opens a styled window at once.
void HuWinStyledDispOn(s32 winId) {
    TextWindow *window = &HuWinData[winId];

    HuWinInputLockSet(winId, 1);
    SprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
    SprScaleSet(window->sprGrp, window->imageSlot2, 1.0f, 1.0f);
    HuWinScaleSet(winId, 1.0f, 1.0f);
    HuWinInputLockSet(winId, 0);
}

// Closes a styled window by shrinking it.
void HuWinStyledClose(s32 winId, s32 soundF) {
    TextWindow *window = &HuWinData[winId];
    f32 scale = 1.0f;

    HuWinInputLockSet(winId, 1);
    if (soundF != 0) {
        PlaySound(0x3B);
    }
    while (scale > 0.0f) {
        SprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
        SprScaleSet(window->sprGrp, window->imageSlot2, scale, scale);
        HuWinScaleSet(winId, scale, scale);
        scale -= 0.1f;
        HuPrcVSleep();
    }
    SprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
    SprScaleSet(window->sprGrp, window->imageSlot2, scale, scale);
    HuWinScaleSet(winId, scale, scale);
    HuWinInputLockSet(winId, 0);
}

// Sets the opacity of a styled window's background pictures.
void HuWinStyledTPLvlSet(s32 winId, s32 alpha) {
    TextWindow *window = &HuWinData[winId];

    SprAttrSet(window->sprGrp, window->imageSlot, HUSPR_ATTR_XLU);
    HuSprAlphaSet(window->sprGrp, window->imageSlot, (u8)alpha);
    SprAttrSet(window->sprGrp, window->imageSlot2, HUSPR_ATTR_XLU);
    HuSprAlphaSet(window->sprGrp, window->imageSlot2, (u8)alpha);
}

// Closes a styled window and frees its pictures.
void HuWinStyledKill(s32 winId) {
    TextWindow *window = &HuWinData[winId];

    SprAnimKill(HuWinSprIdGet(winId, window->imageSlot));
    SprAnimKill(HuWinSprIdGet(winId, window->imageSlot2));
    HuWinKill(winId);
}

// Set the draw priority of a styled window.
void HuWinStyledPriSet(s16 winId, s32 priority) {
    TextWindow *window = &HuWinData[winId];

    HuWinPriSet(winId, (s16)priority);
    SprPrioSet(window->sprGrp, window->imageSlot, priority + 1);
    SprPrioSet(window->sprGrp, window->imageSlot2, priority + 1);
}

u8 *HuWinCharTbls[16] = {
    "\x8F\x49\x8D\x95\x90\xC2\x90\xD4\x8E\x87\x97\xCE\x90\x85\x89\xA9\x94\x92\x8C\xF5\x8D\x73\x95\xC5\x81\x83\x81\x84\x81\xA6\x81\xA6", // "終黒青赤紫緑水黄白光行頁＜＞※※"
    "\x81\x40\x87\x40\x87\x41\x87\x42\x87\x43\x87\x44\x87\x45\x87\x46\x87\x47\x87\x48\x87\x49\x81\xA6\x81\xA6\x81\xA6\x81\xA6\x81\xA6", // "　①②③④⑤⑥⑦⑧⑨⑩※※※※※"
    "\x81\xA6\x83\xBF\x83\xC0\x87\x85\x87\x89\x87\x88\x87\x87\x83\xA4\x81\xA7\x81\x9C\x81\x9A\x8E\x6E\x89\x45\x81\xA6\x81\xA6\x81\xA6", // "※αβ㊤㊨㊧㊦Ζ〒●★始右※※※"
    "\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58\x81\x9B\x81\x99\x81\x7B\x81\x7C\x81\x7E\x81\xA8", // "０１２３４５６７８９○☆＋－×→"
    "\x81\xA6\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82\x67\x82\x68\x82\x69\x82\x6A\x82\x6B\x82\x6C\x82\x6D\x82\x6E", // "※ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯ"
    "\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73\x82\x74\x82\x75\x82\x76\x82\x77\x82\x78\x82\x79\x81\x68\x81\x66\x81\xA6\x81\xA6\x81\xA6", // "ＰＱＲＳＴＵＶＷＸＹＺ”’※※※"
    "\x81\xA6\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F", // "※ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏ"
    "\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9A\x81\xA6\x81\xA6\x81\xA6\x81\xA6\x81\xA6", // "ｐｑｒｓｔｕｖｗｘｙｚ※※※※※"
    "\x81\x4A\x81\x8B\x81\x41\x81\x42\x81\x5B\x81\x44\x82\xF0\x82\x9F\x82\xA1\x82\xA3\x82\xA5\x82\xA7\x82\xE1\x82\xE3\x82\xE5\x82\xC1", // "゛°、。ー．をぁぃぅぇぉゃゅょっ"
    "\x81\xA6\x82\xA0\x82\xA2\x82\xA4\x82\xA6\x82\xA8\x82\xA9\x82\xAB\x82\xAD\x82\xAF\x82\xB1\x82\xB3\x82\xB5\x82\xB7\x82\xB9\x82\xBB", // "※あいうえおかきくけこさしすせそ"
    "\x82\xBD\x82\xBF\x82\xC2\x82\xC4\x82\xC6\x82\xC8\x82\xC9\x82\xCA\x82\xCB\x82\xCC\x82\xCD\x82\xD0\x82\xD3\x82\xD6\x82\xD9\x82\xDC", // "たちつてとなにぬねのはひふへほま"
    "\x82\xDD\x82\xDE\x82\xDF\x82\xE0\x82\xE2\x82\xE4\x82\xE6\x82\xE7\x82\xE8\x82\xE9\x82\xEA\x82\xEB\x82\xED\x82\xF1\x81\xA6\x81\xA6", // "みむめもやゆよらりるれろわん※※"
    "\x81\x75\x81\x76\x81\x49\x81\x48\x81\xF2\x81\xF3\x83\x92\x83\x40\x83\x42\x83\x44\x83\x46\x83\x48\x83\x83\x83\x85\x83\x87\x83\x62", // "「」！？♯♭ヲァィゥェォャュョッ"
    "\x81\xA6\x83\x41\x83\x43\x83\x45\x83\x47\x83\x49\x83\x4A\x83\x4C\x83\x4E\x83\x50\x83\x52\x83\x54\x83\x56\x83\x58\x83\x5A\x83\x5C", // "※アイウエオカキクケコサシスセソ"
    "\x83\x5E\x83\x60\x83\x63\x83\x65\x83\x67\x83\x69\x83\x6A\x83\x6B\x83\x6C\x83\x6D\x83\x6E\x83\x71\x83\x74\x83\x77\x83\x7A\x83\x7D", // "タチツテトナニヌネノハヒフヘホマ"
    "\x83\x7E\x83\x80\x83\x81\x83\x82\x83\x84\x83\x86\x83\x88\x83\x89\x83\x8A\x83\x8B\x83\x8C\x83\x8D\x83\x8F\x83\x93\x81\x63\x81\xA5" // "ミムメモヤユヨラリルレロワン…▼"
};

HuWinStyle HuWinStyleTbl[] = {
    { 0x90020, 0x90089, 220, 45, 34, 12, 180, 28, 2, 25, 1 },
    { 0xB000F, 0xB0010, 220, 68, 26, 20, 192, 44, 0, 42, 1 },
    { 0xB0000, 0xB0001, 230, 90, 22, 14, 192, 56, 0, 48, 1 },
    { 0xB0011, 0xB0012, 230, 90, 28, 21, 192, 56, 0, 48, 1 }
};

