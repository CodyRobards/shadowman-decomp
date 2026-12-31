/* Seek modes for stream_seek_to (the third argument): */
#define STREAM_SEEK_SET 0 /* position = offset */
#define STREAM_SEEK_CUR 1 /* position += offset */
#define STREAM_SEEK_END 2 /* length = position = offset */

/**
 * Move a chunked stream's read position (ChunkedStream.position, the word
 * at +4) according to whence, and always return 0. STREAM_SEEK_SET sets
 * the position to offset, STREAM_SEEK_CUR adds offset to it (negative
 * offsets step back, as seek_past_stream_magic does), and STREAM_SEEK_END
 * sets both the stream length (+8) and the position to offset, bounding
 * the stream there. An unrecognised whence leaves the stream untouched.
 * Callers use the first two modes to jump to an entry's absolute offset
 * in the archive or to step over bytes just read.
 */
s32 stream_seek_to(ChunkedStream *stream, s32 offset, s32 whence)
{
    switch (whence) {
    case STREAM_SEEK_SET:
        stream->position = offset;
        break;
    case STREAM_SEEK_CUR:
        stream->position += offset;
        break;
    case STREAM_SEEK_END:
        stream->length = offset;
        stream->position = offset;
        break;
    }
    return 0;
}
