#include "common_local_source_30064771505.h"

typedef struct {
    u8 pad0[0x14];
    u16 *cursor;
} BitStream;
typedef struct {
    u16 child[2];
} HuffNode;
typedef struct {
    u8 pad0[0xA0];
    HuffNode samples[64];
    s32 count;
    u8 pad1A4[0x14];
} HuffRun;
typedef struct {
    u8 pad0[0xE];
    u16 bits;
    u8 pad10[0xC];
    HuffRun *runs;
    HuffNode *nodes;
} HuffTable;
typedef struct {
    s32 unk0;
    s32 start;
    s32 count;
    s32 unkC;
    HuffTable *table;
} Section;
s32 func_8011A160(s16 *out, u16 bits, u16 count, s16 isSigned, BitStream *stream);
extern u16 D_8002882A;
extern u16 D_8002882C;

static __inline__ s16 CopyRun(HuffRun *run, s16 *dst) {
    s16 i = 0;
    for (; i < run->count; i++) {
        dst[i] = run->samples[i].child[1];
    }
    return i;
}

s32 func_8011A334(Section *sections, s16 *out, s16 count, s16 *index, BitStream *stream) {
    s16 node = 0;
    s16 section = 0;
    s16 n = 0;
    u16 code;
    u16 bit;
    s16 next;
    HuffTable *table;
    HuffNode *nodes;
    HuffRun *run;

    *index = 0;
    table = sections->table;
    nodes = table->nodes;
    while (n < count) {
        if (D_8002882C != 0) {
        D_8002882C--;
        bit = D_8002882A & 0x8000;
        D_8002882A <<= 1;
        if (bit) {
            next = nodes[node].child[1];
        } else {
            next = nodes[node].child[0];
        }
        if (nodes[next].child[0] != 0x800) {
            node = next;
            continue;
        }
        code = nodes[next].child[1];
        node = 0;
        if ((code & 0xF00) == 0 || (code & 0xF00) == 0xF00) {
            out[n] = code;
            n++;
        } else if ((s16)code == 0x900) {
            code = D_8002882A;
            if ((u16)func_8011A160((s16 *)&D_8002882A, table->bits, 1, 0, stream) == 0) {
                return -1;
            }
            code |= D_8002882A >> D_8002882C;
            D_8002882A <<= 16 - D_8002882C;
            out[n] = code;
            n++;
        } else if ((code & 0xF00) == 0xA00) {
            n += CopyRun(run = (HuffRun *)((code & 0xFF) * sizeof(HuffRun) + (s32)table->runs), &out[n]);
        } else if ((code & 0xF00) == 0xB00) {
            while (n < count) {
                out[n++] = 0;
            }
            while (count >= sections[section].start + sections[section].count) {
                section++;
                (*index)++;
            }
            return count;
        }
        if (n >= sections[section].start + sections[section].count) {
            section++;
            (*index)++;
            table = sections[section].table;
            nodes = table->nodes;
        }
        } else {
            if ((u16)func_8011A160((s16 *)&D_8002882A, 16, 1, 0, stream) == 0) {
                return -1;
            }
            D_8002882C += 16;
        }
    }
    return n;
}
