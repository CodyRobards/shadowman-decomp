#define SHL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define aSetBuf(pkt, i, o, c) { Cmd_801198C4 *_a = (pkt); _a->w0 = SHL(8, 24, 8) | SHL(i, 0, 16); _a->w1 = SHL(o, 16, 16) | SHL(c, 0, 16); }
#define aLoadBuf(pkt, s) { Cmd_801198C4 *_a = (pkt); _a->w0 = SHL(4, 24, 8); _a->w1 = (u32)(s); }
#define aMove(pkt, i, o, c) { Cmd_801198C4 *_a = (pkt); _a->w0 = SHL(10, 24, 8) | SHL(i, 0, 24); _a->w1 = SHL(o, 16, 16) | SHL(c, 0, 16); }
#define aClear(pkt, d, c) { Cmd_801198C4 *_a = (pkt); _a->w0 = SHL(2, 24, 8) | SHL(d, 0, 24); _a->w1 = (u32)(c); }
typedef s32 (*DmaProc_801198C4)(s32 addr, s32 len, void *state);
typedef struct { s32 base; s32 len; } Table_801198C4;
typedef struct { u32 w0; u32 w1; } Cmd_801198C4;
typedef struct { u8 pad00[0x1C]; u32 loopStart; u32 loopEnd; s32 loopCount; Table_801198C4 *table; s32 unk2C; DmaProc_801198C4 dma; void *dmaState; s32 sample; u8 pad3C[8]; s32 memin; } Filter_801198C4;
/**
 * ADPCM audio filter pull: queues audio-microcode SetBuf/LoadBuf (and Move/Clear when alignment or
 * end-of-buffer requires) commands to DMA a chunk of the filtered sample into DMEM, wrapping to the
 * loop start and decrementing the loop count when the requested count runs past the loop end,
 * otherwise zero-clearing any tail past the sample table end. Returns the next free command pointer.
 */
Cmd_801198C4 *adpcm_pull_samples(void *filter, s16 *outp, s32 count, s32 sampleOffset, Cmd_801198C4 *p)
{
  Cmd_801198C4 *ptr = p;
  Filter_801198C4 *f = filter;
  s32 chunkBytes;
  s32 dramAddr;
  s32 dramAlignOff;
  s32 dmemAlignOff;
  s32 overflowBytes;
  s32 tailStart;
  s32 samplesThisChunk;
  s32 outOffset;
  if (count == 0) { return ptr; }
  if ((f->loopEnd < ((u32) (count + f->sample))) && (f->loopCount != 0))
  {
    samplesThisChunk = f->loopEnd - f->sample;
    if (samplesThisChunk > 0)
    {
      chunkBytes = samplesThisChunk << 1;
      dramAddr = f->dma(f->memin, chunkBytes, f->dmaState);
      dramAlignOff = dramAddr & 7;
      chunkBytes += dramAlignOff;
      aSetBuf(ptr++, *outp, 0, (chunkBytes + 8) - (chunkBytes & 7));
      aLoadBuf(ptr++, dramAddr - dramAlignOff);
    }
    else { dramAlignOff = 0; }
    *outp += dramAlignOff;
    f->memin = f->table->base + (f->loopStart << 1);
    f->sample = f->loopStart;
    outOffset = *outp;
    while (samplesThisChunk < count)
    {
      outOffset += samplesThisChunk << 1;
      count -= samplesThisChunk;
      if (f->loopCount != (-1)) { if (f->loopCount != 0) { f->loopCount--; } }
      samplesThisChunk = (((u32) count) < (f->loopEnd - f->loopStart)) ? (count) : ((s32) (f->loopEnd - f->loopStart));
      chunkBytes = samplesThisChunk << 1;
      dramAddr = f->dma(f->memin, chunkBytes, f->dmaState);
      dramAlignOff = dramAddr & 7;
      do {
        chunkBytes += dramAlignOff;
        if ((outOffset & 7) != 0) { dmemAlignOff = 8 - (outOffset & 7); } else { dmemAlignOff = 0; }
        aSetBuf(ptr++, outOffset + dmemAlignOff, 0, (chunkBytes + 8) - (chunkBytes & 7));
      } while (0);
      aLoadBuf(ptr++, dramAddr - dramAlignOff);
      if (dramAlignOff || dmemAlignOff) { aMove(ptr++, (outOffset + dramAlignOff) + dmemAlignOff, outOffset, samplesThisChunk << 1); }
    }
    f->sample += count;
    f->memin += count << 1;
    return ptr;
  }
  else
  {
    chunkBytes = count << 1;
    overflowBytes = (f->memin + chunkBytes) - (f->table->base + f->table->len);
    if (overflowBytes < 0) { overflowBytes = 0; }
    if (overflowBytes > chunkBytes) { overflowBytes = chunkBytes; }
    if (overflowBytes < chunkBytes)
    {
      if (count > 0)
      {
        chunkBytes -= overflowBytes;
        dramAddr = f->dma(f->memin, chunkBytes, f->dmaState);
        dramAlignOff = dramAddr & 7;
        chunkBytes += dramAlignOff;
        aSetBuf(ptr++, *outp, 0, (chunkBytes + 8) - (chunkBytes & 7));
        aLoadBuf(ptr++, dramAddr - dramAlignOff);
      }
      else { dramAlignOff = 0; }
      *outp += dramAlignOff;
      f->sample += count;
      f->memin += count << 1;
    }
    else { f->memin += count << 1; }
    if (overflowBytes)
    {
      tailStart = (count << 1) - overflowBytes;
      if (tailStart < 0) { tailStart = 0; }
      aClear(ptr++, tailStart + (*outp), overflowBytes);
    }
  }
  return ptr;
}

