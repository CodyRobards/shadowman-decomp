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
    u16 *__base_D_8002882A;
    s16 node;
    s16 segment;
    s16 written;
    DecodeTable *table;
    DecodeNode *nodes;
    u16 temp;
    u16 *sample;
    segment = 0;
    node = 0;
    written = 0;

    *advance = 0;
    table = segments[0].table;
    nodes = table->nodes;
    if (length > 0) {
        u16 *remaining;
        u16 *buffer;
        remaining = &D_8002882C;
        __base_D_8002882A = &D_8002882A;
        buffer = __base_D_8002882A;
        do {
            temp = *remaining;
            if (temp != 0) {
                u16 bits;
                u16 token;
                s32 kind;
                bits = *buffer;
                *remaining -= 1;
                *buffer = bits << 1;
                if (bits & 0x8000) {
                    node = nodes[node].child[1];
                } else {
                    node = nodes[node].child[0];
                }
                if (nodes[node].child[0] != 0x800) {
                    continue;
                }

                token = nodes[node].child[1];
                kind = token & 0xF00;
                node = 0;
                if (kind == 0 || kind == 0xF00) {
                    out[written] = token;
                    written++;
                } else if ((s16)token == 0x900) {
                    
                    s32 count;
                    bits = *buffer;
                    if (!func_8011A160(buffer, table->extraBits, 1, 0, stream)) {
                        return -1;
                    }
                    sample = &out[written];
                    written++;
                    count = D_8002882C;
                    token = bits | (*buffer >> count);
                    *buffer <<= 16 - count;
                    *sample = token;
                } else if (kind == 0xA00) {
                    s16 i;
                    DecodeSequence *sequence;
                    i = 0;
                    do { do { sequence = &table->sequences[token & 0xFF]; } while (0); } while (0);
                    sample = &out[written];
                    if (sequence->count > 0) {
                        do {
                            sample[i] = sequence->samples[i].sample;
                            i++;
                        } while (i < sequence->count);
                    }
                    written += i;
                } else if (kind == 0xB00) {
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
