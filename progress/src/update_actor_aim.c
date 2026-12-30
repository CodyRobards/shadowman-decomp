typedef struct
{
  u8 pad0[0x40];
  u8 weaponType;
  u8 pad41[0x2F];
  f32 pos[3];
  u8 pad7C[0x16];
  u16 unk92;
  u8 pad94[8];
  u16 aimTimer;
  u8 pad9E[0x12];
  f32 targetPos[3];
  f32 angleStep;
} ActorAimState;
typedef struct
{
  u8 pad0[0x30];
  f32 height;
  u8 pad34[0x38];
} WeaponAimInfo;
typedef struct
{
  u8 pad0[0x1C];
  f32 angle;
} BodyAimState;
extern ActorAimState *gActor;
/* Low half of gFrameTicks (gFrameTicks+2), subtracted from aimTimer each call. */
extern u16 D_80052776;
extern BodyAimState *gBody;
extern WeaponAimInfo gWeaponInfo[];
f32 trace_aim_probe(f32, f32, f32);
void set_actor_state(s32);
void begin_actor_attack(s32);
inline static float inline_fn(float arg0)
{
  return arg0;
}

/**
 * Periodic actor aim adjustment for the current actor (gActor).
 *
 * Every aimTimer expiry (reset to 6) it traces two aim probes from the
 * body at the weapon's height plus a fixed offset (trace_aim_probe,
 * falling back to fixed values when a probe returns 0). When either
 * probe is within probeLimit, it compares the two probes: if they
 * differ by more than probeLimit it picks the matching angleStep value
 * for the body angle (decrementing unk92 when the step changes). Then,
 * if the probes are close enough it snaps the actor position to its
 * target position and begins attack 0x18; otherwise it advances the
 * body angle by angleStep and returns the actor to state 2.
 */
void update_actor_aim(void)
{
  f32 firstProbe;
  f32 secondProbe;
  f32 probeRange;
  f32 heightOffset;
  f32 secondHeight;
  f32 probeLimit;
  f32 probeDiff;
  f32 probeGap;
  f32 firstAimHeight;
  f32 unusedTemp;
  gActor->aimTimer -= D_80052776;
  if (((s16) gActor->aimTimer) <= 0)
  {
    ActorAimState *aimActor = gActor;
    probeRange = *((f32 *) 0x214ADC);
    heightOffset = *((f32 *) 0x214AE0);
    firstAimHeight = gWeaponInfo[aimActor->weaponType].height + heightOffset;
    aimActor->aimTimer = 6;
    firstProbe = trace_aim_probe(*((f32 *) 0x214AD8), firstAimHeight, probeRange);
    if (firstProbe == 0.0f)
    {
      firstProbe = *((f32 *) 0x214AE4);
    }
    secondHeight = inline_fn(gWeaponInfo[gActor->weaponType].height + heightOffset);
    probeLimit = *((f32 *) 0x214AE8);
    secondProbe = trace_aim_probe(probeLimit, secondHeight, probeRange);
    do { if (secondProbe == 0.0f)
    {
      secondProbe = probeLimit;
    } } while (0);
    if ((firstProbe < probeLimit) || (secondProbe < probeLimit))
    {
      probeDiff = firstProbe - secondProbe;
      probeGap = __builtin_fabsf(probeDiff);
      if (probeLimit < probeGap)
      {
        if (firstProbe < secondProbe)
        {
          if (gActor->angleStep != (*((f32 *) 0x214AEC)))
          {
            gActor->unk92--;
          }
          gActor->angleStep = *((f32 *) 0x214AF0);
        }
        else
        {
          if (gActor->angleStep != (*((f32 *) 0x214AF4)))
          {
            gActor->unk92--;
          }
          gActor->angleStep = *((f32 *) 0x214AF8);
        }
      }
      if (probeGap < (*((f32 *) 0x214AFC)))
      {
        ActorAimState *actor = gActor;
        f32 targetX = actor->targetPos[0];
        f32 targetY = actor->targetPos[1];
        f32 targetZ = actor->targetPos[2];
        actor->pos[0] = targetX;
        actor->pos[1] = targetY;
        actor->pos[2] = targetZ;
        begin_actor_attack(0x18);
      }
      else
      {
        gBody->angle += gActor->angleStep;
        set_actor_state(2);
      }
    }
  }
}
