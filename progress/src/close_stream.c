/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK mem_block_free(void *);                      /* extern */

/**
 * Close a chunked asset stream.
 *
 * If the stream owns its allocations (flags bit 1), free its four buffers
 * (unpack state, block buffer, unpack scratch and block table) and then
 * the stream itself. Otherwise just clear the flags so the stream is
 * left closed but still allocated. Always returns 0.
 */
s32 close_stream(ChunkedStream *stream) {
    if (stream->flags & 2) {
        mem_block_free((void *)stream->unpackState);
        mem_block_free(stream->blockBuffer);
        mem_block_free((void *)stream->unpackScratch);
        mem_block_free(stream->blockTable);
        mem_block_free(stream);
    } else {
        stream->flags = 0;
    }
    return 0;
}
