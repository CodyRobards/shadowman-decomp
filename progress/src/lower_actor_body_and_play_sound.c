typedef struct { char p[0x34]; f32 weaponField34; char q[0x6C-0x38]; } WeaponInfoRec;
s32 play_sound_at(void *a, s32 b, s32 c);
void set_current_actor(void);
void restore_current_actor(void);
extern WeaponInfoRec gWeaponInfo[];
typedef struct { char pad[0x24]; f32 x, y; } BodyPosition;
typedef struct {
  char pad[0x40];
  u8 weaponIndex;
  char pad41[3];
  u32 flags44, flags48;
  char pad4C[0x54];
  s16 fieldA0;
  char padA2[0x66];
  s32 soundHandle108;
} ActorSoundState;
extern BodyPosition *gBody;
extern ActorSoundState *gActor;

/**
 * Makes the current actor active, drops its body position.y by the float
 * constant at 0x214B04, sets flags44 bits 0x4080 and clears flags48 bit
 * 0x40, copies the current weapon record's +0x34 float (truncated) into
 * the actor field at +0xA0, then plays sound 0xE1 at the body position
 * and stores the returned handle at actor+0x108 before restoring the
 * previous actor. Reached through a table (no direct callers); the
 * incoming $a0 passed to set_current_actor is implicit in the matched C.
 */
void lower_actor_body_and_play_sound(void)
{
  set_current_actor();
  gBody->y -= *(f32 *)0x214B04;
  gActor->flags44 |= 0x4080;
  gActor->fieldA0 = (s16)gWeaponInfo[gActor->weaponIndex].weaponField34;
  gActor->flags48 &= ~0x40;
  gActor->soundHandle108 = play_sound_at(&gBody->x, 0x7F, 0xE1);
  restore_current_actor();
}
