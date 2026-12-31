/**
 * Positional-sound volume (0..30000) for a listener-to-source offset vector: squares the offset
 * length, scales the sound's range by 1.5, returns full volume inside that range (or at zero
 * distance), otherwise falls off inversely with squared distance, clamped to 30000.
 */
f32 sound_volume_for_distance(f32 *offset, f32 rangeSq)
{
  f32 distSq;
  f32 volume;

  distSq = offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
  rangeSq *= 1.5f;
  if (distSq < rangeSq || distSq == 0.0f) {
    return 30000.0f;
  }
  volume = rangeSq * 30000.0f / distSq;
  if (volume > 30000.0f) {
    volume = 30000.0f;
  }
  return volume;
}
