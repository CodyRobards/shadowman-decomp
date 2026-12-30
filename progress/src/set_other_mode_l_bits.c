typedef struct 
{
  s32 w0;
  s32 w1;
} CursorRec8;
extern CursorRec8 *gDisplayListPosLayer0;
typedef struct 
{
  s32 w0;
  s32 w1;
} CursorRec8_;
extern CursorRec8_ *gDisplayListPos;
typedef struct { s32 w0; s32 w1; } CursorRec8__;
extern CursorRec8__ *gDisplayListPosLayer2;
extern s32 gPendingOtherModeLMask;
/**
 * Apply requested SETOTHERMODE_L (0xD9) bits to each display-list layer (layer 0, main, layer 2),
 * emitting the packet immediately. Each requested bit that is not already recorded in
 * gPendingOtherModeLMask is recorded there and contributes 0x400 (low request bit) or 0x20000 (high
 * request bit) to that layer's packet, so repeated requests do not re-emit; flush_pending_other_mode_l
 * later emits the restoring packet and clears the pending bits.
 */
short set_other_mode_l_bits(s32 requestMask)
{
  s32 otherModeBitsLayer0;
  s32 otherModeBitsMain;
  s32 otherModeBitsLayer2;
  s32 mainHighBitRequested;
  CursorRec8 *packetLayer0;
  CursorRec8_ *packetMain;
  CursorRec8__ *packetLayer2;
  if (requestMask & 9)
  {
    otherModeBitsLayer0 = 0;
    if (requestMask & 1)
    {
      if (!(gPendingOtherModeLMask & 1))
      {
        do
        {
          otherModeBitsLayer0 = 0x400;
 do { gPendingOtherModeLMask |= 1; } while (0);
          goto block_4;
        }
        while (0);
      }
    }
    else
    {
      block_4:

    }
    if (((requestMask & 8) != 0) && (!(gPendingOtherModeLMask & 8)))
    {
      otherModeBitsLayer0 |= 0x20000;
      gPendingOtherModeLMask |= 8;
    }
    if (otherModeBitsLayer0 != 0)
    {
      packetLayer0 = gDisplayListPosLayer0++;
      packetLayer0->w0 = 0xD9FFFFFF;
      packetLayer0->w1 = otherModeBitsLayer0;
    }
  }
  if (requestMask & 0x12)
  {
    otherModeBitsMain = 0;
    if (requestMask & 2)
    {
      if (!(gPendingOtherModeLMask & 2))
      {
        otherModeBitsMain = 0x400;
        gPendingOtherModeLMask |= 2;
        goto block_14;
      }
      mainHighBitRequested = requestMask & 0x10;
    }
    else
    {
      block_14:
      mainHighBitRequested = requestMask & 0x10;
    }
    if ((mainHighBitRequested != 0) && (!(gPendingOtherModeLMask & 0x10)))
    {
      otherModeBitsMain |= 0x20000;
      gPendingOtherModeLMask |= 0x10;
    }
    if (otherModeBitsMain != 0)
    {
      packetMain = gDisplayListPos++;
      packetMain->w0 = 0xD9FFFFFF;
      packetMain->w1 = otherModeBitsMain;
    }
  }
  if (requestMask & 0x24)
  {
    otherModeBitsLayer2 = 0;
    if (requestMask & 4)
    {
      if (!(gPendingOtherModeLMask & 4))
      {
        otherModeBitsLayer2 = 0x400;
        do
        {
          do
          {
            gPendingOtherModeLMask |= 4;
          }
          while (0);
          goto block_24;
        }
        while (0);
      }
    }
    else
    {
      block_24:

    }
    if (((requestMask & 0x20) != 0) && (!(gPendingOtherModeLMask & 0x20)))
    {
      otherModeBitsLayer2 |= 0x20000;
      gPendingOtherModeLMask |= 0x20;
    }
    if (otherModeBitsLayer2 != 0)
    {
      packetLayer2 = gDisplayListPosLayer2++;
      packetLayer2->w0 = 0xD9FFFFFF;
      packetLayer2->w1 = otherModeBitsLayer2;
    }
  }
}

