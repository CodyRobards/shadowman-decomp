extern f32 gEffectFrameTimes[];
s32 finish_expired_effect();
s32 play_sound_by_index();
s32 update_effect();

typedef struct {
  char pad0[0x30]; f32 lifeRemaining; char pad34[0x1D]; s8 state; char pad52[0x32]; f32 rotationX; f32 rotationY; f32 rotationZ; f32 rotationStepX; f32 rotationStepY; f32 rotationStepZ;
} Obj;

/**
 * Ticks one effect-copy record's lifetime. In state 0 (chained fading)
 * it first runs update_effect and advances the rotation by its step,
 * with rotationZ also advanced by the frame time scaled by the ROM
 * constant at 0x216B00. It then counts lifeRemaining down by the frame
 * time, clamps it at zero, and on expiry plays sound index 0x40 at the
 * record position and finishes the effect. Called through a callback
 * table, not directly.
 */
void update_effect_copy_lifetime(Obj *effectCopy) {
  if (effectCopy->state == 0) {
    update_effect();
    effectCopy->rotationX += effectCopy->rotationStepX;
    effectCopy->rotationY += effectCopy->rotationStepY;
    effectCopy->rotationZ += effectCopy->rotationStepZ;
    effectCopy->rotationZ += gEffectFrameTimes[1] * *(f32 *)0x216B00;
  }
  effectCopy->lifeRemaining -= gEffectFrameTimes[1];
  if (effectCopy->lifeRemaining <= 0.0f) {
    effectCopy->lifeRemaining = 0.0f;
  }
  if (effectCopy->lifeRemaining <= 0.0f) {
    play_sound_by_index(effectCopy, 0x40);
    finish_expired_effect(effectCopy);
  }
}
