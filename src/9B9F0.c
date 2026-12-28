// Nintendo 64 library (libultra): ldiv and lldiv.

#include "common.h"

typedef struct ldiv_t {
    /* 0x00 */ long quot;
    /* 0x04 */ long rem;
} ldiv_t;

typedef struct lldiv_t {
    /* 0x00 */ long long quot;
    /* 0x08 */ long long rem;
} lldiv_t;

ldiv_t ldiv(long num, long denom);
lldiv_t lldiv(long long num, long long denom);

ldiv_t ldiv(long num, long denom) {
    ldiv_t ret;

    ret.quot = num / denom;
    ret.rem = num - denom * ret.quot;
    if (ret.quot < 0 && ret.rem > 0) {
        ret.quot++;
        ret.rem -= denom;
    }
    return ret;
}

lldiv_t lldiv(long long num, long long denom) {
    lldiv_t ret;

    ret.quot = num / denom;
    ret.rem = num - denom * ret.quot;
    if (ret.quot < 0 && ret.rem > 0) {
        ret.quot++;
        ret.rem -= denom;
    }
    return ret;
}
