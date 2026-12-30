typedef struct
{
  u32 opWord;
  u32 argWord;
} AudioFxCmd;
typedef struct
{
  u8 pad00[0x14];
  void *state;
  f32 ratio;
  s32 upitch;
  f32 delta;
  s32 firstBlock;
} FxResampler;
typedef struct
{
  u32 input;
  u32 output;
  s16 ffcoef;
  s16 fbcoef;
  s16 gain;
  f32 rsinc;
  f32 rsval;
  s32 rsdelta;
  f32 rsgain;
  void *lp;
  FxResampler *rs;
} FxDelay;
typedef struct
{
  u8 pad00[0x18];
  s16 *input;
} FxState;
AudioFxCmd *fx_load_buffer(FxState *, s16 *, s32, s32, AudioFxCmd *);
f32 compute_delay_resample_correction(FxDelay *, s32);
u32 get_dram_physical_address(void *);
inline static s32 inline_fn(f32 arg0)
{
  return (s32) arg0;
}

/**
 * Queues the audio-FX output buffer into the command list. With a
 * resampler attached it computes the fractional input position for
 * this block (ratio from the delay servo correction), backtracks the
 * read pointer to a 16-byte boundary, loads the samples, and emits
 * the resample command pair; without one it just loads the buffer.
 * Returns the updated command-list pointer.
 */
AudioFxCmd *fx_load_output_buffer(FxState *fx, FxDelay *delay, s32 outBuffer, s32 inCount, AudioFxCmd *cmds)
{
  s32 alignTrim;
  s32 delayLength;
  s16 *readPtr;
  f32 inputPos;
  f32 ratio;
  f32 correction;
  f32 unity;
  s32 outCount;
  AudioFxCmd *ptr = cmds;
  if (delay->rs)
  {
    delayLength = delay->output - delay->input;
    correction = compute_delay_resample_correction(delay, inCount);
    unity = *((f32 *) 0x1023AC);
    correction /= delayLength;
    correction = (s32) (correction * unity);
    correction = correction * (*((f32 *) 0x1023B0));
    ratio = (*((f32 *) 0x1023B4)) - correction;
    inputPos = delay->rs->delta + (ratio * ((f32) inCount));
    outCount = inline_fn(inputPos);
    delay->rs->delta = inputPos - ((f32) outCount);
    readPtr = &fx->input[-(delay->output - delay->rsdelta)];
    alignTrim = (((s32) readPtr) & 0x7) >> 1;
    ptr = fx_load_buffer(fx, readPtr - alignTrim, 0x280, outCount + alignTrim, ptr);
    do { {
      AudioFxCmd *a = ptr++;
      a->opWord = 0x08000000 | ((0x280 + (alignTrim << 1)) & 0xFFFF);
      a->argWord = (outBuffer << 16) | ((inCount << 1) & 0xFFFF);
    }
    {
      AudioFxCmd *a = ptr++;
      a->opWord = (0x05000000 | ((delay->rs->firstBlock & 0xFF) << 16)) | (inline_fn(ratio * unity) & 0xFFFF);
      a->argWord = get_dram_physical_address(delay->rs->state);
    }
    delay->rs->firstBlock = 0;
    delay->rsdelta += outCount - inCount; } while (0);
  }
  else
  {
    do { readPtr = &fx->input[-delay->output];
    ptr = fx_load_buffer(fx, readPtr, outBuffer, inCount, ptr); } while (0);
  }
  return ptr;
}
