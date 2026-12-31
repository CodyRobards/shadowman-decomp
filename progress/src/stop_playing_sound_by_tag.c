extern char gSoundPlayerSlots[];
/**
 * Sound-player message handler: clears the request word at +4, scans the 16 sound slots (12 bytes
 * each) for one in state 1 or 6 whose tag byte at +6 matches the request tag at +8, and moves it to
 * state 4 (stop and release on the next player tick).
 */
void stop_playing_sound_by_tag(s32 soundPlayer, void *soundRequest)
{
  char *slot;
  s32 slotState;
  s32 slotIndex;
  *((s32 *) (((char *) soundRequest) + 4)) = 0;
  do { do { do { slot = gSoundPlayerSlots; } while (0); } while (0); } while (0);
  slotIndex = 0;
  for (;;)
  {
    do
    {
      slotState = *((s32 *) (((char *) slot) + 0));
 do { if (slotState != 1) { if (slotState != 6) { slotIndex += 1; goto block_7; } goto block_5; } block_5: slotIndex += 1; } while (0);
      if ((*((u8 *) (((char *) slot) + 6))) == (*((u8 *) (((char *) soundRequest) + 8))))
      {
        do { *((s32 *) (((char *) slot) + 0)) = 4; } while (0);
        return;
      }
      block_7:
      slot += 0xC;

    }
    while (0);
    if (slotIndex >= 0x10)
    {
      return;
    }
    continue;
    break;
  }

}
