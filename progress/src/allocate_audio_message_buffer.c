extern s32 gAudioMessageBuffers;
/**
 * Returns a free audio message buffer from the 32-slot gAudioMessageBuffers pool: scans slots in order
 * and returns the first whose sub-kind word at +4 is 0 (unused), or NULL when all 32 slots are in use.
 * Callers such as queue_sound fill the returned AudioMessage and send it on the audio message queue.
 */
s32 *allocate_audio_message_buffer(void)
{
  s32 *slot;
  s32 scannedCount;
  slot = &gAudioMessageBuffers;
  scannedCount = 0;
  for (;;)
  {
    scannedCount += 1;
    if ((*((s32 *) (((char *) slot) + 4))) == 0)
    {
      return slot;
    }
    slot += 5;
    if (scannedCount >= 0x20)
    {
      return NULL;
    }
 do { continue; break; } while (0);
  }

}

