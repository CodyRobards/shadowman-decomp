typedef struct { u32 w0; u32 w1; } AudioCmdWords;
typedef union { AudioCmdWords words; long long int force; } AudioCmd;
typedef struct {
  u8 pad_0[0x28];
  s32 *samplesLeft;
  u8 pad_2C[0xC];
  s32 samplesLeftInBlock;
} AudioLoadState;
extern u32 gAudioChunkAddr;
#define CUR gAudioChunkAddr
u32 decode_next_audio_block(void);
void invalidate_cache_range(u32, s32);

#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define aClear(pkt, d, c) { AudioCmd *_a = pkt; _a->words.w0 = SHL(2, 24, 8) | SHL(d, 0, 24); _a->words.w1 = (u32)(c); }
#define aSetBuf(pkt, i, c) { AudioCmd *_a = pkt; _a->words.w0 = SHL(8, 24, 8) | SHL(i, 0, 16); _a->words.w1 = SHL(c, 0, 16); }
#define aLoad(pkt, s) { AudioCmd *_a = pkt; _a->words.w0 = SHL(4, 24, 8); _a->words.w1 = (u32)(s); }
#define aMove(pkt, i, o, c) { AudioCmd *_a = pkt; _a->words.w0 = SHL(10, 24, 8) | SHL(i, 0, 24); _a->words.w1 = SHL(o, 16, 16) | SHL(c, 0, 16); }

/**
 * Appends RSP audio commands to copy `count` s16 samples of decoded audio
 * into DMEM starting at *dmemAddrPtr, in chunks limited by the samples left
 * in the current decoded block (0x100 samples). Fresh blocks are decoded on
 * demand (and the decoded slot cache-invalidated); a block address that is
 * not 8-aligned, or a DMEM offset that is not 8-aligned, is handled by
 * padding the buffer setup and emitting an aMove to shift the data down.
 * If there is nothing left to play, a single aClear of the target DMEM
 * region is emitted instead. Returns the command cursor past the last
 * command written to `cmds`.
 */
AudioCmd *build_audio_load_commands(AudioLoadState *arg0_in, s16 *dmemAddrPtr, s32 count, s32 unused, AudioCmd *cmds) {
    AudioCmd *cmd = cmds;
    s32 remaining = count;
    AudioLoadState *arg0 = arg0_in;
    s32 dmem = *dmemAddrPtr;
    s32 chunk;
    s32 len;
    s32 dramOff;
    s32 dmemPad;
    u32 *curPtr;

    if (*arg0->samplesLeft == 0) {
        aClear(cmd++, dmem, remaining << 1);
        return cmd;
    }
    while (remaining != 0) {
        curPtr = &gAudioChunkAddr;
        chunk = remaining;
        { { { if (arg0->samplesLeftInBlock == 0) {
            CUR = decode_next_audio_block();
            if (CUR == 0) {
                aClear(cmd++, dmem, remaining << 1);
                return cmd;
            }
            invalidate_cache_range(CUR, 0x200);
            arg0->samplesLeftInBlock = 0x100;
        } } } }
        if (arg0->samplesLeftInBlock < chunk) {
            chunk = arg0->samplesLeftInBlock;
        }
        dramOff = CUR & 7;
        len = (chunk << 1); len += dramOff;
        if (dmem & 7) {
            dmemPad = 8 - (dmem & 7);
        } else {
            dmemPad = 0;
        }
        aSetBuf(cmd++, dmem + dmemPad, len + 8 - (len & 7));
        aLoad(cmd++, (CUR & 0x1FFFFFFF) - dramOff);
        if (dramOff != 0 || dmemPad != 0) {
            aMove(cmd++, dmem + dramOff + dmemPad, dmem, chunk << 1);
        }
        remaining -= chunk;
        dmem += chunk << 1;
        *curPtr += chunk << 1;
        arg0->samplesLeftInBlock -= chunk;
    }
    return cmd;
}
