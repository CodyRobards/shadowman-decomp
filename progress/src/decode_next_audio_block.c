typedef struct {
    s32 pad00[4];
    s32 blocksRemaining; /* +0x10 */
} AudioStreamState;
s32 decode_audio_block(AudioStreamState *);
s32 decode_audio_imdct(void *, AudioStreamState *);
extern u16 gAudioPcmSlotIndex;
extern AudioStreamState gStreamState;
extern u8 gAudioPcmSlots[];

/**
 * Decodes the next audio block from the stream into the PCM ring buffer and
 * returns the slot just written (0x200 bytes), or NULL when no blocks remain
 * in the stream. Each call Huffman-decodes one block (decode_audio_block),
 * advances the ring index gAudioPcmSlotIndex modulo the 6 slots in
 * gAudioPcmSlots, runs the IMDCT into that slot, and counts down the
 * stream's remaining blocks. Called by build_audio_load_commands, which
 * queues the returned slot for audio DMA.
 */
void *decode_next_audio_block(void) {
    AudioStreamState *streamState = &gStreamState;
    u16 *slotIndex;
    void *slotData;
    if (streamState->blocksRemaining == 0) {
        return NULL;
    }
    decode_audio_block(streamState);
    slotIndex = &gAudioPcmSlotIndex;
    *slotIndex = *slotIndex + 1;
    if ((u32)(*slotIndex & 0xFFFF) >= 6U) {
        *slotIndex = 0;
    }
    decode_audio_imdct(gAudioPcmSlots + (*slotIndex << 9), streamState);
    slotData = gAudioPcmSlots + (*slotIndex << 9);
    streamState->blocksRemaining = streamState->blocksRemaining - 1;
    return slotData;
}
