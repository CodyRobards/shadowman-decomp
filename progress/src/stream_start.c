typedef struct {
    s32 frames;
    s32 unk4;
    s32 *data;
    s32 rate;
    s32 samples;
    s32 *cursor;
} StreamHeader;
extern StreamHeader gStreamState;
extern s16 gStreamBitsRemaining;
extern s16 gHuffBitBuf;
extern s16 gHuffBitCount;
extern s16 gAudioDecodeInitFlag;
extern s16 gMdctTablesReady;

/**
 * Start playing the audio stream at streamData. Stores the stream in the
 * global stream state (gStreamState) and walks a cursor over its header
 * words: word 0 is the frame count, word 1 is read into both the samples
 * and rate fields as the cursor passes it, and word 2 into unk4; the cursor
 * is left at word 3. Resets the decoder state (init flag, MDCT-ready flag,
 * bit reader and Huffman bit buffer/count) so the next decode rebuilds its
 * tables. Writes the frame count to *outFrameCount and returns
 * samples * 256000000 / clockRate (the stream length scaled by clockRate),
 * truncated to s32. Called by update_music when a music stream opens.
 */
s32 stream_start(s32 *streamData, u32 clockRate, s32 *outFrameCount) {
    gStreamState.data = streamData;
    gStreamState.cursor = streamData;
    gStreamState.frames = *gStreamState.cursor++;
    gStreamState.samples = *gStreamState.cursor;
    gStreamState.rate = *gStreamState.cursor++;
    gStreamState.unk4 = *gStreamState.cursor++;
    gAudioDecodeInitFlag = 0;
    gMdctTablesReady = 0;
    gStreamBitsRemaining = 0;
    gHuffBitBuf = 0;
    gHuffBitCount = 0;
    *outFrameCount = gStreamState.frames;
    return (u64)((s64)gStreamState.samples * 256000000) / clockRate;
}
