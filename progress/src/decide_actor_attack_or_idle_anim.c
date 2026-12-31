unsigned int random_next();
s32 try_actor_attack();
s32 set_actor_state();
s32 force_play_actor_anim();
extern char gWeaponInfo[];
extern void *gActor;

/* The parts of the current actor this decision uses (same layout as
 * try_actor_attack's Actor): a word at +0x20, the weapon index, the
 * flags and the aim mode byte. */
typedef struct {
    unsigned char pad0[0x20];
    s16 unk20;
    unsigned char pad22[0x1A];
    s8 attackPhase;
    unsigned char pad3D[3];
    u8 weaponIndex;
    unsigned char pad41[3];
    s32 flags;
    s32 statusFlags;
    unsigned char pad4C[8];
    s8 aimMode;
} Actor;

/* One weapon-info entry (0x6C bytes); +0x10 holds the value handed to
 * try_actor_attack as its range/distance argument. */
typedef struct {
    unsigned char pad0[0x10];
    s32 value;
    unsigned char pad14[0x58];
} WeaponInfoEntry;

/* One entry of an animation-choice table: the animation to force and
 * its variant argument. */
typedef struct {
    s16 anim;
    s16 variant;
} AnimChoice;

/**
 * Decide the actor's next action from an animation-choice table and a
 * choice count. If the actor's +0x20 word is not -1 the actor is put in
 * state 2. Otherwise the aim mode is set to 0xA and an attack is tried;
 * if the attack is not committed and no aim points are recorded yet
 * (flag 0x400 clear), a randomly chosen table entry is force-played
 * (weighted by count/100, entry 0 when there are fewer than 2 choices)
 * and the actor is put in state 9.
 */
void decide_actor_attack_or_idle_anim(s32 animTable, s32 animCount)
{
  void **actorSlot = &gActor;
  u16 choiceIndex;
  void *choice;
  if (((Actor *)(*actorSlot))->unk20 != (-1))
  {
    set_actor_state(2);
    return;
  }
  ((Actor *)(*actorSlot))->aimMode = 0xA;
  if (((try_actor_attack(2, ((WeaponInfoEntry *)gWeaponInfo)[((Actor *)(*actorSlot))->weaponIndex].value) & 0xFF) != 1) && (!(((Actor *)(*actorSlot))->flags & 0x400)))
  {
    choiceIndex = 0;
    if ((u32)(animCount & 0xFF) >= 2U)
    {
      u8 count = animCount & 0xFF;
      u32 div = count * 100;
      choiceIndex = ((u32)(u16)((s32) random_next() % (s32) (div - 1))) / 100U;
    }
    choice = ((choiceIndex & 0xFFFF) * 4) + animTable;
    force_play_actor_anim(((AnimChoice *)choice)->anim, ((AnimChoice *)choice)->variant);
    set_actor_state(9);
  }
}
