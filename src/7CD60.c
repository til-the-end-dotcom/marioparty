// Decoder for pictures in Nintendo's HVQ format (version 2): 4x4 blocks with a mean value, plus patterns taken from a table.
// Mario Party 2: 93A80.c, which reads a later version of the format.

#include "common.h"
#include "7CD60.h"

typedef struct {
    u8 file_version[16];
    u16 width;                    /* Width of image, in pixels */
    u16 height;                    /* Height of image, in pixels */
    u16 nest_start_x;            /* Nest origin, X */
    u16 nest_start_y;            /* Nest origin, Y */
    u32 unk_value;
    u8 y_shiftnum;                /* Nest step in vertical direction (number of shifts) */
    u8 quantize_step;            /* DC quantized step */
    u8 h_sampling_rate;            /* Horizontal sampling rate for color difference component */
    u8 v_sampling_rate;            /* Vertical sampling rate for color difference component */
    u32 basisnum_offset[2];        /* Base number section offset */
    u32 basnum_run_offset[2];    /* Base number run section offset */
    u32 dc_offset[3];            /* DC section offset */
    u32 dc_run_offset[3];        /* DC run section offset */
    u32 scale_offset[3];        /* Base scale section offset */
    u32 fix_offset[3];            /* Fixed length code section offset */
} HVQ2Header;

typedef struct {
    u32 bit;
    u32 value;
    u32 *pos;
} HvqBitStream;

typedef struct {
    u16 root;
    u16 array[2][512];
} HvqHuffmanTree;

typedef struct HvqBlock {
    /* 0x00 */ u8 mean; // average of the 16 samples
    /* 0x01 */ u8 mode; // 0: smooth, 1 to 7: number of patterns, 8: raw samples
} HvqBlock;

typedef struct HvqBlockState {
    /* 0x00 */ HvqBlock *above; // block above the current one
    /* 0x04 */ HvqBlock *next; // block to the right
    /* 0x08 */ HvqBlock *below; // block under the current one
    /* 0x0C */ HvqBlock right;
    /* 0x0E */ HvqBlock cur;
    /* 0x10 */ u8 leftMean; // mean of the block to the left
    /* 0x11 */ char pad_11[7];
} HvqBlockState; // size 0x18


/* Globals*/
extern u8 sHvqColorClampTable[];

extern s32 sHvqLumaBlockColumns;
extern s32 sHvqLumaBlockRows;
extern u8* sHvqPatternTable;
extern s32 sHvqPatternTableHeight;

extern u8 sHvqPatternTableBuffer;
extern HvqBitStream sHvqLumaModeStream;
extern HvqBitStream sHvqChromaModeStream;
extern HvqBitStream sHvqLumaModeRunStream;
extern HvqBitStream sHvqChromaModeRunStream;
extern HvqBitStream sHvqLumaMeanStream;
extern HvqBitStream sHvqCbMeanStream;
extern HvqBitStream sHvqCrMeanStream;
extern HvqBitStream sHvqLumaAmplitudeStream;
extern HvqBitStream sHvqCbAmplitudeStream;
extern HvqBitStream sHvqCrAmplitudeStream;
extern HvqBitStream sHvqLumaMeanRunStream;
extern HvqBitStream sHvqCbMeanRunStream;
extern HvqBitStream sHvqCrMeanRunStream;
extern u8* sHvqRawStreams[];
extern HvqHuffmanTree sHvqMeanTree;
extern HvqHuffmanTree sHvqModeTree;
extern HvqHuffmanTree sHvqAmplitudeTree;
extern HvqHuffmanTree sHvqRunTree;
extern s16 sHvqNextTreeNode;
extern HvqBlock *sHvqLumaBlocks;
extern HvqBlock *sHvqCbBlocks;
extern HvqBlock *sHvqCrBlocks;
extern u32 sHvqOutputStride;
extern s32 sHvqOutputTileRowStep;
extern s32 sHvqOutputBlockRowStep;

extern HvqBlockState sHvqLumaBlockState;
extern HvqBlockState sHvqSecondLumaRowBlockState;
extern HvqBlockState sHvqCbBlockState;
extern HvqBlockState sHvqCrBlockState;
/* Globals */

void sHvqDecodeRow(u16 *output);
extern u32 sHvqReadTree(HvqBitStream*, HvqHuffmanTree*);
void sHvqReadModes(void);
void sHvqReadMeans(void);
void sHvqDecodePattern(s16 *sample, s32 *amplitude, s32 plane);

// The next bit of a stream.
static inline u8 getBit(HvqBitStream *buf)
{
    u32 ret;
    if (buf->bit == 0)
    {
        buf->value = *buf->pos++;
        buf->bit = 1 << 31;
    }
    ret = (buf->value & buf->bit) != 0;
    buf->bit >>= 1;
    return ret;
}

// The next 8 bits of a stream.
static inline s16 getByte(HvqBitStream *buf)
{
    return (getBit(buf) << 7) | (getBit(buf) << 6) | (getBit(buf) << 5) | (getBit(buf) << 4) | (getBit(buf) << 3) | (getBit(buf) << 2) | (getBit(buf) << 1) | getBit(buf);
}

// Reads a Huffman tree from the stream recursively. Returns the root node or the leaf symbol.
u32 sHvqReadTree(HvqBitStream* stream, HvqHuffmanTree* tree)
{
    if (getBit(stream)) {
        s32 pos = sHvqNextTreeNode++;
        // read the 0 side of the tree
        tree->array[0][pos] = sHvqReadTree(stream, tree);
        // read the 1 side of the tree
        tree->array[1][pos] = sHvqReadTree(stream, tree);

        return pos;
    }

    return getByte(stream);
}

// Follows the bits of the stream down a Huffman tree to a symbol.
static inline s16 ReadHuff(HvqBitStream *buf, HvqHuffmanTree *tree) {
    s16 pos = tree->root;

    while (pos >= 256) {
        if (getBit(buf)) {
            pos = tree->array[1][pos];
        } else {
            pos = tree->array[0][pos];
        }
    }
    return pos;
}

// Reads a symbol as a byte.
static inline u8 ReadHuffByte(HvqBitStream *buf, HvqHuffmanTree *tree) {
    return ReadHuff(buf, tree);
}

// Reads a symbol and returns the value that the tree's table has for it.
static inline s16 ReadHuffValue(HvqBitStream *buf, HvqHuffmanTree *tree) {
    return tree->array[0][ReadHuff(buf, tree)];
}

// Reads the mode of every block. A 0 is followed by the number of further blocks with mode 0.
void sHvqReadModes(void) {
    s32 count;
    s32 run;
    u8 *luma;
    u8 *cb;
    u8 *cr;
    u8 value;
    u8 value2;

    luma = (u8 *) sHvqLumaBlocks;
    count = sHvqLumaBlockCount;
    while (count > 0) {
        value = ReadHuff(&sHvqLumaModeStream, &sHvqModeTree);
        if (value == 0) {
            value2 = ReadHuffByte(&sHvqLumaModeRunStream, &sHvqRunTree);
            run = value2 + 1;
            count -= run;
            for (run = value2; run != -1; run--) {
                luma[1] = 0;
                luma += 2;
            }
        } else {
            luma[1] = value;
            luma += 2;
            count--;
        }
    }
    cb = (u8 *) sHvqCbBlocks;
    cr = (u8 *) sHvqCrBlocks;
    count = sHvqChromaBlockCount;
    while (count > 0) {
        value2 = ReadHuffByte(&sHvqChromaModeStream, &sHvqModeTree);
        if (value2 == 0) {
            value2 = ReadHuffByte(&sHvqChromaModeRunStream, &sHvqRunTree);
            run = value2 + 1;
            count -= run;
            for (run = value2; run != -1; run--) {
                cr[1] = 0;
                cr += 2;
                cb[1] = 0;
                cb += 2;
            }
        } else {
            cb[1] = value2 & 0xF;
            cb += 2;
            cr[1] = value2 >> 4;
            cr += 2;
            count--;
        }
    }
}

// Reads the difference to the predicted mean of one block. Values at the ends of the range are added up. A 0 is followed by the number of further zeros.
s32 sHvqReadMean(u8 *run, HvqBitStream *meanStream, HvqBitStream *runStream) {
    s16 value;
    s16 sum;

    if (*run == 0) {
        value = sum = ReadHuffValue(meanStream, &sHvqMeanTree);
        if (value == 0) {
            *run = ReadHuff(runStream, &sHvqRunTree);
            return 0;
        }
        if (value == sHvqMeanDeltaMin || value == sHvqMeanDeltaMax) {
            do {
                value = ReadHuffValue(meanStream, &sHvqMeanTree);
                sum += value;
            } while (value <= sHvqMeanDeltaMin || value >= sHvqMeanDeltaMax);
        }
        return sum;
    }
    (*run)--;
    return 0;
}

// Reads the mean of every block. The first row builds on the block to the left, later rows on the average of the blocks to the left and above.
void sHvqReadMeans(void) {
    u8 state[3];
    s32 rows;
    u8 *lumaOut;
    u8 *lumaPrev;
    u8 *cbOut;
    u8 *cbPrev;
    u8 *crOut;
    u8 *crPrev;
    u8 luma;
    u8 cb;
    u8 cr;
    s32 count;

    lumaOut = (u8 *) sHvqLumaBlocks;
    cbOut = (u8 *) sHvqCbBlocks;
    crOut = (u8 *) sHvqCrBlocks;
    lumaPrev = lumaOut;
    cbPrev = cbOut;
    crPrev = crOut;
    state[0] = state[1] = state[2] = 0;
    luma = cb = cr = 0;
    for (count = sHvqChromaBlockColumns; count > 0; count--) {
        luma += sHvqReadMean(&state[0], &sHvqLumaMeanStream, &sHvqLumaMeanRunStream);
        *lumaOut = luma;
        lumaOut += 2;
        luma += sHvqReadMean(&state[0], &sHvqLumaMeanStream, &sHvqLumaMeanRunStream);
        *lumaOut = luma;
        lumaOut += 2;
        cb += sHvqReadMean(&state[1], &sHvqLumaMeanStream + 1, &sHvqLumaMeanRunStream + 1);
        *cbOut = cb;
        cbOut += 2;
        cr += sHvqReadMean(&state[2], &sHvqLumaMeanStream + 2, &sHvqLumaMeanRunStream + 2);
        *crOut = cr;
        crOut += 2;
    }
    luma = *lumaPrev;
    for (count = sHvqChromaBlockColumns; count > 0; count--) {
        u8 cur;
        u8 value;
        s32 next;
        s32 next2;
        s32 mean;

        cur = luma + sHvqReadMean(&state[0], &sHvqLumaMeanStream, &sHvqLumaMeanRunStream);
        lumaPrev += 2;
        next = *lumaPrev;
        *lumaOut = cur;
        lumaOut += 2;
        next += cur;
        mean = next >> 1;
        value = mean + sHvqReadMean(&state[0], &sHvqLumaMeanStream, &sHvqLumaMeanRunStream);
        lumaPrev += 2;
        next2 = *lumaPrev;
        *lumaOut = value;
        lumaOut += 2;
        next2 += value;
        luma = next2 >> 1;
    }
    for (rows = sHvqChromaBlockRows - 1; rows > 0; rows--) {
        luma = *lumaPrev;
        cb = *cbPrev;
        cr = *crPrev;
        for (count = sHvqChromaBlockColumns; count > 0; count--) {
            u8 cur;
            u8 value;
            s32 next;
            s32 next2;
            s32 mean;

            cur = luma + sHvqReadMean(&state[0], &sHvqLumaMeanStream, &sHvqLumaMeanRunStream);
            lumaPrev += 2;
            next = *lumaPrev;
            *lumaOut = cur;
            lumaOut += 2;
            next += cur;
            mean = next >> 1;
            value = mean + sHvqReadMean(&state[0], &sHvqLumaMeanStream, &sHvqLumaMeanRunStream);
            lumaPrev += 2;
            next2 = *lumaPrev;
            *lumaOut = value;
            lumaOut += 2;
            next2 += value;
            luma = next2 >> 1;
            cur = cb + sHvqReadMean(&state[1], &sHvqLumaMeanStream + 1, &sHvqLumaMeanRunStream + 1);
            cbPrev += 2;
            next2 = *cbPrev;
            *cbOut = cur;
            cbOut += 2;
            next2 += cur;
            cb = next2 >> 1;
            cur = cr + sHvqReadMean(&state[2], &sHvqLumaMeanStream + 2, &sHvqLumaMeanRunStream + 2);
            crPrev += 2;
            next2 = *crPrev;
            *crOut = cur;
            crOut += 2;
            next2 += cur;
            cr = next2 >> 1;
        }
        luma = *lumaPrev;
        for (count = sHvqChromaBlockColumns; count > 0; count--) {
            u8 cur;
            u8 value;
            s32 next;
            s32 next2;
            s32 mean;

            cur = luma + sHvqReadMean(&state[0], &sHvqLumaMeanStream, &sHvqLumaMeanRunStream);
            lumaPrev += 2;
            next = *lumaPrev;
            *lumaOut = cur;
            lumaOut += 2;
            next += cur;
            mean = next >> 1;
            value = mean + sHvqReadMean(&state[0], &sHvqLumaMeanStream, &sHvqLumaMeanRunStream);
            lumaPrev += 2;
            next2 = *lumaPrev;
            *lumaOut = value;
            lumaOut += 2;
            next2 += value;
            luma = next2 >> 1;
        }
    }
}

/* NEST */
// Builds the table that all patterns are taken from, out of the means of a part of the picture. Missing space is filled by mirroring, then with 0.
void sHvqPatternTableMake(u8* src) {
    s32 i, j;
    s32 hNestBlocks, hMirror, hEmpty;
    s32 vNestBlocks, vMirror, vEmpty;
    u8  *out, *lastRow;

    out = sHvqPatternTable;
    if (sHvqLumaBlockColumns < sHvqPatternTableWidth) {
        hNestBlocks = sHvqLumaBlockColumns;
        hMirror = sHvqPatternTableWidth - hNestBlocks;
        if (hNestBlocks < hMirror) {
            hMirror = hNestBlocks;
        }
        hEmpty = sHvqPatternTableWidth - (hNestBlocks + hMirror);
    } else {
        hNestBlocks = sHvqPatternTableWidth;
        hMirror = 0;
        hEmpty = 0;
    }

    vNestBlocks = sHvqLumaBlockRows;
    vMirror = sHvqPatternTableHeight - sHvqLumaBlockRows;
    if (sHvqLumaBlockRows < sHvqPatternTableHeight) {
        if (sHvqLumaBlockRows < vMirror) {
            vMirror = sHvqLumaBlockRows;
        }
        vEmpty = sHvqPatternTableHeight - (sHvqLumaBlockRows + vMirror);
    } else {
        vNestBlocks = sHvqPatternTableHeight;
        vMirror = 0;
        vEmpty = 0;
    }

    for (i = vNestBlocks; i > 0; i--) {
        u8* in = src;
        for (j = hNestBlocks; j > 0; j--) {
            *out++ = *in;
            in++; in++;
        }
        for (j = hMirror; j > 0; j--) {
            in--; in--;
            *out++ = *in;
        }
        for (j = hEmpty; j > 0; j--) {
            *out++ = 0;
        }
        src += sHvqLumaBlockColumns * 2;
    }

    lastRow = out - sHvqPatternTableWidth;
    for (i = vMirror; i > 0; i--) {
        u8* mirror = lastRow;
        for (j = sHvqPatternTableWidth; j > 0; j--) {    
            *out++ = *mirror++;
        }
        lastRow -= sHvqPatternTableWidth;
    }

    for (i = vEmpty; i > 0; i--) {
        for (j = sHvqPatternTableWidth; j > 0; j--) {
            *out++ = 0;
        }
    }
    
}

int abs(int value);

// Takes one 4x4 pattern from the table and centers it around 0. Also turns the amplitude into the scale of the pattern.
void sHvqDecodePattern(s16 *sample, s32 *amplitude, s32 plane) {
    u16 code;
    s32 xStep, yStep, rowStep;
    u8 *row, *entry;
    s32 sum;
    s32 maximum, magnitude;

    code = *(u16 *) sHvqRawStreams[plane];
    sHvqRawStreams[plane] += 2;
    xStep = (code & 1) + 1;
    yStep = ((code >> 1) & 1) + 1;
    if (sHvqPatternRowShift == 8) {
        row = sHvqPatternTable + (((code >> 2) & 0x3F) + ((code >> 8) & 0x1F) * sHvqPatternTableWidth);
    } else {
        row = sHvqPatternTable + (((code >> 2) & 0x1F) + ((code >> 7) & 0x3F) * sHvqPatternTableWidth);
    }
    rowStep = yStep * sHvqPatternTableWidth;
    sum = 0;
    entry = row;
    sum += sample[0] = *entry;
    entry += xStep;
    sum += sample[1] = *entry;
    entry += xStep;
    sum += sample[2] = *entry;
    entry += xStep;
    sum += sample[3] = *entry;
    entry += xStep;
    row += rowStep;
    entry = row;
    sum += sample[4] = *entry;
    entry += xStep;
    sum += sample[5] = *entry;
    entry += xStep;
    sum += sample[6] = *entry;
    entry += xStep;
    sum += sample[7] = *entry;
    entry += xStep;
    row += rowStep;
    entry = row;
    sum += sample[8] = *entry;
    entry += xStep;
    sum += sample[9] = *entry;
    entry += xStep;
    sum += sample[10] = *entry;
    entry += xStep;
    sum += sample[11] = *entry;
    entry += xStep;
    row += rowStep;
    entry = row;
    sum += sample[12] = *entry;
    entry += xStep;
    sum += sample[13] = *entry;
    entry += xStep;
    sum += sample[14] = *entry;
    entry += xStep;
    sum += sample[15] = *entry;
    entry += xStep;
    sum = (sum + 8) >> 4;
    *sample -= sum;
    magnitude = *sample++;
    maximum = abs(magnitude);
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample++;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *sample -= sum;
    magnitude = *sample;
    magnitude = abs(magnitude);
    if (maximum < magnitude) {
        maximum = magnitude;
    }
    *amplitude = sHvqReciprocalTable[maximum] * (*amplitude + (code >> 13));
}

// Decodes one 4x4 block: 16 raw samples for mode 8, or else the mean plus `count` scaled patterns.
void sHvqExpandBlock(u16 *dst, s32 count, s32 mean, s32 plane) {
    s16 pattern[16];
    s32 scale;
    u16 *out;
    s32 i;

    if (count == 8) {
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        *dst++ = *sHvqRawStreams[plane]++;
        return;
    }
    out = dst;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    *out++ = mean & 0xFF;
    for (i = 0; i < count; i++) {
        scale = ReadHuffValue(&(&sHvqLumaAmplitudeStream)[plane], &sHvqAmplitudeTree);
        sHvqDecodePattern(pattern, &scale, plane);
        out = dst;
        *out++ += (scale * pattern[0] + 0x200) >> 10;
        *out++ += (scale * pattern[1] + 0x200) >> 10;
        *out++ += (scale * pattern[2] + 0x200) >> 10;
        *out++ += (scale * pattern[3] + 0x200) >> 10;
        *out++ += (scale * pattern[4] + 0x200) >> 10;
        *out++ += (scale * pattern[5] + 0x200) >> 10;
        *out++ += (scale * pattern[6] + 0x200) >> 10;
        *out++ += (scale * pattern[7] + 0x200) >> 10;
        *out++ += (scale * pattern[8] + 0x200) >> 10;
        *out++ += (scale * pattern[9] + 0x200) >> 10;
        *out++ += (scale * pattern[10] + 0x200) >> 10;
        *out++ += (scale * pattern[11] + 0x200) >> 10;
        *out++ += (scale * pattern[12] + 0x200) >> 10;
        *out++ += (scale * pattern[13] + 0x200) >> 10;
        *out++ += (scale * pattern[14] + 0x200) >> 10;
        *out++ += (scale * pattern[15] + 0x200) >> 10;
    }
}

// Keeps the lowest byte.
static inline s32 MaskByte(s32 value) {
    value &= 0xFF;
    return value;
}

// Helpers that keep the values in the same order as the game.
static inline s32 EdgeSum(u8 a, u8 b, s32 c) {
    return a + b - c;
}

static inline s32 AboveLeftSum(u8 a, s32 b, s32 c) {
    return a + b - c;
}

static inline s32 BelowLeftSum(s32 a, u8 b, s32 c) {
    return a + b - c;
}

static inline s32 ToByte(u8 value) {
    return value;
}

// Decodes one block into 16 samples. Mode 0 blends the mean with the means of its neighbors.
void sHvqBlockDecode(void *dst, void *blockState, s32 plane) {
    s16 *output = dst;
    HvqBlockState *state = blockState;
    s32 mode = state->cur.mode;
    s32 mean = state->cur.mean;

    if (mode == 0) {
        s32 rightMean, aboveMean, belowMean;
        s32 right, above, below, left;
        s32 belowByte, rightByte;
        s32 value, base, scaled;
        s32 aboveBelow, leftRight, diagonalSum, diagonalDifference, twiceMean;
        s16 belowRightSum, aboveRightSum, aboveLeftSum, belowLeftSum;
        s16 p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14;

        rightMean = mean;
        if (state->right.mode == 0) {
            rightMean = state->right.mean;
        }
        aboveMean = mean;
        if (state->above->mode == 0) {
            aboveMean = state->above->mean;
        }
        belowMean = mean;
        if (state->below->mode == 0) {
            belowMean = state->below->mean;
        }
        // NO-EFFECT-REVIEW: the three means are bytes already, so the masks here and in the helpers above change nothing; the ROM has the instructions.
        belowMean &= 0xFF;
        below = belowMean;
        rightMean &= 0xFF;
        right = rightMean;
        belowByte = ToByte(below);
        rightByte = ToByte(right);
        value = MaskByte(mean);
        twiceMean = value << 1;
        scaled = value << 3;
        belowRightSum = belowByte + rightByte - twiceMean;
        base = scaled | 4;
        p5 = (base - belowRightSum) >> 3;
        aboveMean &= 0xFF;
        above = aboveMean;
        left = state->leftMean;
        aboveRightSum = EdgeSum(above, right, twiceMean);
        p9 = (base - aboveRightSum) >> 3;
        aboveBelow = above - below;
        leftRight = left - right;
        aboveLeftSum = AboveLeftSum(above, left, twiceMean);
        diagonalSum = aboveBelow + leftRight;
        p0 = (base + diagonalSum + aboveLeftSum) >> 3;
        p1 = (base + diagonalSum + (above - left)) >> 3;
        diagonalDifference = aboveBelow - leftRight;
        p2 = (base + diagonalDifference + (above - right)) >> 3;
        p3 = (base + diagonalDifference + aboveRightSum) >> 3;
        p4 = (base + diagonalSum - (above - left)) >> 3;
        belowLeftSum = BelowLeftSum(left, below, twiceMean);
        p6 = (base - belowLeftSum) >> 3;
        p7 = (base + diagonalDifference - (above - right)) >> 3;
        p8 = (base - diagonalDifference - (below - left)) >> 3;
        p10 = (base - aboveLeftSum) >> 3;
        p11 = (base - diagonalSum - (below - right)) >> 3;
        p12 = (base - diagonalDifference + belowLeftSum) >> 3;
        p13 = (base - diagonalDifference + (below - left)) >> 3;
        p14 = (base - diagonalSum + (below - right)) >> 3;
        output[0] = p0;
        output[1] = p1;
        output[2] = p2;
        output[3] = p3;
        output[4] = p4;
        output[5] = p5;
        output[6] = p6;
        output[7] = p7;
        output[8] = p8;
        output[9] = p9;
        output[10] = p10;
        output[11] = p11;
        output[12] = p12;
        output[13] = p13;
        output[14] = p14;
        output[15] = (base - diagonalSum + belowRightSum) >> 3;
        state->leftMean = mean;
    } else {
        sHvqExpandBlock(dst, mode, mean, plane);
        state->leftMean = state->right.mean;
    }
    state->above++;
    state->below++;
}

/* color conversion */

#define tempMacro(y, pixY1, outbuf) \
    do { \
        y = *pixY1++ << 6; \
        outbuf += sHvqOutputStride; \
    } while (0)

#define UV_BASE ((s32)(16384*(513.0/512.0))) // 0x4020
#define CONVERT(U,V,UPTR,VPTR,R,G,B)\
  V = *(VPTR) - 128;\
  R = 90 * v + UV_BASE;\
  U = *(UPTR) - 128;\
  G = -22 * U + -46 * V + UV_BASE;\
  B = 113 * U + UV_BASE;

// Turns brightness and color into one 16-bit pixel without alpha.
static inline u16 getRGB(s16 y, s16 ruv, s16 guv, s16 buv) {
    return  (sHvqColorClampTable[(y + ruv) >> 6] << 8) | 
            (sHvqColorClampTable[(y + guv) >> 6] << 3) |  
            (sHvqColorClampTable[(y + buv) >> 6] >> 2);
}

// Converts four brightness blocks and one block of each color difference to 8x8 pixels.
void sHvqOutputTileFullChroma(u16* outbuf, u16* pixY, u16* pixU, u16* pixV) {
    s32 i;
    u16 *pixY1, *pixY2;
    s16 u, v;
    s16 ruv1, guv1, buv1,
        ruv2, guv2, buv2,
        ruv3, guv3, buv3,
        ruv4, guv4, buv4;
        u16* curoutbuf = outbuf;

    pixY1 = pixY;
    pixY2 = pixY = pixY + 16;

    i = 4;
    while (i > 0) {
        curoutbuf = outbuf;
        CONVERT(u, v, pixU++, pixV++, ruv1, guv1, buv1);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv1, guv1, buv1);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv1, guv1, buv1);
        
        CONVERT(u, v, pixU++, pixV++, ruv2, guv2, buv2);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv2, guv2, buv2);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv2, guv2, buv2);

        CONVERT(u, v, pixU++, pixV++, ruv3, guv3, buv3);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv3, guv3, buv3);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv3, guv3, buv3);
        
        CONVERT(u, v, pixU++, pixV++, ruv4, guv4, buv4);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv4, guv4, buv4);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv4, guv4, buv4);

        outbuf += sHvqOutputStride;
        curoutbuf = outbuf;

        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv1, guv1, buv1);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv1, guv1, buv1);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv2, guv2, buv2);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv2, guv2, buv2);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv3, guv3, buv3);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv3, guv3, buv3);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv4, guv4, buv4);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv4, guv4, buv4);
        i-=2;
        outbuf += sHvqOutputStride;
    }

    pixY = pixY + 16;
    pixY1 = pixY;
    pixY2 = pixY + 16;

    i = 4;
    while (i > 0) {
        curoutbuf = outbuf;
        CONVERT(u, v, pixU++, pixV++, ruv1, guv1, buv1);

        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv1, guv1, buv1);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv1, guv1, buv1);

        CONVERT(u, v, pixU++, pixV++, ruv2, guv2, buv2);

        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv2, guv2, buv2);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv2, guv2, buv2);

        CONVERT(u, v, pixU++, pixV++, ruv3, guv3, buv3);

        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv3, guv3, buv3);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv3, guv3, buv3);

        CONVERT(u, v, pixU++, pixV++, ruv4, guv4, buv4);

        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv4, guv4, buv4);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv4, guv4, buv4);
        
        outbuf += sHvqOutputStride;
        curoutbuf = outbuf;

        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv1, guv1, buv1);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv1, guv1, buv1);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv2, guv2, buv2);
        *curoutbuf++ = getRGB(*pixY1++ << 6, ruv2, guv2, buv2);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv3, guv3, buv3);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv3, guv3, buv3);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv4, guv4, buv4);
        *curoutbuf++ = getRGB(*pixY2++ << 6, ruv4, guv4, buv4);
        
        i-=2;
        outbuf += sHvqOutputStride;
    }
}

// Decodes and converts one row of 8x8 tiles.
void sHvqDecodeRow(u16 *output) {
    u16 pixY[4][16];
    u16 pixU[16];
    u16 pixV[16];
    s32 i;

    sHvqLumaBlockState.right = *sHvqLumaBlockState.next;
    sHvqLumaBlockState.leftMean = sHvqLumaBlockState.right.mean;
    sHvqSecondLumaRowBlockState.right = *sHvqSecondLumaRowBlockState.next;
    sHvqSecondLumaRowBlockState.leftMean = sHvqSecondLumaRowBlockState.right.mean;
    sHvqCbBlockState.right = *sHvqCbBlockState.next;
    sHvqCbBlockState.leftMean = sHvqCbBlockState.right.mean;
    sHvqCrBlockState.right = *sHvqCrBlockState.next;
    sHvqCrBlockState.leftMean = sHvqCrBlockState.right.mean;
    i = sHvqChromaBlockColumns - 1;
    while (i > 0) {
        sHvqLumaBlockState.cur = sHvqLumaBlockState.right;
        sHvqLumaBlockState.right = *++sHvqLumaBlockState.next;
        sHvqBlockDecode(pixY[0], &sHvqLumaBlockState, 0);
        i--;
        sHvqLumaBlockState.cur = sHvqLumaBlockState.right;
        sHvqLumaBlockState.right = *++sHvqLumaBlockState.next;
        sHvqBlockDecode(pixY[1], &sHvqLumaBlockState, 0);
        sHvqSecondLumaRowBlockState.cur = sHvqSecondLumaRowBlockState.right;
        sHvqSecondLumaRowBlockState.right = *++sHvqSecondLumaRowBlockState.next;
        sHvqBlockDecode(pixY[2], &sHvqSecondLumaRowBlockState, 0);
        sHvqSecondLumaRowBlockState.cur = sHvqSecondLumaRowBlockState.right;
        sHvqSecondLumaRowBlockState.right = *++sHvqSecondLumaRowBlockState.next;
        sHvqBlockDecode(pixY[3], &sHvqSecondLumaRowBlockState, 0);
        sHvqCbBlockState.cur = sHvqCbBlockState.right;
        sHvqCbBlockState.right = *++sHvqCbBlockState.next;
        sHvqBlockDecode(pixU, &sHvqCbBlockState, 1);
        sHvqCrBlockState.cur = sHvqCrBlockState.right;
        sHvqCrBlockState.right = *++sHvqCrBlockState.next;
        sHvqBlockDecode(pixV, &sHvqCrBlockState, 2);
        sHvqOutputTileFullChroma(output, pixY[0], pixU, pixV);
        output += 8;
    }
    sHvqLumaBlockState.cur = sHvqLumaBlockState.right;
    sHvqLumaBlockState.right = *++sHvqLumaBlockState.next;
    sHvqBlockDecode(pixY[0], &sHvqLumaBlockState, 0);
    sHvqLumaBlockState.cur = sHvqLumaBlockState.right;
    sHvqLumaBlockState.next++;
    sHvqBlockDecode(pixY[1], &sHvqLumaBlockState, 0);
    sHvqSecondLumaRowBlockState.cur = sHvqSecondLumaRowBlockState.right;
    sHvqSecondLumaRowBlockState.right = *++sHvqSecondLumaRowBlockState.next;
    sHvqBlockDecode(pixY[2], &sHvqSecondLumaRowBlockState, 0);
    sHvqSecondLumaRowBlockState.cur = sHvqSecondLumaRowBlockState.right;
    sHvqSecondLumaRowBlockState.next++;
    sHvqBlockDecode(pixY[3], &sHvqSecondLumaRowBlockState, 0);
    sHvqCbBlockState.cur = sHvqCbBlockState.right;
    sHvqCbBlockState.next++;
    sHvqBlockDecode(pixU, &sHvqCbBlockState, 1);
    sHvqCrBlockState.cur = sHvqCrBlockState.right;
    sHvqCrBlockState.next++;
    sHvqBlockDecode(pixV, &sHvqCrBlockState, 2);
    sHvqOutputTileFullChroma(output, pixY[0], pixU, pixV);
}

/* What is this? */
// Decodes every row of tiles. The top and bottom rows use themselves as the missing neighbor.
void sHvqDecodeImage(u16* output) {
    s32 rows;

    sHvqLumaBlockState.above = sHvqLumaBlockState.next = sHvqLumaBlocks;
    sHvqLumaBlockState.below = sHvqLumaBlocks + sHvqLumaBlockColumns;

    sHvqCbBlockState.above = sHvqCbBlockState.next = sHvqCbBlocks;
    sHvqCbBlockState.below = sHvqCbBlocks + sHvqChromaBlockColumns;
    
    sHvqCrBlockState.above = sHvqCrBlockState.next = sHvqCrBlocks;
    sHvqCrBlockState.below = sHvqCrBlocks + sHvqChromaBlockColumns;

    sHvqSecondLumaRowBlockState.above = sHvqLumaBlocks;
    sHvqSecondLumaRowBlockState.next = sHvqLumaBlocks + sHvqLumaBlockColumns;
    sHvqSecondLumaRowBlockState.below = sHvqLumaBlocks + sHvqLumaBlockColumns + sHvqLumaBlockColumns;

    sHvqDecodeRow(output);
    output += sHvqOutputTileRowStep;

    sHvqCbBlockState.above = sHvqCbBlocks;
    sHvqCrBlockState.above = sHvqCrBlocks;

    sHvqLumaBlockState.next += sHvqLumaBlockColumns;
    sHvqLumaBlockState.below += sHvqLumaBlockColumns;
    
    sHvqSecondLumaRowBlockState.above += sHvqLumaBlockColumns;
    sHvqSecondLumaRowBlockState.next += sHvqLumaBlockColumns;
    sHvqSecondLumaRowBlockState.below += sHvqLumaBlockColumns;

    for (rows = sHvqChromaBlockRows - 2;rows > 0; rows--) {
        sHvqDecodeRow(output);
        output += sHvqOutputTileRowStep;
        
        sHvqLumaBlockState.above += sHvqLumaBlockColumns;
        sHvqLumaBlockState.next += sHvqLumaBlockColumns;
        sHvqLumaBlockState.below += sHvqLumaBlockColumns;
        
        sHvqSecondLumaRowBlockState.above += sHvqLumaBlockColumns;
        sHvqSecondLumaRowBlockState.next += sHvqLumaBlockColumns;
        sHvqSecondLumaRowBlockState.below += sHvqLumaBlockColumns;
    }
    
    sHvqSecondLumaRowBlockState.below = sHvqSecondLumaRowBlockState.next;
    sHvqCbBlockState.below = sHvqCbBlockState.next;
    sHvqCrBlockState.below = sHvqCrBlockState.next;
    sHvqDecodeRow(output);
}

/* DECODE */

// Starts a bit stream, or an empty one if its size is 0. Reads the Huffman tree at its start if a tree is given.
static inline void ReadHufStream(HvqBitStream *buf, HvqHuffmanTree *tree, u32 *src) {
    if(*src) {
        buf->pos = &src[1];
        buf->bit = 0;
        if(tree) {
            sHvqNextTreeNode = 256;
            tree->root = sHvqReadTree(buf, tree);
        }
    } else {
        buf->pos = NULL;
        buf->bit = 0;
    }
}
// Starts a bit stream that shares the tree of another one.
static inline void ReadStream(HvqBitStream *buf, u32 *src) {
    if(!(*src)) {
        buf->pos = NULL;
    } else {
        buf->pos = &src[1];
        buf->bit = 0;
        return;
    }
    buf->bit = 0;
}
// Fills the value tables of the amplitude and mean trees for the given step.
static inline void GenQuantizeData(int step) {
    int i, alt_i;
    sHvqMeanDeltaMax = 0x7F << step;
    sHvqMeanDeltaMin = -0x80 << step;
    for(alt_i = i = 0; i < 256; i++, alt_i++) {
        sHvqAmplitudeTree.array[0][i] = (s8)alt_i << 3;
        sHvqMeanTree.array[0][i] = (s8)alt_i << step;
    }
}

// Decodes a picture to 16-bit color. outbufWidth is the line width of outbuf in pixels; workbuf holds the modes and means.
void hvqMpsDecode1(void* code, u16* outbuf, u32 outbufWidth, u16* workbuf) {
    u16 blocks_h, blocks_w;
    HVQ2Header *header = code;
    blocks_w = header->width >> 2;
    blocks_h = header->height >> 2;
    sHvqOutputStride = outbufWidth;
    sHvqOutputTileRowStep = outbufWidth * 8;
    sHvqOutputBlockRowStep = outbufWidth * 4;
    sHvqLumaBlockColumns = blocks_w;
    sHvqLumaBlockRows = blocks_h;
    sHvqChromaBlockColumns = sHvqLumaBlockColumns >> 1;
    sHvqChromaBlockRows = sHvqLumaBlockRows >> 1;
    sHvqLumaBlockCount = sHvqLumaBlockColumns * sHvqLumaBlockRows;
    sHvqChromaBlockCount = sHvqChromaBlockColumns * sHvqChromaBlockRows;
    sHvqPatternRowShift = header->y_shiftnum;
    if (sHvqPatternRowShift == 8) {
        sHvqPatternTableWidth = 0x46;
        sHvqPatternTableHeight = 0x26;
    } else {
        sHvqPatternTableWidth = 0x26;
        sHvqPatternTableHeight = 0x46;
    }
    sHvqRawStreams[0] = code+header->fix_offset[0]+4;
    sHvqRawStreams[1] = code+header->fix_offset[1]+4;
    sHvqRawStreams[2] = code+header->fix_offset[2]+4;
    ReadHufStream(&sHvqLumaModeStream, &sHvqModeTree, code+header->basisnum_offset[0]);
    ReadStream(&sHvqChromaModeStream, code+header->basisnum_offset[1]);
    ReadHufStream(&sHvqLumaModeRunStream, &sHvqRunTree, code+header->basnum_run_offset[0]);
    ReadStream(&sHvqChromaModeRunStream, code+header->basnum_run_offset[1]);
    ReadStream(&sHvqLumaMeanRunStream, code+header->dc_run_offset[0]);
    ReadStream(&sHvqCbMeanRunStream, code+header->dc_run_offset[1]);
    ReadStream(&sHvqCrMeanRunStream, code+header->dc_run_offset[2]);
    ReadHufStream(&sHvqLumaAmplitudeStream, &sHvqAmplitudeTree, code+header->scale_offset[0]);
    ReadStream(&sHvqCbAmplitudeStream, code+header->scale_offset[1]);
    ReadStream(&sHvqCrAmplitudeStream, code+header->scale_offset[2]);
    ReadHufStream(&sHvqLumaMeanStream, &sHvqMeanTree, code+header->dc_offset[0]);
    ReadStream(&sHvqCbMeanStream, code+header->dc_offset[1]);
    ReadStream(&sHvqCrMeanStream, code+header->dc_offset[2]);
    GenQuantizeData(header->quantize_step);
    sHvqPatternTable = &sHvqPatternTableBuffer;
    sHvqLumaBlocks = workbuf;
    sHvqCbBlocks = sHvqLumaBlocks+sHvqLumaBlockCount;
    sHvqCrBlocks = sHvqCbBlocks+sHvqChromaBlockCount;
    sHvqReadModes();
    sHvqReadMeans();
    sHvqPatternTableMake((u8*) &sHvqLumaBlocks[header->nest_start_x + (header->nest_start_y * sHvqLumaBlockColumns)]);
    sHvqDecodeImage(outbuf);
}

/* hvqInit1 */
// Limits a color value to 0 to 255 and keeps its upper 5 bits.
static inline s32 hvqColorClamp(s32 index){
    if(index >= 0) {
        if(index >= 0x100) {
            return 0xF8;
        } else {
            return index & ~0x7;
        }
    } else {
        return 0;
    }
}

// Builds the tables for color values and division. Needed once before a picture is decoded.
void hvqMpsInit1() {
    s32 i;
    s32 value;

    for (i = 0, value = -0x100; i < 0x300; i++, value++) {
        sHvqColorClampTable[i] = hvqColorClamp(value);
    }

    sHvqReciprocalTable[0] = 0;
    for (i = 1; i < 0x200; i++) {
        sHvqReciprocalTable[i] = 0x1000 / i;
    }
}