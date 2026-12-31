void set_current_actor(void);
void restore_current_actor(void);
s32 random_next(s32);
s32 point_in_trigger_volume(f32, f32, s32);
void force_play_actor_anim(s32, s32);
extern f32 gTriggerVolumeBound;
extern char *gBody;
extern char *gActor;
/**
 * Actor setup behaviour (called through the behaviour table): makes its actor current, sets attack
 * type 2, clears the short at +0x90 and seeds the +0xBC/+0xC0 floats from ROM constants, then finds
 * the trigger volume containing the actor body and stores that volume's bound height (minus a ROM
 * constant) as the saved position's Y between the body's X and Z. It sets flag bit 0x20000, randomises
 * the shorts at +0xAA and +0x9C, plays actor animation 6, and restores the previous current actor.
 */
void setup_current_actor_trigger_height(void)
{
  char *currentBody;
  char *currentActor;
  char *__repair_gptr1;
  s32 firstRandom;
  s32 secondRandom;
  set_current_actor();
  {
    s8 attackType = 2;
    char *actorForStores = gActor;
    f32 floatForC0 = *((f32 *) 0x214E8C);
    f32 floatForBC = *((f32 *) 0x214E90);
    *((s8 *) (actorForStores + 0x3B)) = attackType;
    currentActor = gActor;
    currentBody = gBody;
    *((s16 *) (actorForStores + 0x90)) = 0;
    *((f32 *) (actorForStores + 0xC0)) = floatForC0;
 do { *((f32 *) (currentActor + 0xBC)) = floatForBC; } while (0);
  }
  point_in_trigger_volume(*((f32 *) (currentBody + 0x24)), *((f32 *) (currentBody + 0x28)), *((s32 *) (currentBody + 0x2C)));
  __repair_gptr1 = gBody;
  *((f32 *) (gActor + 0xB4)) = gTriggerVolumeBound - (*((f32 *) 0x214E94));
  *((f32 *) (gActor + 0xB0)) = *((f32 *) (__repair_gptr1 + 0x24));
  *((f32 *) (gActor + 0xB8)) = *((f32 *) (__repair_gptr1 + 0x2C));
  *((s32 *) (gActor + 0x44)) |= 0x20000;
  do
  {
    firstRandom = random_next(0x20000);
    *((s16 *) (gActor + 0xAA)) = (s16) ((firstRandom % 100) + 0x64);
    secondRandom = random_next(firstRandom / 100);
    *((s16 *) (gActor + 0xAA)) = 0x64;
    *((s16 *) (gActor + 0x9C)) = (s16) (secondRandom % 10);
    force_play_actor_anim(6, 0);
  }
  while (0);
  restore_current_actor();
}

