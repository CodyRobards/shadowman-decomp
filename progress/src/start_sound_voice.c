void *allocate_audio_message_buffer();
extern s32 send_message(void *, void *, s32);
extern u8 D_8004DAD4;
extern u8 gSoundState[];
extern u8 gAudioMesgQueue[];
/**
 * Starts a sound voice by filling a free audio-message record (kind 1 when voiceMode is 0, else 2;
 * sub-kind 5; sequence byte from gSoundState+0x128; the two s8 voice parameters; soundId, volume and
 * pitch), queues it on the audio message queue, advances the sequence byte (masked to 0x7F) and
 * decrements the free-message counter. Returns -1 when no messages are free, when volume is below
 * 0xFA0, or when no record is free; otherwise returns the sequence/voice id stored in the record.
 */
int start_sound_voice(s16 soundId, s8 arg1, s8 arg2, s16 volume, f32 pitch, u8 voiceMode)
{
  u8 *voiceRequest;
  if ((D_8004DAD4 << 0x18) <= 0)
  {
    return -1;
  }
  if (volume < 0xFA0)
  {
    return -1;
  }
  voiceRequest = allocate_audio_message_buffer();
  if (voiceRequest == NULL)
  {
    return -1;
  }
  *((s32 *) (voiceRequest + 0)) = ((!(voiceMode & 0xFF)) ? (1) : (2));
  *((s32 *) (voiceRequest + 4)) = 5;
  voiceRequest[8] = gSoundState[0x128];
  *((s8 *) (voiceRequest + 9)) = arg1;
  *((s8 *) (voiceRequest + 10)) = arg2;
  *((s16 *) (voiceRequest + 12)) = soundId;
  *((s16 *) (voiceRequest + 14)) = volume;
  *((f32 *) (voiceRequest + 16)) = pitch;
  send_message(gAudioMesgQueue, voiceRequest, 1);
  gSoundState[0x128] = (gSoundState[0x128] + 1) & 0x7F;
  D_8004DAD4 -= 1;
  return voiceRequest[8];
}


