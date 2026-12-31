/* adapted from similar verified C in func_8003CF70 in PENNY RACERS (matched), with its names changed by decompdecomp */
/* identical to func_8008CFF0 in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
extern u32 gCartBaseAddress;
extern char D_00102510[];
extern char D_00102514[];
s32 audio_assert_noop(void *, void *, s32);

/* Reads one 32-bit word from the cartridge (ROM) at romOffset, relative to gCartBaseAddress,
 * through the uncached cart window, into *dst. Waits until the PI DMA/IO is idle first.
 * Asserts when dst is NULL. Always returns 0. */
/**
 * Waits until the PI registers at 0xA4600010 show no DMA/IO active (bits 0-1 clear), asserts via
 * audio_assert_noop if dst is NULL, then reads one 32-bit word from cartridge ROM at (gCartBaseAddress
 * | offset) in the uncached 0xA0000000 window into *dst and returns 0.
 */
s32 read_s32_from_cartridge_rom(s32 offset, s32 *dstPtr)
{
  s32 *dst;
  s32 romOffset;
  romOffset = offset;
  dst = dstPtr;
  if (dst == NULL)
  {
    audio_assert_noop(D_00102510, D_00102514, 0x3D);
  }
  while ((*((vu32 *) 0xA4600010)) & 3)
  {
  }

  *dst = *((s32 *) (((*((u32 *) &gCartBaseAddress)) | romOffset) | 0xA0000000));
  
  return 0;
}

