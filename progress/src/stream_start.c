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

s32 stream_start(s32 *data, u32 clock, s32 *frames) {
    gStreamState.data = data;
    gStreamState.cursor = data;
    gStreamState.frames = *gStreamState.cursor++;
    gStreamState.samples = *gStreamState.cursor;
    gStreamState.rate = *gStreamState.cursor++;
    gStreamState.unk4 = *gStreamState.cursor++;
    gAudioDecodeInitFlag = 0;
    gMdctTablesReady = 0;
    gStreamBitsRemaining = 0;
    gHuffBitBuf = 0;
    gHuffBitCount = 0;
    *frames = gStreamState.frames;
    return (u64)((s64)gStreamState.samples * 256000000) / clock;
}
