// Debug windows: small text windows with a font from the ROM and lines that can be selected. The light editor in 34D80.c uses them. Mario Party 2 does not have this file.

#include "common.h"

u32 strlen(const char *);
#include <stdarg.h>
#include "hu_dbg.h"
#include "156F0.h"

extern u8 HuDbgStrBuf[];


void sHuDbgWinClear(s16 winNo);

void sHuDbgWinDrawAll(void);
void sHuDbgWinBackDraw(s16 winNo);
void sHuDbgWinCursorDraw(s16 winNo);
void sHuDbgWinImageDraw(s16 winNo);

void sHuDbgWinBackInit(s32 unused);

void sHuDbgPalDim(u8 (*dst)[2], u8 (*src)[2], s16 count, s16 level);

s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode);
void sHuDbgPutc(u8, s32, s16, s16, u8);

// 8 bytes for each character
HuDbgGlyph *sHuDbgFont = NULL;
s8 *sHuDbgBackTex = NULL;
s8 *sHuDbgBackPal = NULL;
u16 sHuDbgPal[] = { 0, 0x3F, 0xF801, 0xF83F, 0x7C1, 0x7FF, 0xFFC1, 0xFFFF, 1 };

Gfx sHuDbgWinDL[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineLERP(TEXEL0, PRIMITIVE, TEXEL0_ALPHA, PRIMITIVE, 0, TEXEL0, PRIMITIVE, TEXEL0, TEXEL0, PRIMITIVE, TEXEL0_ALPHA, PRIMITIVE, 0, TEXEL0, PRIMITIVE, TEXEL0),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x00),
    gsDPSetPrimColor(0, 0, 0x00, 0x00, 0x00, 0x40),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsSPEndDisplayList()
};

u8 sHuDbgCursorTex[] = { 0x22, 0x22 };
u8 sHuDbgCursorBlinkTbl[16] = { 0, 1, 2, 4, 16, 32, 64, 128, 128, 64, 32, 16, 4, 2, 1, 0 };

// Empties the list of the debug windows, loads the font and adds the drawing to the models. Unused in the game.
void HuDbgWinInit(void) {
    s16 i;
    s32 size;

    for (i = 0; i < 18; i++) {
        HuDbgWinTbl[i].prio = 0xFF;
    }
    HuDbgWinTbl[0].prio = 0xFF;
    HuDbgWinTbl[0].next = 1;
    HuDbgWinTbl[1].prio = 0;
    HuDbgWinTbl[1].next = 0;
    D_800EE958 = 0;
    HuDbgBackLevel = 0x80;
    sHuDbgWinBackInit(0);
    sHuDbgPalDim(HuDbgPalDark, sHuDbgPal, 16, 0xA0);
    size = mainfs_ROM_START - D_31BFE0;
    sHuDbgFont = HuMemAllocTag(size, 0x7918);
    dmaRead(D_31BFE0, sHuDbgFont, size);
    HuDbgHookModelId = Hu3DHookFuncCreate(0, sHuDbgWinDrawAll, 6);
}

// Opens a debug window. Windows with a higher number are drawn first. Returns its number or -1.
s16 HuDbgWinCreate(s16 prio) {
    s16 no;
    s16 next;
    s16 prev;
    HuDbgWin *entry;

    for (no = 1; no < 18; no++) {
        if (HuDbgWinTbl[no].prio == 0xFF) {
            break;
        }
    }
    if (no == 18) {
        return -1;
    }
    next = HuDbgWinTbl[0].next;
    prev = 0;
    while (HuDbgWinTbl[next].prio != 0) {
        if (HuDbgWinTbl[next].prio < prio) {
            break;
        }
        prev = next;
        next = HuDbgWinTbl[next].next;
    }
    HuDbgWinTbl[prev].next = no;
    HuDbgWinTbl[no].next = next;
    HuDbgWinTbl[no].prio = prio;
    HuDbgWinTbl[no].image = NULL;
    HuDbgWinTbl[no].scaleX = 0x400;
    HuDbgWinTbl[no].scaleY = 0x400;
    HuDbgWinTbl[no].fieldNo = -1;
    HuDbgWinTbl[no].func = NULL;
    entry = &HuDbgWinTbl[no];
    entry->unk_18[0] = entry->unk_18[1] = entry->unk_18[2] = entry->unk_18[3] = 0;
    HuDbgWinTbl[no].attr = 0;
    return no;
}

void HuMemDelayedFree(void* arg0);

// Closes a debug window.
void HuDbgWinKill(s16 winNo) {
    s16 prev = 0;
    s16 cur = HuDbgWinTbl[0].next;

    while (HuDbgWinTbl[cur].prio != 0) {
        if (cur == winNo) {
            break;
        }
        prev = cur;
        cur = HuDbgWinTbl[cur].next;
    }
    if (HuDbgWinTbl[cur].prio != 0) {
        if (HuDbgWinTbl[winNo].image != NULL) {
            HuMemDelayedFree(HuDbgWinTbl[winNo].image);
        }
        HuDbgWinTbl[prev].next = HuDbgWinTbl[winNo].next;
        HuDbgWinTbl[winNo].prio = 0xFF;
    }
}

// Draws all debug windows. The function of a window writes its text just before.
void sHuDbgWinDrawAll(void) {
    s16 i;

    gSPDisplayList(gMainGfxPos++, sHuDbgWinDL);
    i = HuDbgWinTbl[0].next;
    while (HuDbgWinTbl[i].next != 0) {
        sHuDbgWinBackDraw(i);
        HuDbgWinNo = i;
        HuDbgFieldNum = 0;
        if (HuDbgWinTbl[i].func != NULL) {
            HuDbgWinTbl[i].cursorX = HuDbgWinTbl[i].marginX;
            HuDbgWinTbl[i].cursorY = HuDbgWinTbl[i].marginY;
            HuDbgWinTbl[i].func(i);
        }
        sHuDbgWinCursorDraw(i);
        sHuDbgWinImageDraw(i);
        i = HuDbgWinTbl[i].next;
    }
}

// Draws the dark ground of a window.
void sHuDbgWinBackDraw(s16 winNo) {
    HuDbgWin *image;
    s16 width;
    s16 height;

    gDPPipeSync(gMainGfxPos++);
    gDPSetRenderMode(gMainGfxPos++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    image = &HuDbgWinTbl[winNo];
    width = image->width;
    height = image->height;
    gDPLoadTLUT_pal16(gMainGfxPos++, 0, sHuDbgBackPal);
    gDPLoadTextureTile_4b(gMainGfxPos++, sHuDbgBackTex, G_IM_FMT_CI, 32, 32, 0, 0, 32, 32, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPTextureRectangle(gMainGfxPos++, image->x << 2, image->y << 2, (image->x + width) << 2, (image->y + height) << 2, 0, 0, 0, image->scaleX, image->scaleY);
}

// Makes the plain texture and the palette for the ground of the windows.
void sHuDbgWinBackInit(s32 unused) {
    u16 i;

    sHuDbgBackTex = HuMemAllocTag(0x200, 0x7918);
    for (i = 0; i < 0x200; i++) {
        sHuDbgBackTex[i] = 1;
    }
    sHuDbgBackPal = HuMemAllocTag(0x20, 0x7918);
    for (i = 0; i < 0x20; i += 2) {
        *(sHuDbgBackPal + i) = 0;
        *(sHuDbgBackPal + i + 1) = 0x11;
    }
    sHuDbgPalDim(sHuDbgBackPal, sHuDbgBackPal, 0x10, HuDbgBackLevel);
}

// Copies a palette with darker colors. level 0x100 keeps them.
void sHuDbgPalDim(u8 (*dst)[2], u8 (*src)[2], s16 count, s16 level) {
    u16 i;
    u16 color;
    u16 r;
    u16 g;
    u16 b;

    for (i = 0; i < count; i++) {
        color = (src[i][0] << 8) + src[i][1];
        g = color >> 6;
        b = color >> 1;
        r = color >> 11;
        r = ((r * level) >> 8) << 11;
        g = (((g & 0x1F) * level) >> 8) << 6;
        b = (((b & 0x1F) * level) >> 8) << 1;
        color = (r & 0xF800) | (g & 0x7C0) | (b & 0x3E) | (color & 1);
        dst[i][0] = color >> 8;
        dst[i][1] = color;
    }
}

// Draws the picture of a window, in pieces that fit into the texture memory. Only the window in front has bright colors.
void sHuDbgWinImageDraw(s16 winNo) {
    HuDbgWin *sprite;
    s16 stride;
    s16 width;
    s16 height;
    s16 sizeX;
    s16 sizeY;
    s16 x;
    s16 y;

    gDPPipeSync(gMainGfxPos++);
    gDPSetRenderMode(gMainGfxPos++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
    gDPSetPrimColor(gMainGfxPos++, 0, 0, 0, 0, 0, 0x40);
    sprite = &HuDbgWinTbl[winNo];
    if (HuDbgWinTbl[sprite->next].next == 0 || (sprite->attr & 1)) {
        gDPLoadTLUT_pal16(gMainGfxPos++, 0, sHuDbgPal);
    } else {
        gDPLoadTLUT_pal16(gMainGfxPos++, 0, HuDbgPalDark);
    }
    stride = (sprite->width + 1) & ~1;
    width = sprite->width;
    height = sprite->height;
    sizeY = 32;
    for (y = 0; y < height; y += 32) {
        sizeX = 64;
        if (y >= height - 32) {
            sizeY = height - y;
        }
        for (x = 0; x < width; x += 64) {
            if (x >= width - 64) {
                sizeX = width - x;
            }
            gDPLoadTextureTile_4b(gMainGfxPos++, (u32) sprite->image + (x + y * stride) / 2, G_IM_FMT_CI, stride, 32, 0, 0, 64, sizeY, 0,
                                  G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            gSPTextureRectangle(gMainGfxPos++, (sprite->x + x) << 2, (sprite->y + y) << 2, (sprite->x + x + sizeX) << 2, (sprite->y + y + sizeY) << 2,
                                G_TX_RENDERTILE, 0, 0, sprite->scaleX, sprite->scaleY);
        }
    }
}

// Sets place, size and function of a window. Returns its picture.
void *HuDbgWinSet(s16 winNo, s16 x, s16 y, s16 width, s32 height, s32 func) {
    s32 pad[2]; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    HuDbgWin *win;

    win = &HuDbgWinTbl[winNo];
    win->x = x;
    win->y = y;
    win->width = width;
    win->height = height;
    win->image = HuMemAllocTag(((s16) ((width + 1) & ~1) * (s16) height) >> 1, 0x7918);
    win->func = (void (*)(s16)) func;
    win->marginY = 3;
    win->marginX = 3;
    win->lineHeight = 9;
    sHuDbgWinClear(winNo);
    return win->image;
}

// Clears the picture of a window and draws the frame.
void sHuDbgWinClear(s16 winNo) {
    u8 *image = HuDbgWinTbl[winNo].image;
    s16 width = (HuDbgWinTbl[winNo].width + 1) & ~1;
    s16 height = HuDbgWinTbl[winNo].height;
    s16 size;
    s16 i;
    u8 edge;
    u8 *p;
    s32 pad[8]; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.

    size = width * height >> 1;
    for (i = 0; i < size; i++) {
        image[i] = 0;
    }
    size = width >> 1;
    for (i = 0; i < size; i++) {
        p = &image[i];
        *p = 0x77;
        p[(height - 1) * width >> 1] = 0x77;
    }
    size = height - 1;
    edge = 7;
    if (HuDbgWinTbl[winNo].width & 1) {
        edge = 0x70;
    }
    for (i = 1; i < size; i++) {
        p = &image[i * (width >> 1)];
        *p = 0x70;
        *(p + (width >> 1) - 1) = edge;
    }
}

// Draws the blinking bar on the selected field.
void sHuDbgWinCursorDraw(s16 winNo) {
    HuDbgWin *box = &HuDbgWinTbl[winNo];
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    if (box->fieldNo != -1 && box->fieldNo <= HuDbgFieldNum) {
        gDPPipeSync(gMainGfxPos++);
        gDPSetRenderMode(gMainGfxPos++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        if (HuDbgWinTbl[box->next].next != 0) {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, 0, 0, 0, 128);
        } else {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, 0, 0, 0, sHuDbgCursorBlinkTbl[HuDbgCursorTime++ & 0xF] + 64);
        }
        left = HuDbgFieldTbl[box->fieldNo].left + box->x;
        top = HuDbgFieldTbl[box->fieldNo].top + box->y;
        right = HuDbgFieldTbl[box->fieldNo].right + box->x;
        bottom = HuDbgFieldTbl[box->fieldNo].bottom + box->y;
        gDPLoadTLUT_pal16(gMainGfxPos++, 0, sHuDbgPal);
        gDPLoadTextureTile_4b(gMainGfxPos++, sHuDbgCursorTex, G_IM_FMT_CI, 3, 3, 0, 0, 2, 2, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 1, 1, G_TX_NOLOD, G_TX_NOLOD);
        gSPTextureRectangle(gMainGfxPos++, left << 2, top << 2, right << 2, bottom << 2, G_TX_RENDERTILE, 0, 0, box->scaleX, box->scaleY);
    }
}

// Writes text into the current window. A part in [[ ]] becomes a field that can be selected.
void sHuDbgPuts(u8 *str) {
    HuDbgWin *win = &HuDbgWinTbl[HuDbgWinNo];
    s16 length;
    s16 i;
    u8 inLink;
    u8 color;

    if (win->cursorY + 8 > win->height) {
        return;
    }
    inLink = 0;
    length = strlen(str);
    color = 7;
    for (i = 0; i < length; i++) {
        if (*str == 0) {
            break;
        }
        if (*str == '\n') {
            win->cursorX = win->marginX;
            win->cursorY += win->lineHeight;
            str++;
            if (win->cursorY + 8 > win->height) {
                return;
            }
        } else if (*str == '[' && str[1] == '[') {
            inLink = 1;
            HuDbgFieldTbl[HuDbgFieldNum].left = win->cursorX - 1;
            HuDbgFieldTbl[HuDbgFieldNum].top = win->cursorY - 1;
            str += 2;
            color = 6;
        } else if (*str == ']' && ((inLink != 0) & (str[1] == ']'))) {
            inLink = 0;
            HuDbgFieldTbl[HuDbgFieldNum].right = win->cursorX;
            HuDbgFieldTbl[HuDbgFieldNum].bottom = win->cursorY + win->lineHeight;
            HuDbgFieldNum++;
            str += 2;
            color = 7;
        } else {
            sHuDbgPutc(*str, HuDbgWinNo, win->cursorX, win->cursorY, color);
            win->cursorX += 8;
            if (win->cursorX > win->width - 9) {
                if (str[1] == '\n') {
                    str++;
                }
                if (str[1] != ']' || str[2] != ']') {
                    win->cursorX = win->marginX;
                    win->cursorY += win->lineHeight;
                    if (win->cursorY + 8 > win->height) {
                        return;
                    }
                }
            }
            str++;
        }
    }
}

// Draws one character of 8x8 dots into the picture of the current window.
void sHuDbgPutc(u8 c, s32 unused, s16 x, s16 y, u8 color) {
    HuDbgWin *win = &HuDbgWinTbl[HuDbgWinNo];
    u8 *glyph = &sHuDbgFont[c];
    s16 width = (win->width + 1) & ~1;
    u8 *line = (u8 *) win->image + x / 2 + ((y * width) >> 1);
    u8 *dst;
    s16 mask;
    u8 pixel;
    s16 i;
    s16 j;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    s32 pad[4];

    for (i = 0; i < 8; i++) {
        dst = line;
        mask = 0x80;
        for (j = 0; j < 4; j++) {
            pixel = (*glyph & mask) ? (color << 4) : 0;
            *dst = pixel;
            mask >>= 1;
            *dst |= (*glyph & mask) ? color : 0;
            dst++;
            mask >>= 1;
        }
        // NO-EFFECT-REVIEW: the do { } while (0) does nothing; the compiler gives other registers without it.
        do {
            glyph++;
        } while (0);
        line += width >> 1;
    }
}

s16 sHuDbgIntToStr(s8 *str, s32 value, s16 digits);
s16 sHuDbgHexToStr(u8 *str, u32 value, s16 digits);
s16 sHuDbgFloatToStr(char *str, f64 value, s16 intDigits, s16 fracDigits);
s16 sHuDbgBinToStr(s8 *str, s32 value, s16 digits);
char *strcpy(char *dst, const char *src);

// Writes formatted text into the current window: %d, %x, %f, %s and %b (binary), with one digit each for the width and the places after the point.
void HuDbgPrintf(char *format, ...) {
    va_list args;
    s16 length;
    s16 out;
    s16 i;
    s16 width;
    s16 fraction;
    char *str;
    s32 number;
    f64 real;

    length = strlen(format);
    va_start(args, format);
    i = 0;
    out = 0;
    for (; i < length; i++, format++) {
        if (*format == 0) {
            break;
        }
        if (*format == '%') {
            format++;
            width = ((u8) *format >= '0' && (u8) *format <= '9') ? *format++ - '0' : -1;
            fraction = ((u8) *format >= '0' && (u8) *format <= '9') ? *format++ - '0' : -1;
            switch (*format) {
                case '%':
                    HuDbgStrBuf[out++] = '%';
                    break;
                case 'd':
                    if (width == -1) {
                        width = 7;
                    }
                    number = va_arg(args, s32);
                    out += sHuDbgIntToStr(&HuDbgStrBuf[out], number, width);
                    break;
                case 'x':
                    if (width == -1) {
                        width = 8;
                    }
                    number = va_arg(args, s32);
                    out += sHuDbgHexToStr(&HuDbgStrBuf[out], number, width);
                    break;
                case 'f':
                    if (width == -1) {
                        width = 8;
                    }
                    if (fraction == -1) {
                        fraction = 2;
                    }
                    real = va_arg(args, f64);
                    out += sHuDbgFloatToStr((char *) &HuDbgStrBuf[out], real, width, fraction);
                    break;
                case 's':
                    str = va_arg(args, char *);
                    strcpy(&HuDbgStrBuf[out], str);
                    out += strlen(str);
                    break;
                case 'b':
                    number = va_arg(args, s32);
                    if (width == -1) {
                        width = 8;
                    }
                    if (fraction != -1) {
                        width = fraction + width * 10;
                    }
                    out += sHuDbgBinToStr((s8 *) &HuDbgStrBuf[out], number, width);
                    break;
                default:
                    HuDbgStrBuf[out++] = *format;
                    break;
            }
        } else {
            HuDbgStrBuf[out++] = *format;
        }
    }
    HuDbgStrBuf[out] = 0;
    sHuDbgPuts(HuDbgStrBuf);
}

// Decimal number with leading spaces. Returns the length.
s16 sHuDbgIntToStr(s8 *str, s32 value, s16 digits) {
    s16 negative;
    s32 unit;
    s16 length;
    s16 started;
    s16 digit;
    s16 i;

    if (value < 0) {
        negative = 1;
        value = -value;
    } else {
        negative = 0;
    }
    unit = 1;
    for (i = 0; i < digits - 1; i++) {
        unit *= 10;
    }
    started = 0;
    for (i = 0, length = 0; i < digits - 1; i++) {
        if (value >= unit) {
            digit = value / unit;
            if (!started && negative) {
                if (i != 0) {
                    str--;
                    length--;
                }
                *str++ = '-';
                length++;
            }
            *str++ = digit + '0';
            value -= digit * unit;
            started = 1;
        } else {
            if (started) {
                *str = '0';
            } else {
                *str = ' ';
            }
            str++;
        }
        unit /= 10;
        length++;
    }
    if (!started && negative) {
        if (digits > 1) {
            str--;
            *str++ = '-';
        }
    }
    *str = value + '0';
    return length + 1;
}

// Hexadecimal number with leading zeros. Returns the length.
s16 sHuDbgHexToStr(u8 *str, u32 value, s16 digits) {
    u32 rest;
    u16 i;
    u16 length;
    u32 digit;

    rest = 0;
    for (i = 0; i < digits; i++) {
        rest = rest << 4;
        rest |= 0xF;
    }
    rest &= value;
    for (length = 8; length >= 2; length--) {
        if (rest & 0xF0000000) {
            break;
        }
        rest <<= 4;
    }
    for (i = 0; i < digits - length; i++) {
        *str++ = '0';
    }
    for (i = 0; i < length; i++) {
        digit = rest >> 28;
        *str++ = (digit < 10) ? digit | 0x30 : digit + 0x37;
        rest <<= 4;
    }
    return digits;
}

// Number with places after the point. Returns the length.
s16 sHuDbgFloatToStr(char *str, f64 value, s16 intDigits, s16 fracDigits) {
    f64 scale;
    s16 negative;
    s16 started;
    s16 digit;
    s16 length;
    s16 i;

    if (value < 0.0) {
        negative = 1;
        value = -value;
    } else {
        negative = 0;
    }
    scale = 1.0;
    for (i = 0; i < intDigits - 1; i++) {
        scale *= 10.0;
    }
    started = 0;
    for (i = 0, length = 0; i < intDigits + fracDigits; i++) {
        if (scale <= value) {
            if (!started && negative) {
                if (i != 0) {
                    str--;
                    length--;
                }
                *str = '-';
                str++;
                length++;
            }
            digit = value / scale;
            *str = digit + '0';
            str++;
            value -= digit * scale;
            started = 1;
            length++;
        } else {
            if (started) {
                *str = '0';
            } else {
                *str = ' ';
            }
            str++;
            length++;
        }
        scale /= 10.0;
        if (i == intDigits - 1) {
            if (!started) {
                str--;
                length--;
                if (negative) {
                    if (i >= 2) {
                        str--;
                        length--;
                    }
                    *str = '-';
                    str++;
                    length++;
                }
                *str = '0';
                str++;
                length++;
            }
            *str = '.';
            str++;
            length++;
            if (value == 0.0) {
                *str = '0';
                length++;
                break;
            }
            started = 1;
        }
    }
    return length;
}

// Binary number. Returns the length.
s16 sHuDbgBinToStr(s8 *str, s32 value, s16 digits) {
    s16 i;

    for (i = 0; i < 32 - digits; i++) {
        value <<= 1;
    }
    for (i = 0; i < digits; i++) {
        *str++ = (value & 0x80000000) ? '1' : '0';
        value <<= 1;
    }
    return digits;
}

// Number of the field that the control pad moves to: the nearest one in this direction.
s16 HuDbgWinCursorMove(void) {
    u16 buttons;
    s16 current;
    s16 result;
    s16 direction;
    s16 x;
    s16 y;
    s16 i;
    s16 diff;
    s16 side;
    f32 best;
    f32 bestSide;
    f32 dist;

    if (HuDbgFieldNum == 0) {
        return 0;
    }
    current = HuDbgWinTbl[HuDbgWinNo].fieldNo;
    buttons = ContBtnRep;
    result = current;
    direction = -1;
    if (buttons & L_JPAD) {
        direction = 0;
    }
    if (buttons & R_JPAD) {
        direction = 2;
    }
    if (buttons & U_JPAD) {
        direction = 1;
    }
    if (buttons & D_JPAD) {
        direction = 3;
    }
    x = HuDbgFieldTbl[current].left;
    y = HuDbgFieldTbl[current].top;
    best = bestSide = 100000.0f;
    switch (direction) {
        case 0:
            for (i = 0; i < HuDbgFieldNum; i++) {
                if (i != current && HuDbgFieldTbl[i].top == y && HuDbgFieldTbl[i].left < x) {
                    dist = x - HuDbgFieldTbl[i].left;
                    if (dist < best) {
                        best = dist;
                        result = i;
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < HuDbgFieldNum; i++) {
                if (i != current && HuDbgFieldTbl[i].top < y) {
                    diff = y - HuDbgFieldTbl[i].top;
                    if (diff <= best) {
                        if (diff < best) {
                            bestSide = 100000.0f;
                        }
                        side = x - HuDbgFieldTbl[i].left;
                        side = side * side;
                        if (side < bestSide) {
                            best = diff;
                            bestSide = side;
                            result = i;
                        }
                    }
                }
            }
            break;
        case 2:
            for (i = 0; i < HuDbgFieldNum; i++) {
                if (i != current && HuDbgFieldTbl[i].top == y && HuDbgFieldTbl[i].left > x) {
                    dist = HuDbgFieldTbl[i].left - x;
                    if (dist < best) {
                        best = dist;
                        result = i;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i < HuDbgFieldNum; i++) {
                if (i != current && HuDbgFieldTbl[i].top > y) {
                    diff = HuDbgFieldTbl[i].top - y;
                    if (diff <= best) {
                        if (diff < best) {
                            bestSide = 100000.0f;
                        }
                        side = x - HuDbgFieldTbl[i].left;
                        side = side * side;
                        if (side < bestSide) {
                            best = diff;
                            bestSide = side;
                            result = i;
                        }
                    }
                }
            }
            break;
    }
    if (result != current) {
        HuDbgCursorTime = 0;
    }
    return result;
}
