extern s32 gAudioClockRate;
/**
 * Sets the N64 audio interface DAC and bit rates for the requested output frequency: dacRate is
 * gAudioClockRate/frequency (plus a ROM float constant, converted to unsigned), rejected with -1 if
 * below 132, and bitRate is dacRate/66 clamped to 16. Writes dacRate-1 to AI_DACRATE (0xA4500010),
 * bitRate-1 to AI_BITRATE (0xA4500014) and 1 to the AI control register (0xA4500008), then returns the
 * actual output rate gAudioClockRate/dacRate. Called by audio_manager_init.
 */
s32 set_audio_dac_rate(s32 frequency)
{
  u32 dacRate;
  u8 bitRate;
  f32 dacRateFloat;
  f32 clockRateFloat;
  f64 frequencyDouble;
  frequencyDouble = (f64) frequency;
  clockRateFloat = (f32) gAudioClockRate;
  if (frequency < 0)
  {
    frequencyDouble += *((f64 *) 0x102500);
  }
  dacRateFloat = (clockRateFloat / ((f32) frequencyDouble)) + (*((f32 *) 0x102508));
  if (!((*((f32 *) 0x10250C)) <= dacRateFloat))
  {
 do { dacRate = (s32) dacRateFloat; } while (0);
  }
  else
  {
    dacRate = (s32) (dacRateFloat - *(f32 *)0x10250C);
    dacRate |= 0x80000000;
  }
  if (dacRate < 132)
  {
    return -1;
  }
  bitRate = dacRate / 66;
  if (bitRate > 16)
  {
    bitRate = 16;
  }
  *((volatile u32 *) 0xA4500010) = dacRate - 1;
  *((volatile u32 *) 0xA4500014) = bitRate - 1;
  *((volatile u32 *) 0xA4500008) = 1;
  return gAudioClockRate / ((s32) dacRate);
}


