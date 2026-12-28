// Unpacks the files of the data archive.
// Mario Party 2: 187C0.c.

#include "common.h"

extern u8 readBuffer[0x400];
extern u8 textBuffer[0x400];

typedef struct DecodeStruct {
/* 0x00 */ u16 chunk_len;
/* 0x02 */ s16 pad;
/* 0x04 */ u8 *src;
/* 0x08 */ u8 *dest;
/* 0x0C */ u32 len;
} DecodeStruct;

void HuDecodeLZ(DecodeStruct*);

#define DECODE_CHUNK_SIZE 1024

#define DECODE_FILL(decode)                                            \
    if ((decode)->chunk_len >= DECODE_CHUNK_SIZE) {                     \
        dmaRead((decode)->src, readBuffer, sizeof(readBuffer));        \
        (decode)->src += DECODE_CHUNK_SIZE;                            \
        (decode)->chunk_len = 0;                                        \
    }

void
    strlen(), guScale(), guRotate(), kmc_floor(), kmc_abs(), sqrt(),
    guRotateRPYF(), HuMathSignGet(), HuMathSignEpsGet(), HuMathSignNearGet(), HuMathZeroEpsCheck(),
    HuMathZeroCheck(), HuMathEqualEpsCheck(), HuMathEqualCheck(), HuVecSqLenXYZ(), HuVecLenXYZ(),
    HuVecDotXYZ(), HuVecNeg(), HuVecAddScaled(), HuVecBlend(), HuVecBlendV(),
    Vec3SqDistance(), HuVecDot3F(), HuVecSameCheck(), HuVecEqualEpsCheck(), HuVecEqualCheck(),
    HuVecNormalizeXYZ(), HuVecNormalize(), HuVecSqDistance(), HuMtxScaleVF(), HuMtxTransVF(),
    HuMtxIdentL(), HuMtxRotXF(), HuMtxRotXSCF(), HuMtxRotXSCL(), HuMtxRotYSCF(),
    HuMtxRotYSCL(), HuMtxRotZF(), HuMtxRotZSCF(), HuMtxRotZSCL(), HuMathPow(),
    HuMathPowF(), HuMtxL2F(), HuGuLookAtL(), HuGuLookAtReflectF(), HuGuLookAtReflectL(),
    HuGuLookAtHiliteF(), HuGuLookAtHiliteL(), HuGuLookAtVF(), HuGuLookAtVL(), HuGuLookAtReflectVF(),
    HuGuLookAtReflectVL(), HuGuLookAtHiliteVF(), HuGuLookAtHiliteVL(), HuGuOrthoF(), HuGuOrthoL(),
    HuGuFrustumF(), HuGuFrustumL(), HuGuPerspectiveF(), HuGuPerspectiveL(), HuGuOrthoVF(),
    HuGuOrthoVL(), HuGuFrustumVF(), HuGuFrustumVL(), HuGuPerspectiveVF(), HuGuPerspectiveVL(),
    HuMtxRotXYZL(), HuMtxRotXYZVF(), HuMtxRotXYZVL(), HuMtxRotXYZSCF(), HuMtxRotXYZSCL(),
    HuGuLookAtBasisVF(), HuGuLookAtReflectBasisVF(), HuMtxRotXCatF(), HuMtxRotXCatL(), HuMtxRotXCatSCF(),
    HuMtxRotXCatSCL(), HuMtxRotYCatF(), HuMtxRotYCatL(), HuMtxRotYCatSCF(), HuMtxRotYCatSCL(),
    HuMtxRotZCatF(), HuMtxRotZCatL(), HuMtxRotZCatSCF(), HuMtxRotZCatSCL(), HuMtxRotAxisL(),
    HuMtxRotAxisF(), HuMtxRotXL(), HuMtxRotYL(), HuMtxRotZL(), HuMtxRotAxisVL(),
    HuMtxRotAxisVF(), HuMtxRotAxisSCL(), HuMtxRotAxisSCF(), HuMtxScaleL(), HuMtxScaleVL(),
    HuMtxTransL(), HuMtxTransVL(), HuMtxPositionF(), HuMtxPositionVF(), HuMtxPositionL(),
    HuMtxPositionVL(), HuMtxPositionSCF(), HuMtxPositionSCL(), HuMtxAlignF(), HuMtxAlignL(),
    HuMtxAlignVF(), HuMtxAlignVL(), HuMtxCatTransF(), HuMtxCatTransL(), HuMtxCatScaleF(),
    HuMtxCatScaleL(), HuMtxCatF(), HuMtxCatL(), HuMtxCatAffineF(), HuMtxCatAffineL(),
    HuMtxCatRotF(), HuMtxCatRotL(), HuMtxCatMoveF(), HuMtxCatMoveL(), HuMtxMulXYZF(),
    HuMtxMulXYZL(), HuMtxMulVecF(), HuMtxMulVecL(), HuMtxMulVecPerspF(), HuMtxMulVecPerspL(),
    HuMtxMulVec4F(), HuMtxMulVec4L(), HuMtxMulVec4PerspF(), HuMtxMulVec4PerspL(), sind(),
    cosd(), sincosd(), sincosdf(), sindSeries(), sindfSeries(),
    cosdSeries(), cosdfSeries(), atan2d(), HuMathLog(), HuMathLogF(),
    HuMathExp(), HuMathExpF(), kmc_sqrt(), HuMathExpHalfLimitSet(), HuMathExpHalfLimitFSet(),
    HuMathEpsilonSet(), LeoDriveExist(), LeoCJCreateLeoManager(), LeoCACreateLeoManager(), LeoReset(),
    LeoResetClear(), LeoReadDiskID(), LeoReadWrite(), LeoBootGame(), LeoLBAToByte();

// nothing reads this list of functions
void (*mathFuncTbl[])() = {
    sprintf, strlen, guScale, guRotate, guScale, kmc_floor, kmc_abs, sqrt,
    guRotateRPYF, HuMathSignGet, HuMathSignEpsGet, HuMathSignNearGet, HuMathZeroEpsCheck, HuMathZeroCheck,
    HuMathEqualEpsCheck, HuMathEqualCheck, HuVecSqLenXYZ, HuVecLenXYZ, HuVecDotXYZ, HuVecCopyXYZ,
    HuVecCopy3F, HuVecNeg, HuVecAdd, HuVecSubtract, HuVecMulScalar, HuVecAddScaled,
    HuVecBlend, HuVecBlendV, Vec3SqDistance, HuVecGetLength3F, HuVecDistance, HuVecDot3F,
    HuVecCross, HuVecSameCheck, HuVecEqualEpsCheck, HuVecEqualCheck, HuVecNormalizeXYZ, HuVecNormalize,
    HuVecSqDistance, HuMtxScaleF, HuMtxScaleVF, HuMtxTransF, HuMtxTransVF, HuMtxIdentL,
    HuMtxIdentF, HuMtxRotXF, HuMtxRotXSCF, HuMtxRotXSCL, HuMtxRotYF, HuMtxRotYSCF,
    HuMtxRotYSCL, HuMtxRotZF, HuMtxRotZSCF, HuMtxRotZSCL, HuMathPow, HuMathPowF,
    HuMtxF2L, HuMtxL2F, HuGuLookAtF, HuGuLookAtL, HuGuLookAtReflectF, HuGuLookAtReflectL,
    HuGuLookAtHiliteF, HuGuLookAtHiliteL, HuGuLookAtVF, HuGuLookAtVL, HuGuLookAtReflectVF, HuGuLookAtReflectVL,
    HuGuLookAtHiliteVF, HuGuLookAtHiliteVL, HuGuOrthoF, HuGuOrthoL, HuGuFrustumF, HuGuFrustumL,
    HuGuPerspectiveF, HuGuPerspectiveL, HuGuOrthoVF, HuGuOrthoVL, HuGuFrustumVF, HuGuFrustumVL,
    HuGuPerspectiveVF, HuGuPerspectiveVL, HuMtxRotXYZF, HuMtxRotXYZL, HuMtxRotXYZVF, HuMtxRotXYZVL,
    HuMtxRotXYZSCF, HuMtxRotXYZSCL, HuGuLookAtBasisVF, HuGuLookAtReflectBasisVF, HuMtxRotXCatF, HuMtxRotXCatL,
    HuMtxRotXCatSCF, HuMtxRotXCatSCL, HuMtxRotYCatF, HuMtxRotYCatL, HuMtxRotYCatSCF, HuMtxRotYCatSCL,
    HuMtxRotZCatF, HuMtxRotZCatL, HuMtxRotZCatSCF, HuMtxRotZCatSCL, HuMtxRotAxisL, HuMtxRotAxisF,
    HuMtxRotXL, HuMtxRotYL, HuMtxRotZL, HuMtxRotAxisVL, HuMtxRotAxisVF, HuMtxRotAxisSCL,
    HuMtxRotAxisSCF, HuMtxScaleL, HuMtxScaleVL, HuMtxTransL, HuMtxTransVL, HuMtxPositionF,
    HuMtxPositionVF, HuMtxPositionL, HuMtxPositionVL, HuMtxPositionSCF, HuMtxPositionSCL, HuMtxAlignF,
    HuMtxAlignL, HuMtxAlignVF, HuMtxAlignVL, HuMtxCatTransF, HuMtxCatTransL, HuMtxCatScaleF,
    HuMtxCatScaleL, HuMtxCatF, HuMtxCatL, HuMtxCatAffineF, HuMtxCatAffineL, HuMtxCatRotF,
    HuMtxCatRotL, HuMtxCatMoveF, HuMtxCatMoveL, HuMtxMulXYZF, HuMtxMulXYZL, HuMtxMulVecF,
    HuMtxMulVecL, HuMtxMulVecPerspF, HuMtxMulVecPerspL, HuMtxMulVec4F, HuMtxMulVec4L, HuMtxMulVec4PerspF,
    HuMtxMulVec4PerspL, sind, sindf, cosd, cosdf, sincosd,
    sincosdf, sindSeries, sindfSeries, cosdSeries, cosdfSeries, atan2d,
    atan2df, HuMathLog, HuMathLogF, HuMathExp, HuMathExpF, kmc_sqrt,
    kmc_sqrtf, HuMathExpHalfLimitSet, HuMathExpHalfLimitFSet, HuMathEpsilonSet, osGetMemSize, LeoDriveExist,
    LeoCJCreateLeoManager, LeoCACreateLeoManager, LeoReset, LeoResetClear, LeoReadDiskID,
    LeoReadWrite, LeoBootGame, LeoLBAToByte
};

// Copies data that is not compressed.
void HuDecodeNone(DecodeStruct* decode) { //DecodeNone
    s32 copy_len;

    while(decode->len) {
        if(decode->len < 1024) {
            copy_len = (decode->len+1) & ~1;
            decode->len = 0;
        } else {
            copy_len = 1024;
            decode->len -= 1024;
        }
        
        dmaRead(decode->src, decode->dest, copy_len);
        decode->src += copy_len;
        decode->dest += copy_len;
    }
}

// Decompresses LZ data.
void HuDecodeLZ(DecodeStruct *decode) {
    u16 flag = 0;
    u16 windowPos = 958;
    s32 winTemp;
    s32 i;
    s32 byte1;
    s32 len;
    s32 copyVal;

    bzero(textBuffer, sizeof(textBuffer));

    while (decode->len) {
        flag = flag >> 1;
        if ((flag & 0x100) == 0) {
            DECODE_FILL(decode)
            byte1 = readBuffer[decode->chunk_len++];

            flag = 0xFF00 | (byte1 & 0xFF);
        }
        if ((flag & 0x1)) {
            u32 read_val;
            DECODE_FILL(decode)
            read_val = readBuffer[decode->chunk_len++];
            textBuffer[windowPos++] = *(decode->dest++) = read_val;
            windowPos &= 0x3FF;
            decode->len--;
        } else {
            DECODE_FILL(decode)
            byte1 = readBuffer[decode->chunk_len++];

            DECODE_FILL(decode)
            len = readBuffer[decode->chunk_len++];

            byte1 = byte1 | ((len & 0xC0) << 2);
            len = 3 + (len & 0x3F);

            for (i = 0; i < len; i++) {
                winTemp = windowPos++;
                *(decode->dest++) = (copyVal = textBuffer[(byte1 + i) & 0x3FF]);
                textBuffer[winTemp] = copyVal;
                windowPos &= 0x3FF;
            }
            decode->len -= i;
        }
    }
}

// Decompresses from ROM with the method given by decodeType.
// Mario Party 2: DecodeData
void DecodeFile(void* src, void* dest, s32 len, s32 decode_type) {
    DecodeStruct decode_struct;
    DecodeStruct* decode_ptr = &decode_struct;
    decode_struct.src = src;
    decode_struct.dest = dest;
    decode_struct.len = len;
    decode_struct.chunk_len = 1024;
    switch(decode_type) {
        case 0:
            HuDecodeNone(decode_ptr);
            break;

        case 1:
            HuDecodeLZ(decode_ptr);
            break;

        default:
            break;
    }
}
