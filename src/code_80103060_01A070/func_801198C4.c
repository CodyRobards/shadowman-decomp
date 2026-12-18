#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
#define SHL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define aSetBuf(pkt, i, o, c) { Cmd_801198C4 *_a = (pkt); _a->w0 = SHL(8, 24, 8) | SHL(i, 0, 16); _a->w1 = SHL(o, 16, 16) | SHL(c, 0, 16); }
#define aLoadBuf(pkt, s) { Cmd_801198C4 *_a = (pkt); _a->w0 = SHL(4, 24, 8); _a->w1 = (u32)(s); }
#define aMove(pkt, i, o, c) { Cmd_801198C4 *_a = (pkt); _a->w0 = SHL(10, 24, 8) | SHL(i, 0, 24); _a->w1 = SHL(o, 16, 16) | SHL(c, 0, 16); }
#define aClear(pkt, d, c) { Cmd_801198C4 *_a = (pkt); _a->w0 = SHL(2, 24, 8) | SHL(d, 0, 24); _a->w1 = (u32)(c); }
typedef s32 (*DmaProc_801198C4)(s32 addr, s32 len, void *state);
typedef struct { s32 base; s32 len; } Table_801198C4;
typedef struct { u32 w0; u32 w1; } Cmd_801198C4;
typedef struct { u8 pad00[0x1C]; u32 loopStart; u32 loopEnd; s32 loopCount; Table_801198C4 *table; s32 unk2C; DmaProc_801198C4 dma; void *dmaState; s32 sample; u8 pad3C[8]; s32 memin; } Filter_801198C4;
Cmd_801198C4 *func_801198C4(void *filter, s16 *outp, s32 count, s32 sampleOffset, Cmd_801198C4 *p)
{
  Cmd_801198C4 *ptr = p;
  Filter_801198C4 *f = filter;
  s32 nbytes;
  s32 dramLoc;
  s32 dramAlign;
  s32 dmemAlign;
  s32 overFlow;
  s32 startZero;
  s32 nSam;
  s32 op;
  if (count == 0) { return ptr; }
  if ((f->loopEnd < ((u32) (count + f->sample))) && (f->loopCount != 0))
  {
    nSam = f->loopEnd - f->sample;
    if (nSam > 0)
    {
      nbytes = nSam << 1;
      dramLoc = f->dma(f->memin, nbytes, f->dmaState);
      dramAlign = dramLoc & 7;
      nbytes += dramAlign;
      aSetBuf(ptr++, *outp, 0, (nbytes + 8) - (nbytes & 7));
      aLoadBuf(ptr++, dramLoc - dramAlign);
    }
    else { dramAlign = 0; }
    *outp += dramAlign;
    f->memin = f->table->base + (f->loopStart << 1);
    f->sample = f->loopStart;
    op = *outp;
    while (nSam < count)
    {
      op += nSam << 1;
      count -= nSam;
      if (f->loopCount != (-1)) { if (f->loopCount != 0) { f->loopCount--; } }
      nSam = (((u32) count) < (f->loopEnd - f->loopStart)) ? (count) : ((s32) (f->loopEnd - f->loopStart));
      nbytes = nSam << 1;
      dramLoc = f->dma(f->memin, nbytes, f->dmaState);
      dramAlign = dramLoc & 7;
      do {
        nbytes += dramAlign;
        if ((op & 7) != 0) { dmemAlign = 8 - (op & 7); } else { dmemAlign = 0; }
        aSetBuf(ptr++, op + dmemAlign, 0, (nbytes + 8) - (nbytes & 7));
      } while (0);
      aLoadBuf(ptr++, dramLoc - dramAlign);
      if (dramAlign || dmemAlign) { aMove(ptr++, (op + dramAlign) + dmemAlign, op, nSam << 1); }
    }
    f->sample += count;
    f->memin += count << 1;
    return ptr;
  }
  else
  {
    nbytes = count << 1;
    overFlow = (f->memin + nbytes) - (f->table->base + f->table->len);
    if (overFlow < 0) { overFlow = 0; }
    if (overFlow > nbytes) { overFlow = nbytes; }
    if (overFlow < nbytes)
    {
      if (count > 0)
      {
        nbytes -= overFlow;
        dramLoc = f->dma(f->memin, nbytes, f->dmaState);
        dramAlign = dramLoc & 7;
        nbytes += dramAlign;
        aSetBuf(ptr++, *outp, 0, (nbytes + 8) - (nbytes & 7));
        aLoadBuf(ptr++, dramLoc - dramAlign);
      }
      else { dramAlign = 0; }
      *outp += dramAlign;
      f->sample += count;
      f->memin += count << 1;
    }
    else { f->memin += count << 1; }
    if (overFlow)
    {
      startZero = (count << 1) - overFlow;
      if (startZero < 0) { startZero = 0; }
      aClear(ptr++, startZero + (*outp), overFlow);
    }
  }
  return ptr;
}

