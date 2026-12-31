/**
 * Returns the current read position of a chunked asset stream (the
 * ChunkedStream position word at +4, in uncompressed bytes). The level,
 * texture, model and sound loaders save it before reading ahead and
 * seek back to position - 4 (after a length word) once the entry is read.
 */
s32 stream_get_saved_pos(ChunkedStream *stream) {
    return stream->position;
}
