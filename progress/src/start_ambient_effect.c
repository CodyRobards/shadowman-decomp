typedef struct { s32 a, b, c; } Words3;
s32 start_screen_fade(s32, s32, s32, s32);
s32 is_level_zero_alternate_route_enabled();
extern s32 gCameraSlotCounter;
extern s32 gAmbientFx;
/**
 * Queues an ambient screen effect for a camera impact: fills the 8-word gAmbientFx record with the
 * given flag, impact kind, impact position, focus index, zero, and the previous value of gCameraSlotCounter,
 * then starts a screen fade in mode 4 or 0 (depending on is_level_zero_alternate_route_enabled) with the given duration.
 * Finally sets gCameraSlotCounter to 7 and returns 7.
 */
s32 start_ambient_effect(s32 kind, const void *impactPos, s32 focusIndex, s32 flag, s32 fadeDuration)
{
  s32 pad[2];
  s32 *ambientRecord = &gAmbientFx;
  s32 previousAmbientMode = gCameraSlotCounter;
  ambientRecord[0] = flag;
  ambientRecord[1] = kind;
  *(Words3 *)(ambientRecord + 2) = *(Words3 *)impactPos;
  ambientRecord[5] = focusIndex;
  ambientRecord[6] = 0;
  ambientRecord[7] = previousAmbientMode;
  if (is_level_zero_alternate_route_enabled() != 0) {
    pad[0] = 0;
    start_screen_fade(4, fadeDuration, 0, 0);
  } else {
    pad[0] = 0;
    start_screen_fade(0, fadeDuration, 0, 0);
  }
  gCameraSlotCounter = 7;
  return 7;
}
