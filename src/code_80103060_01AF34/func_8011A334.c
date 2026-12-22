#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
static __inline__ signed short signedIndex(signed short i) { return i; }
static __inline__ u16 __repair_inline(u16 a) { return a; }
typedef struct {
    u16 child[2];
} DecodeNode;

typedef struct {
    u16 unused;
    u16 sample;
} DecodeSample;

typedef struct {
    u8 pad[0xA0];
    DecodeSample samples[64];
    s32 count;
    u8 tail[0x14];
} DecodeSequence;

typedef struct {
    u8 pad[0xE];
    u16 extraBits;
    u8 pad10[0xC];
    DecodeSequence *sequences;
    DecodeNode *nodes;
} DecodeTable;

typedef struct {
    s32 unused0;
    s32 start;
    s32 count;
    s32 unusedC;
    DecodeTable *table;
} DecodeSegment;

u16 func_8011A160(u16 *, s32, s32, s32, s32);
extern u16 D_8002882A;
extern u16 D_8002882C;

s32 func_8011A334(DecodeSegment *segments, u16 *out, s16 length, u16 *advance, s32 stream)
{
  DecodeSequence *__repair_entry_sequence;
    u16 *__base_D_8002882A;
    s16 node;
    s16 segment;
    s16 written;
    DecodeTable *table;
    DecodeNode *nodes;
    u16 temp;
    u16 *sample_1;
    u16 *sample_2;
    node = 0;
    segment = 0;

    *advance = 0;
    table = segments[0].table;
    nodes = table->nodes;
    written = 0;
    if (length > 0) {
        u16 *remaining;
        u16 *buffer;
        remaining = &D_8002882C;
        __base_D_8002882A = &D_8002882A;
        buffer = __base_D_8002882A;
        do {
            temp = *remaining;
            if (temp != 0) {
                u16 token;
                s32 kind;
                s32 kind_b1;
                s16 nextNode;
                DecodeNode *entry;
                token = __repair_inline(*buffer);
                *remaining -= 1;
                kind = __repair_inline(token & 0x8000);
                *buffer = token << 1;
                if (kind) {
                    { nextNode = nodes[node].child[1]; }
                } else {
                    { { nextNode = nodes[node].child[0]; } }
                }
                entry = (DecodeNode *) (nextNode * 4 + (s32)nodes);
                if (entry->child[0] != 0x800) {
                    node = nextNode;
                    continue;
                }

                { { token = entry->child[1]; } }
                kind_b1 = token & 0xF00;
                node = 0;
                if (kind_b1 == 0 || kind_b1 == 0xF00) {
                    out[written] = token;
                    written++;
                } else if ((s16)token == 0x900) {
                    
                    s32 count;
                    token = *buffer;
                    if (!func_8011A160(buffer, table->extraBits, 1, 0, stream)) {
                        return -1;
                    }
                    sample_1 = (u16 *) (written * 2 + (s32) out); { }
                    written++;
                    count = D_8002882C;
                    token = token | (*buffer >> count);
                    *buffer <<= 16 - count;
                    *sample_1 = token;
                } else if (kind_b1 == 0xA00) {
                    s16 i;
                    DecodeSequence *sequence;
                    i = 0;
                    { { { sequence = (DecodeSequence *) ((token & 0xFF) * 440 + (s32)table->sequences); } } }
                    sample_2 = (u16 *) (written * 2 + (s32) out);
                    __repair_entry_sequence = sequence;
                    { if (__repair_entry_sequence->count > 0) {
                        loop_0: {
                            sample_2[i] = __repair_entry_sequence->samples[i].sample;
                            i++;
                        } if (i < __repair_entry_sequence->count) { goto loop_0; }
                    }
                    written += signedIndex(i); }
                } else if (kind_b1 == 0xB00) {
                    while (written < length) {
                      out[written++] = 0;
                  }
                    while (length >= segments[segment].start + segments[segment].count) {
                        (*advance)++;
                        segment++;
                    }
                    return length;
                }

                if (written >= segments[segment].start + segments[segment].count) {
                    (*advance)++;
                    segment++;
                    table = segments[segment].table;
                    nodes = table->nodes;
                }
            } else {
                if (!func_8011A160(__base_D_8002882A, 16, 1, 0, stream)) {
                    return -1;
                }
                *remaining += 16;
            }
        } while (written < length);
    }
    return written;
}


