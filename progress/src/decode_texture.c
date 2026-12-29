s32 read_stream_bytes();
extern u8 *gTexRawBuf;
extern u8 *gTexPalBuf;
/**
 * Reads one texture record out of the stream and expands it into the RGBA buffer that the image
 * descriptor points at (its destination pointer at +0xC), returning the record's size plus 6 so the
 * caller can step past it. The record is a 16-bit size, an 8-bit format byte and then the payload:
 * format 0 is a 4-bit indexed image with a 16-entry palette and a separate alpha plane, format 1 an
 * 8-bit indexed image whose palette and alpha follow the indices, and format 2 a straight 16-bit image
 * with alpha. The palette's three 5-bit channels are expanded to 8 bits in gTexPalBuf first, while
 * gTexRawBuf hold
 */
s32 decode_texture(s32 stream, u8 *image)
{
  u16 size;
  u8 type;
  u32 count;
  u32 rest;
  u32 i;
  u32 k;
  u32 n;
  u16 *pal;
  u8 *alpha;
  u8 *dst;
  s32 idx;
  dst = *((u8 **) (image + 0xC));
  read_stream_bytes(&size, 2, 1, stream);
  read_stream_bytes(&type, 1, 1, stream);
  read_stream_bytes(gTexRawBuf, size, 1, stream);
  switch (type)
  {
    case 0:
      count = ((s32) (image[5] * image[4])) >> 1;
      alpha = gTexRawBuf + count + 0x20;
      pal = (u16 *) (gTexRawBuf + count);
      for (i = 0, k = 0; i < 0x30; i += 3, k++)
    {
      gTexPalBuf[i] = (pal[k] >> 10) * 8;
      gTexPalBuf[i + 1] = ((pal[k] >> 1) >> 1) & 0xF8;
      gTexPalBuf[i + 2] = (((u8) pal[k]) & 0x1F) * 8;
    }

      for (i = 0; i < count; i++)
    {
      idx = (gTexRawBuf[i] >> 4) * 3;
      *(dst++) = gTexPalBuf[idx];
      *(dst++) = gTexPalBuf[idx + 1];
      *(dst++) = gTexPalBuf[idx + 2];
      *(dst++) = alpha[i * 2];
      idx = (gTexRawBuf[i] & 0xF) * 3;
      *(dst++) = gTexPalBuf[idx];
      *(dst++) = gTexPalBuf[idx + 1];
      *(dst++) = gTexPalBuf[idx + 2];
      *(dst++) = alpha[(i * 2) + 1];
    }

      break;

    case 1:
 __repair_rows: { count = image[5] * image[4]; rest = size - (count * 2); { u8 *base = gTexRawBuf + count; alpha = base + rest; pal = (u16 *) base; } do { rest = ((rest >> 1) << 1) + (rest >> 1); for (i = 0, k = 0; i < rest; i += 3, k++) { gTexPalBuf[i] = (pal[k] >> 10) * 8; gTexPalBuf[i + 1] = (pal[k] >> 2) & 0xF8; gTexPalBuf[i + 2] = (((u8) pal[k]) & 0x1F) * 8; } for (i = 0; i < count; i++) { idx = gTexRawBuf[i] * 3; *(dst++) = gTexPalBuf[idx]; *(dst++) = gTexPalBuf[idx + 1]; *(dst++) = gTexPalBuf[idx + 2]; *(dst++) = alpha[i]; } } while (0); }
if (0) goto __repair_rows;
      break;

    case 2:
      count = image[5] * image[4];
      alpha = gTexRawBuf + (count * 2);
      i = 0;
      if (i < count) {
        pal = (u16 *) gTexRawBuf;
        do {
      *(dst++) = (pal[i] >> 10) * 8;
      *(dst++) = (pal[i] >> 2) & 0xF8;
      *(dst++) = (((u8) pal[i]) & 0x1F) * 8;
      *(dst++) = alpha[i];
        } while (++i < count);
      }

      break;

  }

  return (size + 6) & 0xFFFF;
}

