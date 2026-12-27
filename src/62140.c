// Controller Pak files, reading from the cartridge, and the debug text layer.
// Mario Party 2: 7E850.c, rom.c, 7D1D0.c. Mario Party 3: rom.c, printfunc.c. The Controller Pak part is not used by the game.

// The prototype in functions.us.h does not fit the definition, but other files only match with it.
#define print8 print8_header
#include "common.h"
#include "PR/os.h"
#include "62140.h"
#undef print8

typedef struct HuDebugBox {
    u16 openF;
    s16 unk_02;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u32 color;
} HuDebugBox;

typedef struct HuDebugBorder {
/* 0x00 */ u8 r;
/* 0x01 */ u8 g;
/* 0x02 */ u8 b;
/* 0x03 */ s8 rSpeed;
/* 0x04 */ s8 gSpeed;
/* 0x05 */ s8 bSpeed;
/* 0x06 */ u8 rMax;
/* 0x07 */ u8 gMax;
/* 0x08 */ u8 bMax;
/* 0x09 */ u8 rMin;
/* 0x0A */ u8 gMin;
/* 0x0B */ u8 bMin;
} HuDebugBorder;


s32 RequestSIFunction(HuSiMessage * siMessg, HuSiFunc func, void * arg, s32 type);
s32 sHuPfsInitAll(void);

// Arguments of the Controller Pak functions, passed to the SI thread.
typedef struct HuPfsFreeArg {
    /* 0x00 */ s16 chan;
    /* 0x04 */ s32 maxFiles;
    /* 0x08 */ s32 usedFiles;
    /* 0x0C */ s32 freeBytes;
} HuPfsFreeArg; // sizeof 0x10

typedef struct HuPfsStateArg {
    /* 0x00 */ s16 chan;
    /* 0x04 */ s32 fileNo;
    /* 0x08 */ OSPfsState state;
} HuPfsStateArg; // sizeof 0x28

typedef struct HuPfsFindArg {
    /* 0x00 */ s16 chan;
    /* 0x02 */ u16 companyCode;
    /* 0x04 */ u32 gameCode;
    /* 0x08 */ u8 *gameName;
    /* 0x0C */ u8 *extName;
    /* 0x10 */ s32 fileNo;
} HuPfsFindArg; // sizeof 0x14

typedef struct HuPfsCreateArg {
    /* 0x00 */ s16 chan;
    /* 0x02 */ u16 companyCode;
    /* 0x04 */ u32 gameCode;
    /* 0x08 */ u8 *gameName;
    /* 0x0C */ u8 *extName;
    /* 0x10 */ s16 size;
    /* 0x14 */ s32 fileNo;
} HuPfsCreateArg; // sizeof 0x18

typedef struct HuPfsDeleteArg {
    /* 0x00 */ s16 chan;
    /* 0x04 */ s32 fileNo;
} HuPfsDeleteArg; // sizeof 8

typedef struct HuPfsWriteArg {
    /* 0x00 */ s16 chan;
    /* 0x04 */ s32 fileNo;
    /* 0x08 */ u16 size;
    /* 0x0C */ u8 *buf;
} HuPfsWriteArg; // sizeof 0x10

typedef struct HuPfsReadArg {
    /* 0x00 */ s16 chan;
    /* 0x04 */ s32 fileNo;
    /* 0x08 */ s16 size;
    /* 0x0C */ u8 *buf;
} HuPfsReadArg; // sizeof 0x10

#define PFS_BLOCK 0x100 // files are read and written in pieces of this size

void sHuPfsFreeGet(HuPfsFreeArg *arg);
s32 sHuPfsInit(s16 *chan);
s32 sHuPfsFileStateGet(HuPfsStateArg *arg);
s32 sHuPfsFileFind(HuPfsFindArg *arg);
s32 sHuPfsFileCreate(HuPfsCreateArg *arg);
void sHuPfsFileDelete(void *data);
void sHuPfsFileWrite(void *data);
s32 sHuPfsFileRead(HuPfsReadArg *arg);
void sHuPfsNameConvert(u8 *name, u8 *gameName, u8 *extName);

extern HuDebugBox pfWinData[];
extern u16 saftyFrameF;
extern HuDebugBorder saftyFrameColor;
extern u16 emppfwin;
extern OSPfs HuPfsData[];

#define MAX_STRINGS 512

typedef struct strline_data {
    /* 0x00 */ u16 color;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 empstrline_next;
    /* 0x08 */ u8 str[64];
} strline_data;

void pfClsScr(void);
extern u16 empstrline;
extern u16 strlinecnt;
extern strline_data strline[MAX_STRINGS];

void pfClrStrLine(s16 strNum);

s32 print8(u16 x, u16 y, char *src);

s32 HuStartDma(OSIoMesg * msg, u8 pri, s32 direction, u32 src, u8 *dest, u32 size, OSMesgQueue * retQueue);
extern OSPiHandle *dmaPiHandle;

#define PF_WIN_MAX 4

void pfInit(void);

#define RGBA32_A(color) ((color) & 0xFF)

#define FILL_COLOR_RGBA5551(r, g, b, a) ((GPACK_RGBA5551(r, g, b, a) << 16) | GPACK_RGBA5551(r, g, b, a))

#define RGBA32_R(color) ((color) >> 24)

#define RGBA32_G(color) (((color) >> 16) & 0xFF)

#define RGBA32_B(color) (((color) >> 8) & 0xFF)

Gfx *pfDrawFonts(Gfx *gfx);
extern u8 pfFontTex[];
extern u16 pfFontTlut[16][16];



extern void *HuRomPiMesgBuf;
extern OSMesgQueue HuRomPiMesgQ;

void sHuPfsStrConvert(u8 *src, u8 *dst, s32 length);

// Controller Pak character codes for the ASCII characters 0x20 to 0x5A.
u8 HuPfsAsciiTbl[] = {
     0xF, 0x34, 0x35, 0x36,    0,    0,    0, 0x37,    0,    0, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x3E,    0,    0, 0x3F,    0, 0x40,
    0x41, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
    0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33
};

// Controller Pak character codes for the half-width katakana 0xA1 to 0xDF.
u8 HuPfsKanaTbl[] = {
    0x42,    0,    0,    0,    0,    0, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4B, 0x4C, 0x4D, 0x4A,    0,
    0x50, 0x51, 0x53, 0x54, 0x55, 0x55, 0x56, 0x57, 0x59, 0x5A, 0x5B, 0x5C, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F,
    0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x4F, 0x43, 0x44
};

// Unused in the game: render settings for shaded triangles without a texture.
Gfx pfShadeGfx[] = {
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetRenderMode(G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsSPEndDisplayList()
};

Gfx *pfShadeGfxPtr = pfShadeGfx;
u16 pfFontColorCur = 65535;

// GOTO-REVIEW: two ranges share the code that writes the character.
// Converts text (ASCII and half-width katakana) to the character codes of the Controller Pak. A kana followed by a voicing mark becomes one character.
void sHuPfsStrConvert(u8 *src, u8 *dst, s32 length) {
    s32 c;
    s32 code;
    u8 next;

    while (length-- != 0) {
        c = *src++;
        if (length > 0) {
            next = *src;
            if (next == 0xDE) {
                if ((u8) c >= 0xB6 && (u8) c <= 0xC4) {
                    code = c + 0xC6;
                    goto voiced;
                }
                if ((u8) c >= 0xCA && (u8) c <= 0xCE) {
                    code = c + 0xC1;
                    goto voiced;
                }
            } else if (next == 0xDF) {
                if ((u8) c >= 0xCA && (u8) c <= 0xCE) {
                    code = c + 0xC6;
                voiced:
                    *dst++ = code;
                    length--;
                    src++;
                    continue;
                }
            }
        }
        if (c >= 0x20 && c <= 0x5A) {
            *dst = HuPfsAsciiTbl[(u8) c - 0x20];
        } else if ((u8) c >= 0xA1 && (u8) c <= 0xDF) {
            *dst = HuPfsKanaTbl[(u8) c - 0xA1];
        } else {
            *dst = 0;
        }
        dst++;
    }
}

// Splits a file name at the dot into the two name parts of a Controller Pak file.
void sHuPfsNameConvert(u8 *name, u8 *gameName, u8 *extName) {
    u8 *p;
    s16 n;

    bzero(gameName, PFS_FILE_NAME_LEN);
    bzero(extName, PFS_FILE_EXT_LEN);
    p = name;
    n = 0;
    while ((*p == 0 || *p == '.') == FALSE) {
        p++;
        n++;
    }
    sHuPfsStrConvert(name, gameName, n);
    if (*p != 0) {
        name = ++p;
        n = 0;
        while (*p != 0) {
            p++;
            n++;
        }
        sHuPfsStrConvert(name, extName, n);
    }
}

// SI thread part of HuPfsInitAll.
s32 sHuPfsInitAll(void) {
    s16 chan;

    for (chan = 0; chan < MAXCONTROLLERS; chan++) {
        sHuPfsInit(&chan);
    }
    return 0;
}

// Unused in the game: sets up the Controller Paks of all controllers.
void HuPfsInitAll() {
    HuSiMessage msg;

    RequestSIFunction(&msg, (void *)&sHuPfsInitAll, 0, SI_WAIT_BLOCK);
}

// SI thread part of HuPfsInit. Fails if there is no Controller Pak.
s32 sHuPfsInit(s16 *chan) {
    u8 pattern;
    s16 no;
    s32 ret;

    if (osPfsIsPlug(&siEventMesgQ, &pattern) != 0) {
        pattern = 0;
    }
    no = *chan;
    if ((pattern >> no) & 1) {
        ret = osPfsInitPak(&siEventMesgQ, &HuPfsData[no], no);
    } else {
        ret = PFS_ERR_NOPACK;
    }
    return ret;
}

// Unused in the game: sets up the Controller Pak of one controller.
void HuPfsInit(s16 chan) {
    HuSiMessage msg;

    RequestSIFunction(&msg, (void *)&sHuPfsInit, &chan, SI_WAIT_SLEEP);
}

// SI thread part of HuPfsRepair.
void sHuPfsRepair(s16 *chan) {
    osPfsRepairId(&HuPfsData[*chan]);
}

// Unused in the game: repairs the ID area of a Controller Pak.
void HuPfsRepair(s16 chan) {
    HuSiMessage msg;

    RequestSIFunction(&msg, (void *)sHuPfsRepair, &chan, SI_WAIT_SLEEP);
}

// SI thread part of HuPfsFreeGet.
void sHuPfsFreeGet(HuPfsFreeArg *arg) {
    arg->usedFiles = 0;
    arg->maxFiles = 0;
    if (osPfsNumFiles(&HuPfsData[arg->chan], &arg->maxFiles, &arg->usedFiles) == 0) {
        osPfsFreeBlocks(&HuPfsData[arg->chan], &arg->freeBytes);
    }
}

// Unused in the game: gets the number of files, how many are used, and the free space in bytes.
s32 HuPfsFreeGet(s16 chan, s32 *maxFiles, s32 *usedFiles, s32 *freeBytes) {
    HuSiMessage msg;
    HuPfsFreeArg arg;

    arg.chan = chan;
    RequestSIFunction(&msg, (void *)&sHuPfsFreeGet, &arg, SI_WAIT_SLEEP);
    *maxFiles = arg.maxFiles;
    *usedFiles = arg.usedFiles;
    *freeBytes = arg.freeBytes;
    return msg.ret;
}

// SI thread part of HuPfsFileStateGet.
s32 sHuPfsFileStateGet(HuPfsStateArg *arg) {
    return osPfsFileState(&HuPfsData[arg->chan], arg->fileNo, &arg->state);
}

// Unused in the game: gets size, codes and name of a file.
s32 HuPfsFileStateGet(s16 chan, s32 fileNo, void *state) {
    HuSiMessage msg;
    HuPfsStateArg arg;

    arg.chan = chan;
    arg.fileNo = fileNo;
    RequestSIFunction(&msg, (HuSiFunc)sHuPfsFileStateGet, &arg, SI_WAIT_SLEEP);
    bcopy(&arg.state, state, sizeof(OSPfsState));
    return msg.ret;
}

// SI thread part of HuPfsFileFind.
s32 sHuPfsFileFind(HuPfsFindArg *arg) {
    return osPfsFindFile(&HuPfsData[arg->chan], arg->companyCode, arg->gameCode, arg->gameName, arg->extName, &arg->fileNo);
}

// Unused in the game: looks for a file by its codes and its name.
s32 HuPfsFileFind(s16 chan, s16 companyCode, s32 gameCode, u8 *name, s32 *fileNo) {
    HuSiMessage msg;
    HuPfsFindArg arg;
    u8 gameName[PFS_FILE_NAME_LEN];
    u8 extName[PFS_FILE_EXT_LEN];

    sHuPfsNameConvert(name, gameName, extName);
    arg.chan = chan;
    arg.companyCode = companyCode;
    arg.gameCode = gameCode;
    arg.gameName = gameName;
    arg.extName = extName;
    RequestSIFunction(&msg, (HuSiFunc)sHuPfsFileFind, &arg, SI_WAIT_SLEEP);
    *fileNo = arg.fileNo;
    return msg.ret;
}

// SI thread part of HuPfsFileCreate. If the file exists already, its number is used.
s32 sHuPfsFileCreate(HuPfsCreateArg *arg) {
    HuPfsFindArg find;
    s32 result;

    result = osPfsAllocateFile(&HuPfsData[arg->chan], arg->companyCode, arg->gameCode, arg->gameName, arg->extName, arg->size, &arg->fileNo);
    if (result == PFS_ERR_EXIST) {
        find.chan = arg->chan;
        find.companyCode = arg->companyCode;
        find.gameCode = arg->gameCode;
        find.gameName = arg->gameName;
        find.extName = arg->extName;
        result = sHuPfsFileFind(&find);
        if (result == 0) {
            arg->fileNo = find.fileNo;
        }
    }
    return result;
}

// Unused in the game: creates a file and gets its number.
s32 HuPfsFileCreate(s16 chan, s16 companyCode, s32 gameCode, u8 *name, s32 size, s32 *fileNo) {
    HuSiMessage msg;
    HuPfsCreateArg arg;
    u8 gameName[PFS_FILE_NAME_LEN];
    u8 extName[PFS_FILE_EXT_LEN];

    sHuPfsNameConvert(name, gameName, extName);
    arg.chan = chan;
    arg.companyCode = companyCode;
    arg.gameCode = gameCode;
    arg.gameName = gameName;
    arg.extName = extName;
    arg.size = size;
    RequestSIFunction(&msg, (HuSiFunc)sHuPfsFileCreate, &arg, SI_WAIT_SLEEP);
    *fileNo = arg.fileNo;
    return msg.ret;
}

// SI thread part of HuPfsFileDelete.
void sHuPfsFileDelete(void *data) {
    HuPfsDeleteArg *arg = data;
    HuPfsStateArg file;

    file.chan = arg->chan;
    file.fileNo = arg->fileNo;
    if (sHuPfsFileStateGet(&file) == 0) {
        osPfsDeleteFile(&HuPfsData[arg->chan], file.state.company_code, file.state.game_code, (u8 *)file.state.game_name, (u8 *)file.state.ext_name);
    }
}

// Unused in the game: deletes a file by its number.
void HuPfsFileDelete(s16 chan, s32 fileNo) {
    HuSiMessage msg;
    HuPfsDeleteArg arg;

    arg.chan = chan;
    arg.fileNo = fileNo;
    RequestSIFunction(&msg, (HuSiFunc)sHuPfsFileDelete, &arg, SI_WAIT_SLEEP);
}

// SI thread part of HuPfsFileWrite.
void sHuPfsFileWrite(void *data) {
    HuPfsWriteArg *arg = data;
    s16 size = (arg->size + PFS_BLOCK - 1) & ~(PFS_BLOCK - 1);

    osPfsReadWriteFile(&HuPfsData[arg->chan], arg->fileNo, PFS_WRITE, 0, size, arg->buf);
}

// Unused in the game: writes a file. The size is rounded up to whole 0x100 byte blocks.
void HuPfsFileWrite(s16 chan, s32 fileNo, s16 size, u8 *buf) {
    HuSiMessage msg;
    HuPfsWriteArg arg;

    arg.chan = chan;
    arg.fileNo = fileNo;
    arg.size = size;
    arg.buf = buf;
    RequestSIFunction(&msg, (HuSiFunc)sHuPfsFileWrite, &arg, SI_WAIT_SLEEP);
}

// SI thread part of HuPfsFileRead.
s32 sHuPfsFileRead(HuPfsReadArg *arg) {
    s32 err;
    s16 offset;
    s32 pos;
    s32 size;
    OSPfs *pfs;

    for (offset = 0; offset < arg->size; offset += PFS_BLOCK) {
        pfs = &HuPfsData[arg->chan];
        pos = offset;
        err = osPfsReadWriteFile(pfs, arg->fileNo, PFS_READ, pos, PFS_BLOCK, HuPfsReadBuf);
        if (err != 0) {
            break;
        }
        size = arg->size - pos;
        if (size > PFS_BLOCK) {
            size = PFS_BLOCK;
        }
        bcopy(HuPfsReadBuf, arg->buf + offset, (s16)size);
    }
    return err;
}

// Unused in the game: reads a file block by block.
void HuPfsFileRead(s16 chan, s32 fileNo, s16 size, u8 *buf) {
    HuSiMessage msg;
    HuPfsReadArg arg;

    arg.chan = chan;
    arg.fileNo = fileNo;
    arg.size = size;
    arg.buf = buf;
    RequestSIFunction(&msg, (HuSiFunc)sHuPfsFileRead, &arg, SI_WAIT_SLEEP);
}

// Start the PI manager and get the cartridge handle.
void dmaInit(void) {
    osCreatePiManager(0x96, &HuRomPiMesgQ, &HuRomPiMesgBuf, 0x14);
    dmaPiHandle = osCartRomInit();
}

// Start one DMA transfer.
// Mario Party 3: dmaStart
s32 HuStartDma(OSIoMesg * msg, u8 pri, s32 direction, u32 src, u8 *dest, u32 size, OSMesgQueue * retQueue) {
    msg->hdr.pri = pri;
    msg->hdr.retQueue = retQueue;
    msg->dramAddr = dest;
    msg->devAddr = src;
    msg->size = size;
    return osEPiStartDma(dmaPiHandle, msg, direction);
}

// Reads from ROM into RAM and waits for it. Returns 0 if it worked.
s32 dmaRead(u8 *src, void *dest, s32 size) {
    OSMesgQueue retQueue;
    OSIoMesg msg;
    OSMesg retMsg;
    s32 result;

    osCreateMesgQueue(&retQueue, &retMsg, 1);
    osInvalDCache(dest, ((u32) (size + 0xF) >> 4) * 0x10);
    result = HuStartDma(&msg, 0, 0, (u32) src, dest, size, &retQueue);
    if (result == 0) {
        osRecvMesg(&retQueue, NULL, OS_MESG_BLOCK);
    }
    return result;
}

// Like dmaRead, for code: the instruction cache is invalidated too.
s32 HuRomDmaCodeRead(void *src, void *dest, s32 size) {
    OSMesgQueue retQueue;
    OSIoMesg msg;
    void *retMsg;
    s32 len;
    s32 result;

    osCreateMesgQueue(&retQueue, &retMsg, 1);
    len = ((u32) (size + 0xF) >> 4) * 0x10;
    osInvalICache(dest, len);
    osInvalDCache(dest, len);
    result = HuStartDma(&msg, 0, 0, (u32) src, dest, size, &retQueue);
    if (result == 0) {
        osRecvMesg(&retQueue, NULL, 1);
    }
    return result;
}

// Reset the debug text: clear all strings, window rectangles and settings.
void pfInit(void) {
    s32 i;

    fontcolor = 15;
    empstrline = 0;

    // null every string by setting the first byte to 0
    for (i = 0; i < MAX_STRINGS; i++) {
        strline[i].str[0] = '\0';
    }

    pfClsScr();

    emppfwin = 0;
    for (i = 0; i < PF_WIN_MAX; i++) {
        pfWinData[i].openF = 0;
    }
    saftyFrameF = 0;
}

// Remove all queued debug strings.
void pfClsScr(void) {
    s32 i;

    empstrline = 0;
    strlinecnt = 0;
    for (i = 0; i < MAX_STRINGS; i++) {
        strline[i].empstrline_next = i + 1;
        if (strline[i].str[0] != 0) {
            strline[i].str[0] = 0;
        }
    }
}

// Remove one string that print8 returned the number of.
// Mario Party 2: pfKill
void pfClrStrLine(s16 strNum) {

    if ((strline[strNum].str[0] != '\0') && (strlinecnt != 0)) {
        strlinecnt -= 1;
        strline[strNum].str[0] = '\0';
        strline[strNum].empstrline_next = empstrline;
        empstrline = strNum;
    }
}

// Puts a string into the list of debug text for this frame. Returns its number.
// Mario Party 2: DrawDebugText
s32 print8(u16 x, u16 y, char *src) {
    u8 *dst;
    strline_data *strLine;
    s16 prevStrIndex;

    strLine = &strline[empstrline];
    if (strlinecnt < MAX_STRINGS) {
        strlinecnt += 1;
        prevStrIndex = empstrline;
        empstrline = strLine->empstrline_next;
        strLine->color = fontcolor;
        strLine->x = x;
        strLine->y = y;
        dst = strLine->str;
        while (*(u8 *)src != '\0') {
            *dst++ = *(u8 *)src++;
        }
        *dst = '\0';
        return prevStrIndex;
    } else {
        return -1;
    }
}

// Open a debug box. Returns its number, or -1 if there are four already.
// Mario Party 2: pfWinOpen
s16 pfWinCreate(s32 left, s32 top, s32 right, s32 bottom, s32 color) {
    HuDebugBox* win;
    s32 i;

    if (emppfwin >= 4) {
        return -1;
    }

    for (i = 0; i < 4; i++) {
       if (pfWinData[i].openF == 0) {
            break;
        }
    }

    win = &pfWinData[i];
    win->openF = 1;
    win->left = left;
    win->top = top;
    win->right = right;
    win->bottom = bottom;
    win->color = color;
    emppfwin++;
    return i;
}

// Close one debug box.
void pfWinClose(s16 winNum) {
    if (emppfwin != 0) {
        pfWinData[winNum].openF = 0;
        emppfwin = emppfwin - 1;
    }
}

// Close all debug boxes.
void pfWinCloseAll(void) {
    s32 i;
    emppfwin = 0;

    for (i = 0; i < 4; i++) {
        pfWinData[i].openF = 0;
    }
}

// Show a border around the screen in a steady color.
// Mario Party 2: pfBorderOn
void saftyFrameSet(s8 r, s8 g, s8 b) {
    saftyFrameColor.r = r;
    saftyFrameColor.g = g;
    saftyFrameColor.b = b;
    saftyFrameColor.rSpeed = saftyFrameColor.gSpeed = saftyFrameColor.bSpeed = 0;
    saftyFrameF = 1;
}

// Make the border color pulse: speed, upper and lower limit for each of red, green and blue.
// Mario Party 2: pfBorderBlinkSet
void saftyFrameFlashSet(s8 rSpeed, s8 gSpeed, s8 bSpeed, s8 rMax, u8 gMax, u8 bMax, u8 rMin, u8 gMin, u8 bMin) {
    saftyFrameColor.rSpeed = rSpeed;
    saftyFrameColor.gSpeed = gSpeed;
    saftyFrameColor.bSpeed = bSpeed;
    saftyFrameColor.rMax = rMax;
    saftyFrameColor.gMax = gMax;
    saftyFrameColor.bMax = bMax;
    saftyFrameColor.rMin = rMin;
    saftyFrameColor.gMin = gMin;
    saftyFrameColor.bMin = bMin;
}

// Stop the border color pulsing.
// Mario Party 2: pfBorderBlinkOff
void saftyFrameFlashReset(void) { 
    saftyFrameColor.rSpeed = saftyFrameColor.gSpeed = saftyFrameColor.bSpeed = 0;
}

// Hide the border.
// Mario Party 2: pfBorderOff
void saftyFrameReset(void) {
    saftyFrameF = 0;
}

// Replace the text of an already printed string.
void pfStrReplace(s16 strNum, u8 *src) {
    u8 *dst;

    if ((u32)strline[strNum].str != 0) {
        dst = strline[strNum].str;
        while (*src != '\0') {
            *dst++ = *src++;
        }
        *dst = '\0';
    }
}

// Add the display list for the debug text layer: the window rectangles, the color-cycling frame and every queued string. Returns the new end of the list.
Gfx *pfDrawFonts(Gfx *gfx) {
    u16 count;
    s32 i;
    u16 pal;
    u16 color;
    u16 x;
    u16 y;
    u8 *str;
    u8 c;
    s8 speed;

    count = strlinecnt;

    if (emppfwin != 0) {
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 339);
        gDPPipeSync(gfx++);
        gDPSetTextureLOD(gfx++, G_TL_LOD);
        gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gDPSetTexturePersp(gfx++, G_TP_NONE);
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        for (i = 0; i < PF_WIN_MAX; i++) {
            if (pfWinData[i].openF != 0) {
                if (RGBA32_A(pfWinData[i].color) == 0xFF) {
                    gDPPipeSync(gfx++);
                    gDPSetCycleType(gfx++, G_CYC_FILL);
                    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
                    gDPSetFillColor(gfx++, FILL_COLOR_RGBA5551(RGBA32_R(pfWinData[i].color),
                                                               RGBA32_G(pfWinData[i].color),
                                                               RGBA32_B(pfWinData[i].color),
                                                               RGBA32_A(pfWinData[i].color)));
                } else {
                    gDPPipeSync(gfx++);
                    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
                    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
                    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
                    gDPSetPrimColor(gfx++, 0, 0, RGBA32_R(pfWinData[i].color),
                                    RGBA32_G(pfWinData[i].color), RGBA32_B(pfWinData[i].color),
                                    RGBA32_A(pfWinData[i].color));
                }
                gDPFillRectangle(gfx++, pfWinData[i].left, pfWinData[i].top,
                                 pfWinData[i].right, pfWinData[i].bottom);
            }
        }
    }

    if (saftyFrameF != 0) {
        if (saftyFrameColor.rSpeed != 0) {
            speed = saftyFrameColor.rSpeed;
            if (speed < 0) {
                if (saftyFrameColor.r + speed >= saftyFrameColor.rMin) {
                    saftyFrameColor.r += speed;
                } else {
                    saftyFrameColor.r = saftyFrameColor.rMin;
                    saftyFrameColor.rSpeed = -saftyFrameColor.rSpeed;
                }
            } else {
                if (saftyFrameColor.r + speed <= saftyFrameColor.rMax) {
                    saftyFrameColor.r += speed;
                } else {
                    saftyFrameColor.r = saftyFrameColor.rMax;
                    saftyFrameColor.rSpeed = -saftyFrameColor.rSpeed;
                }
            }
        }
        if (saftyFrameColor.gSpeed != 0) {
            speed = saftyFrameColor.gSpeed;
            if (speed < 0) {
                if (saftyFrameColor.g + speed >= saftyFrameColor.gMin) {
                    saftyFrameColor.g += speed;
                } else {
                    saftyFrameColor.g = saftyFrameColor.gMin;
                    saftyFrameColor.gSpeed = -saftyFrameColor.gSpeed;
                }
            } else {
                if (saftyFrameColor.g + speed <= saftyFrameColor.gMax) {
                    saftyFrameColor.g += speed;
                } else {
                    saftyFrameColor.g = saftyFrameColor.gMax;
                    saftyFrameColor.gSpeed = -saftyFrameColor.gSpeed;
                }
            }
        }
        if (saftyFrameColor.bSpeed != 0) {
            speed = saftyFrameColor.bSpeed;
            if (speed < 0) {
                if (saftyFrameColor.b + speed >= saftyFrameColor.bMin) {
                    saftyFrameColor.b += speed;
                } else {
                    saftyFrameColor.b = saftyFrameColor.bMin;
                    saftyFrameColor.bSpeed = -saftyFrameColor.bSpeed;
                }
            } else {
                if (saftyFrameColor.b + speed <= saftyFrameColor.bMax) {
                    saftyFrameColor.b += speed;
                } else {
                    saftyFrameColor.b = saftyFrameColor.bMax;
                    saftyFrameColor.bSpeed = -saftyFrameColor.bSpeed;
                }
            }
        }
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_FILL);
        gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
        gDPSetFillColor(gfx++, FILL_COLOR_RGBA5551(saftyFrameColor.r, saftyFrameColor.g,
                                                   saftyFrameColor.b, 1));
        gDPFillRectangle(gfx++, 24, 16, 296, 16);
        gDPFillRectangle(gfx++, 24, 224, 296, 224);
        gDPFillRectangle(gfx++, 24, 16, 24, 224);
        gDPFillRectangle(gfx++, 296, 16, 296, 224);
    }

    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 339);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_COPY);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetTextureLOD(gfx++, G_TL_LOD);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPSetBlendColor(gfx++, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPLoadTextureBlock_4b(gfx++, pfFontTex, G_IM_FMT_CI, 64, 64, pfFontColorCur,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                           G_TX_NOLOD, G_TX_NOLOD);
    gDPSetBlendColor(gfx++, 0, 0, 0, 1);
    for (pal = 0; pal < 16; pal++) {
        gDPLoadTLUT_pal16(gfx++, pal, pfFontTlut[pal]);
    }

    for (i = 0; i < MAX_STRINGS; i++) {
        if (strline[i].str[0] != '\0') {
            str = strline[i].str;
            color = strline[i].color;
            x = strline[i].x;
            y = strline[i].y;
            if (color != pfFontColorCur) {
                pfFontColorCur = color;
                gDPTileSync(gfx++);
                gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_4b, 4, 0, G_TX_RENDERTILE, color, 0, 0, 0, 0, 0, 0);
            }
            for (; *str != '\0'; str++) {
                if (*str >= ' ') {
                    c = *str - ' ';
                    gSPTextureRectangle(gfx++, x << 2, y << 2, (x + 7) << 2, (y + 7) << 2, G_TX_RENDERTILE,
                                        ((c % 8) * 8) << 5, ((c / 8) * 8) << 5, 4 << 10, 1 << 10);
                    x += 8;
                    if (x >= 320) {
                        x = 0;
                        y += 8;
                    }
                }
            }
            if (--count == 0) {
                break;
            }
        }
    }

    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
    gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
    gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    return gfx;
}
