// Nintendo 64 library (libultra): _Litob.

#include "common.h"

#define FLAGS_MINUS 4
#define FLAGS_ZERO 16
#define BUFF_LEN 0x18

typedef struct lldiv_t {
    /* 0x00 */ long long quot;
    /* 0x08 */ long long rem;
} lldiv_t;

typedef struct {
    /* 0x0 */ union {
        /* 0x0 */ long long ll;
        /* 0x0 */ double ld;
    } v;
    /* 0x8 */ char *s;
    /* 0xC */ int n0;
    /* 0x10 */ int nz0;
    /* 0x14 */ int n1;
    /* 0x18 */ int nz1;
    /* 0x1C */ int n2;
    /* 0x20 */ int nz2;
    /* 0x24 */ int prec;
    /* 0x28 */ int width;
    /* 0x2C */ unsigned int nchar;
    /* 0x30 */ unsigned int flags;
    /* 0x34 */ char qual;
} _Pft;

lldiv_t lldiv(long long num, long long denom);
void *memcpy(void *s1, const void *s2, size_t n);
void _Litob(_Pft *args, char type);
void *memcpy(void *s1, const void *s2, size_t n);

// Digits for %x.
s8 printfDigitTbl[] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 0 };
// Digits for %X.
s8 printfDigitUpperTbl[] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 65, 66, 67, 68, 69, 70 };

// libultra: writes a whole number for printf.
void _Litob(_Pft *args, char type) {
    char buff[BUFF_LEN];
    const char *digs;
    int base;
    int i;
    unsigned long long ullval;

    digs = (type == 'X') ? printfDigitUpperTbl : printfDigitTbl;
    base = (type == 'o') ? 8 : ((type != 'x' && type != 'X') ? 10 : 16);
    i = BUFF_LEN;
    ullval = args->v.ll;

    if ((type == 'd' || type == 'i') && args->v.ll < 0) {
        ullval = -ullval;
    }

    if (ullval != 0 || args->prec != 0) {
        buff[--i] = digs[ullval % base];
    }

    args->v.ll = ullval / base;

    while (args->v.ll > 0 && i > 0) {
        lldiv_t qr = lldiv(args->v.ll, base);
        args->v.ll = qr.quot;
        buff[--i] = digs[qr.rem];
    }

    args->n1 = BUFF_LEN - i;
    memcpy(args->s, buff + i, args->n1);

    if (args->n1 < args->prec) {
        args->nz0 = args->prec - args->n1;
    }

    if (args->prec < 0 && (args->flags & (FLAGS_ZERO | FLAGS_MINUS)) == FLAGS_ZERO) {
        if ((i = args->width - args->n0 - args->nz0 - args->n1) > 0) {
            args->nz0 += i;
        }
    }
}
