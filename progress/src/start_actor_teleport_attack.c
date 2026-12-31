typedef struct
{
  unsigned char pad_0[68];
  int flags44;
  unsigned char pad_48[88];
  short teleportTimer;
  unsigned char pad_A2[4];
  short fieldA6;
  unsigned char pad_A8[28];
  int basePositionZ;
  unsigned char pad_C8[8];
  float fieldD0;
  float fieldD4;
  unsigned char pad_D8[48];
  int soundHandle;
} Rec;
extern void *gBody;
extern Rec *gActor;
s32 play_sound_at(void *, s32, s32);
void set_current_actor(void);
void restore_current_actor(void);
void set_actor_state(s32);

/* Starts the actor's teleport attack (attack state 0x14): clears bit 1
   and sets bits 2 and 14 of flags44, counts teleportTimer down from 6
   with fieldA6 set to 150 and basePosition.z cleared, aims the saved
   height fields at the body position (fieldD4 = its y, fieldD0 = the
   ROM float constant at 0x2144B8), then plays sound 0x51 at the body
   position and keeps the returned handle at +0x108. Called through a
   pointer table (no direct callers). The volatile actor pointer and
   the do-while(0) double flags store are match-required shapes. */
void start_actor_teleport_attack(void)
{
  s32 actorFlags;
  volatile Rec *actor;
  s32 soundHandle;
  set_current_actor();
  gActor->flags44 &= ~2; gActor->fieldD4 = *((f32 *) (((char *) gBody) + 0x28));
  set_actor_state(0x14);
  gActor->fieldD0 = *((f32 *) 0x2144B8); soundHandle = play_sound_at(((char *) gBody) + 0x24, 0x7F, 0x51); actor = gActor; actor->soundHandle = soundHandle; actorFlags = actor->flags44; actor->teleportTimer = 6; actor->basePositionZ = 0; actor->fieldA6 = 0x96; actorFlags |= 4;
 do { actor->flags44 = actorFlags; (*((Rec *) actor)).flags44 = actorFlags | 0x4000; } while (0);
  restore_current_actor();
}
