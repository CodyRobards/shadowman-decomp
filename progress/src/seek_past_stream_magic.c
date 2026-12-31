s32 stream_seek_to(s32, s32, s32);
s32 stream_at_end(s32);
s32 read_stream_bytes(s32 *, s32, s32, s32);

/**
 * Scan the stream one byte at a time for the given four-byte magic (e.g. WAVE or MARK in a wave bank):
 * read a word, return 0 if the stream ends first, step back 3 bytes and retry until the word matches.
 * On a match, leave the stream positioned just past the magic and return 1.
 */
s32 seek_past_stream_magic(s32 stream, s32 magic) {
    s32 word;

    while (1) {
        read_stream_bytes(&word, 4, 1, stream);
        if (stream_at_end(stream) != 0) {
            return 0;
        }
        stream_seek_to(stream, -3, 1);
        if (word == magic) {
            break;
        }
    }
    stream_seek_to(stream, 3, 1);
    return 1;
}

