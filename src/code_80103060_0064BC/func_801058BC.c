#include "common.h"

typedef struct { u8 bits; u8 pad[3]; u8 *ptr; u8 *out; u8 *end; u32 buf; } BitStream;
typedef struct { u32 pad0; u32 pad4; u32 code; u16 len; u16 padE; } HuffEntry;

static __inline__ u16 readBits(u8 count, BitStream *s)
{
    u16 result = 0;
    u16 mask = 1;

    while (count-- != 0) {
        if (s->bits == 0) {
            u8 *p = s->ptr;
            s->buf = (p[3] << 24) + (p[2] << 16) + (p[1] << 8) + p[0];
            s->bits = 0x10;
            s->ptr += 2;
        }
        if (s->buf & 1) {
            result |= mask;
        }
        mask <<= 1;
        s->buf >>= 1;
        s->bits--;
    }
    return result;
}

u16 func_801058BC(HuffEntry *t, BitStream *s)
{
    HuffEntry *e = t;
    u8 i = 0;

    while (e->len == 0 || (s->buf & ((1 << e->len) - 1)) != e->code) {
        e++;
        i++;
    }
    readBits(e->len, s);
    if (i < 2) {
        return i;
    }
    return readBits(i - 1, s) | (1 << (i - 1));
}
