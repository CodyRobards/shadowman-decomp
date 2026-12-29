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
s32 read_stream_bits(s16 *out, u16 bits, u16 count, s16 isSigned, BitStream *stream);
extern u16 gHuffBitBuf;
extern u16 gHuffBitCount;

static __inline__ s16 CopyRun(HuffRun *run, s16 *dst) {
    s16 i = 0;
    for (; i < run->count; i++) {
        dst[i] = run->samples[i].child[1];
    }
    return i;
}

/**
 * Decodes `count` Huffman-coded values from `stream` into `out`, walking the current section's
 * table one bit at a time out of gHuffBitBuf and refilling that buffer 16 bits at a time through
 * read_stream_bits. A symbol either carries its value directly, names a stored run of repeated
 * samples (0xA00) or zero-fills the rest of the output (0xB00); as the output crosses a section's
 * end the decoder moves on to the next section's table and bumps *index, so the caller can resume
 * from the right section later.
 */
s32 decode_huffman_values(Section *sections, s16 *out, s16 count, s16 *index, BitStream *stream) {
    s16 node = 0;
    s16 section = 0;
    s16 written = 0;
    u16 code;
    u16 bit;
    s16 next;
    HuffTable *table;
    HuffNode *nodes;
    HuffRun *run;

    *index = 0;
    table = sections->table;
    nodes = table->nodes;
    while (written < count) {
        if (gHuffBitCount != 0) {
        gHuffBitCount--;
        bit = gHuffBitBuf & 0x8000;
        gHuffBitBuf <<= 1;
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
            out[written] = code;
            written++;
        } else if ((s16)code == 0x900) {
            code = gHuffBitBuf;
            if ((u16)read_stream_bits((s16 *)&gHuffBitBuf, table->bits, 1, 0, stream) == 0) {
                return -1;
            }
            code |= gHuffBitBuf >> gHuffBitCount;
            gHuffBitBuf <<= 16 - gHuffBitCount;
            out[written] = code;
            written++;
        } else if ((code & 0xF00) == 0xA00) {
            written += CopyRun(run = (HuffRun *)((code & 0xFF) * sizeof(HuffRun) + (unsigned long)table->runs), &out[written]);
        } else if ((code & 0xF00) == 0xB00) {
            while (written < count) {
                out[written++] = 0;
            }
            while (count >= sections[section].start + sections[section].count) {
                section++;
                (*index)++;
            }
            return count;
        }
        if (written >= sections[section].start + sections[section].count) {
            section++;
            (*index)++;
            table = sections[section].table;
            nodes = table->nodes;
        }
        } else {
            if ((u16)read_stream_bits((s16 *)&gHuffBitBuf, 16, 1, 0, stream) == 0) {
                return -1;
            }
            gHuffBitCount += 16;
        }
    }
    return written;
}
