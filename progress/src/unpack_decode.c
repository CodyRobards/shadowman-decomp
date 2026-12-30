/* Bitreader state for the unpack decompressor: bits still buffered in
 * bitBuffer (+0x10), the next input bytes at in (+4), and the output
 * cursor/end used by the caller. The buffer is refilled two bytes at a
 * time, little-endian, and consumed LSB-first. */
typedef struct { u8 bitsLeft; u8 pad[3]; u8 *in; u8 *out; u8 *end; u32 bitBuffer; } BitStream;
/* One Huffman table entry (0x10 bytes): code is the packed bit pattern
 * stored LSB-first, len its length in bits (0 = unused slot). The first
 * two words are scratch used while building the table. */
typedef struct { u32 pad0; u32 pad4; u32 code; u16 len; u16 padE; } HuffEntry;

static __inline__ u16 read_bits(u8 count, BitStream *stream)
{
    u16 value = 0;
    u16 bit = 1;

    while (count-- != 0) {
        if (stream->bitsLeft == 0) {
            u8 *bytes = stream->in;
            stream->bitBuffer = (bytes[3] << 24) + (bytes[2] << 16) + (bytes[1] << 8) + bytes[0];
            stream->bitsLeft = 0x10;
            stream->in += 2;
        }
        if (stream->bitBuffer & 1) {
            value |= bit;
        }
        bit <<= 1;
        stream->bitBuffer >>= 1;
        stream->bitsLeft--;
    }
    return value;
}

/**
 * Decode one symbol from the unpack bitstream using a Huffman table.
 * Scans the table for the first entry whose code matches the low len
 * bits peeked in the bit buffer, consumes those bits, and returns the
 * entry index for the first two symbols. Later symbols encode their
 * value as the index plus (index - 1) extra bits with an implicit
 * leading 1 (values 2..3, 4..7, ...). The caller uses this for literal
 * run lengths, match distances and match lengths.
 */
u16 unpack_decode(HuffEntry *table, BitStream *stream)
{
    HuffEntry *entry = table;
    u8 entryIndex = 0;

    while (entry->len == 0 || (stream->bitBuffer & ((1 << entry->len) - 1)) != entry->code) {
        entry++;
        entryIndex++;
    }
    read_bits(entry->len, stream);
    if (entryIndex < 2) {
        return entryIndex;
    }
    return read_bits(entryIndex - 1, stream) | (1 << (entryIndex - 1));
}
