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
    s16 node = 0;
    s16 segment = 0;
    s16 written = 0;
    DecodeTable *table;
    DecodeNode *nodes;

    *advance = 0;
    table = segments[0].table;
    nodes = table->nodes;
    if (length > 0) {
        u16 *remaining = &D_8002882C;
        u16 *buffer = &D_8002882A;
        do {
            if (*remaining != 0) {
                u16 bits = *buffer;
                u16 token;
                s32 kind;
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
                    out[written++] = token;
                } else if ((s16)token == 0x900) {
                    u16 prefix = *buffer;
                    s32 count;
                    u16 *sample;
                    if (!func_8011A160(buffer, table->extraBits, 1, 0, stream)) {
                        return -1;
                    }
                    sample = &out[written++];
                    count = D_8002882C;
                    token = prefix | (*buffer >> count);
                    *buffer <<= 16 - count;
                    *sample = token;
                } else if (kind == 0xA00) {
                    s16 i = 0;
                    DecodeSequence *sequence = &table->sequences[token & 0xFF];
                    u16 *samples = &out[written];
                    if (sequence->count > 0) {
                        do {
                            samples[i] = sequence->samples[i].sample;
                            i++;
                        } while (i < sequence->count);
                    }
                    written += i;
                } else if (kind == 0xB00) {
                    if (written < length) {
                        do {
                            out[written++] = 0;
                        } while (written < length);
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
                if (!func_8011A160(&D_8002882A, 16, 1, 0, stream)) {
                    return -1;
                }
                *remaining += 16;
            }
        } while (written < length);
    }
    return written;
}
