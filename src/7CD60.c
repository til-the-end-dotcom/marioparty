#include "common.h"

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
} BitStream;

typedef struct {
    u16 root;
    u16 array[2][512];
} Tree;

typedef struct unkStruct_D_800E6EC8 {
    u16* unk0;
    u16* unk4;
    u16* unk8;
} unkStruct_D_800E6EC8;


/* Globals*/
extern s32 sHvqReciprocalTable[];
extern u8 sHvqColorClampTable[];

extern s32 sHvqLumaBlockColumns;
extern s32 sHvqLumaBlockRows;
extern u8* sHvqPatternTable;
extern s32 sHvqPatternTableWidth;
extern s32 sHvqPatternTableHeight;

extern u8 sHvqPatternTableBuffer; // unk type
extern BitStream sHvqLumaModeStream;
extern BitStream sHvqChromaModeStream;
extern BitStream sHvqLumaModeRunStream;
extern BitStream sHvqChromaModeRunStream;
extern BitStream sHvqLumaMeanStream;
extern BitStream sHvqCbMeanStream;
extern BitStream sHvqCrMeanStream;
extern BitStream sHvqLumaAmplitudeStream;
extern BitStream sHvqCbAmplitudeStream;
extern BitStream sHvqCrAmplitudeStream;
extern BitStream sHvqLumaMeanRunStream;
extern BitStream sHvqCbMeanRunStream;
extern BitStream sHvqCrMeanRunStream;
extern u8* sHvqRawStreams[];
extern Tree sHvqMeanTree;
extern Tree sHvqModeTree;
extern Tree sHvqAmplitudeTree;
extern Tree sHvqRunTree;
extern s16 sHvqNextTreeNode;
extern s16 sHvqMeanDeltaMax;
extern s16 sHvqMeanDeltaMin;
extern u16* sHvqLumaBlocks;
extern u16* sHvqCbBlocks;
extern u16* sHvqCrBlocks;
extern u32 sHvqOutputStride;
extern s32 sHvqOutputTileRowStep;
extern s32 sHvqOutputBlockRowStep;
extern s32 sHvqLumaBlockColumns;
extern s32 sHvqLumaBlockRows;
extern s32 sHvqLumaBlockCount;
extern s32 sHvqChromaBlockColumns;
extern s32 sHvqChromaBlockRows;
extern s32 sHvqChromaBlockCount;
extern u8* sHvqPatternTable;
extern s32 sHvqPatternTableWidth;
extern s32 sHvqPatternTableHeight;
extern u8 sHvqPatternRowShift;

extern unkStruct_D_800E6EC8 sHvqLumaBlockState;
extern unkStruct_D_800E6EC8 sHvqSecondLumaRowBlockState;
extern unkStruct_D_800E6EC8 sHvqCbBlockState;
extern unkStruct_D_800E6EC8 sHvqCrBlockState;
/* Globals */


static inline u8 getBit(BitStream *buf)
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

static inline s16 getByte(BitStream *buf)
{
    return (getBit(buf) << 7) | (getBit(buf) << 6) | (getBit(buf) << 5) | (getBit(buf) << 4) | (getBit(buf) << 3) | (getBit(buf) << 2) | (getBit(buf) << 1) | getBit(buf);
}

u32 sHvqReadTree(BitStream* arg0, Tree* arg1)
{
    if (getBit(arg0)) {
        s32 pos = sHvqNextTreeNode++;
        // read the 0 side of the tree
        arg1->array[0][pos] = sHvqReadTree(arg0, arg1);
        // read the 1 side of the tree
        arg1->array[1][pos] = sHvqReadTree(arg0, arg1);

        return pos;
    }

    return getByte(arg0);
}

INCLUDE_ASM("asm/nonmatchings/7CD60", sHvqReadModes);

INCLUDE_ASM("asm/nonmatchings/7CD60", sHvqReadMean);

INCLUDE_ASM("asm/nonmatchings/7CD60", sHvqReadMeans);

/* NEST */
void sHvqPatternTableMake(u8* arg0) {
    s32 i, j;
    s32 hNestBlocks, hMirror, hEmpty;
    s32 vNestBlocks, vMirror, vEmpty;
    u8  *nest, *nest2;

    nest = sHvqPatternTable;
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
        u8* var_a1 = arg0;
        for (j = hNestBlocks; j > 0; j--) {
            *nest++ = *var_a1;
            var_a1++; var_a1++;
        }
        for (j = hMirror; j > 0; j--) {
            var_a1--; var_a1--;
            *nest++ = *var_a1;
        }
        for (j = hEmpty; j > 0; j--) {
            *nest++ = 0;
        }
        arg0 += sHvqLumaBlockColumns * 2;
    }

    nest2 = nest - sHvqPatternTableWidth;
    for (i = vMirror; i > 0; i--) {
        u8* var_a0_2 = nest2;
        for (j = sHvqPatternTableWidth; j > 0; j--) {    
            *nest++ = *var_a0_2++;
        }
        nest2 -= sHvqPatternTableWidth;
    }

    for (i = vEmpty; i > 0; i--) {
        for (j = sHvqPatternTableWidth; j > 0; j--) {
            *nest++ = 0;
        }
    }
    
}

INCLUDE_ASM("asm/nonmatchings/7CD60", sHvqDecodePattern);

INCLUDE_ASM("asm/nonmatchings/7CD60", sHvqExpandBlock);

INCLUDE_ASM("asm/nonmatchings/7CD60", sHvqBlockDecode);

/* color conversion */
extern u8  sHvqColorClampTable[];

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


static inline u16 getRGB(s16 y, s16 ruv, s16 guv, s16 buv) {
    return  (sHvqColorClampTable[(y + ruv) >> 6] << 8) | 
            (sHvqColorClampTable[(y + guv) >> 6] << 3) |  
            (sHvqColorClampTable[(y + buv) >> 6] >> 2);
}

void sHvqOutputTileFullChroma(u16* outbuf, u16* pixY, u16* pixU, u16* pixV) {
    s32 i;
    u16* pixY0, *pixY1, *pixY2;
    s16 y, u, v;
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

extern void sHvqDecodeRow(u16*);
INCLUDE_ASM("asm/nonmatchings/7CD60", sHvqDecodeRow);

/* What is this? */
void sHvqDecodeImage(u16* arg0) {
    s32 var_s2;
    u16* var_s3;

    sHvqLumaBlockState.unk0 = sHvqLumaBlockState.unk4 = sHvqLumaBlocks;
    sHvqLumaBlockState.unk8 = sHvqLumaBlocks + sHvqLumaBlockColumns;

    sHvqCbBlockState.unk0 = sHvqCbBlockState.unk4 = sHvqCbBlocks;
    sHvqCbBlockState.unk8 = sHvqCbBlocks + sHvqChromaBlockColumns;
    
    sHvqCrBlockState.unk0 = sHvqCrBlockState.unk4 = sHvqCrBlocks;
    sHvqCrBlockState.unk8 = sHvqCrBlocks + sHvqChromaBlockColumns;

    sHvqSecondLumaRowBlockState.unk0 = sHvqLumaBlocks;
    sHvqSecondLumaRowBlockState.unk4 = sHvqLumaBlocks + sHvqLumaBlockColumns;
    sHvqSecondLumaRowBlockState.unk8 = sHvqLumaBlocks + sHvqLumaBlockColumns + sHvqLumaBlockColumns;

    sHvqDecodeRow(arg0); // blocks width?
    arg0 += sHvqOutputTileRowStep;

    sHvqCbBlockState.unk0 = sHvqCbBlocks;
    sHvqCrBlockState.unk0 = sHvqCrBlocks;

    sHvqLumaBlockState.unk4 += sHvqLumaBlockColumns;
    sHvqLumaBlockState.unk8 += sHvqLumaBlockColumns;
    
    sHvqSecondLumaRowBlockState.unk0 += sHvqLumaBlockColumns;
    sHvqSecondLumaRowBlockState.unk4 += sHvqLumaBlockColumns;
    sHvqSecondLumaRowBlockState.unk8 += sHvqLumaBlockColumns;

    for (var_s2 = sHvqChromaBlockRows - 2;var_s2 > 0; var_s2--) {
        sHvqDecodeRow(arg0);
        arg0 += sHvqOutputTileRowStep;
        
        sHvqLumaBlockState.unk0 += sHvqLumaBlockColumns;
        sHvqLumaBlockState.unk4 += sHvqLumaBlockColumns;
        sHvqLumaBlockState.unk8 += sHvqLumaBlockColumns;
        
        sHvqSecondLumaRowBlockState.unk0 += sHvqLumaBlockColumns;
        sHvqSecondLumaRowBlockState.unk4 += sHvqLumaBlockColumns;
        sHvqSecondLumaRowBlockState.unk8 += sHvqLumaBlockColumns;
    }
    
    sHvqSecondLumaRowBlockState.unk8 = sHvqSecondLumaRowBlockState.unk4;
    sHvqCbBlockState.unk8 = sHvqCbBlockState.unk4;
    sHvqCrBlockState.unk8 = sHvqCrBlockState.unk4;
    sHvqDecodeRow(arg0);
}

/* DECODE */
extern u32 sHvqReadTree(BitStream*, Tree*);
extern void sHvqReadModes(); 
extern void sHvqReadMeans();

static inline void ReadHufStream(BitStream *buf, Tree *tree, u32 *src) {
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
static inline void ReadStream(BitStream *buf, u32 *src) {
    if(!(*src)) {
        buf->pos = NULL;
    } else {
        buf->pos = &src[1];
        buf->bit = 0;
        return;
    }
    buf->bit = 0;
}
static inline void GenQuantizeData(int step) {
    int i, alt_i;
    sHvqMeanDeltaMax = 0x7F << step;
    sHvqMeanDeltaMin = -0x80 << step;
    for(alt_i = i = 0; i < 256; i++, alt_i++) {
        sHvqAmplitudeTree.array[0][i] = (s8)alt_i << 3;
        sHvqMeanTree.array[0][i] = (s8)alt_i << step;
    }
}

//decodes HVQ2 image to RGB
void hvqMpsDecode1(void* code, u16* outbuf, u32 outbufWidth, u16* workbuf) {
    u16 blocks_h, blocks_w;
    u16 *dc_ptr, *scale_ptr;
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
static inline s32 calc_E7730val(s32 index){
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

void hvqMpsInit1() {
    s32 i;
    s32 var_v1;
    u8 var_v0;

    for (i = 0, var_v1 = -0x100; i < 0x300; i++, var_v1++) {
        sHvqColorClampTable[i] = calc_E7730val(var_v1);
    }

    sHvqReciprocalTable[0] = 0;
    for (i = 1; i < 0x200; i++) {
        sHvqReciprocalTable[i] = 0x1000 / i;
    }
}