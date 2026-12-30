s32 ensure_model_loaded(s16, s32);
extern char D_00200468[];
extern char gModelTable[];
/**
 * Returns the loaded model pointer for a model id and animation frame, or 0 when the model record has
 * no frames. The frame is converted to an index (frames at or past the ROM threshold constant are
 * rebased by subtracting it and tagged with the sign bit); the per-model s16 table at D_00200468 +
 * modelId*12 names the cached model index for that frame, which ensure_model_loaded loads into the
 * frame slot. The loaded model's word at +0x3C is stamped with flags 7 (6 for frame index 1, plus bit
 * 3 when the byte at gModelTable[frameIndex]+0xC is 1).
 */
s32 get_model(s32 modelId, f32 frame) {
    f32 frameThreshold;
    s32 frameCode;
    s32 frameIndex;
    s32 indexByteOffset;
    s32 *modelTable;
    s32 *modelRecord;
    s32 *model;
    s16 drawFlags;
    frameThreshold = *(f32 *)0x2158C0;
    if (!(frameThreshold <= frame)) {
        frameCode = (s32)frame;
    } else {
        frameCode = (s32)(frame - frameThreshold);
        frameCode |= 0x80000000;
    }
    modelTable = (s32 *)gModelTable;
    modelRecord = (s32 *)((char *)modelTable + (modelId << 4));
    if (modelRecord[1] > 0) {
        s32 encodedFrame = frameCode;
        s16 *frameModelIndices = *(s16 **)((char *)D_00200468 + modelId * 12);
        frameIndex = encodedFrame & 0xFFFF;
        indexByteOffset = frameIndex * (s32)sizeof(s16);
        ensure_model_loaded(frameModelIndices[frameIndex], modelRecord[0] + (frameIndex << 2));
        model = (s32 *)*(s32 *)(indexByteOffset * 2 + modelRecord[0]);
        if (model != NULL) {
            drawFlags = 7;
            if (frameIndex == 1) drawFlags = 6;
            if (((u8 *)modelTable)[frameIndex * 16 + 0xC] == 1) drawFlags |= 8;
            *(s16 *)((char *)model + 0x3C) = drawFlags;
        }
        return ((s32 *)*(s32 *)((char *)gModelTable + modelId * 16))[encodedFrame & 0xFFFF];
    }
    return 0;
}
