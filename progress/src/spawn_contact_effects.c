f32 random_offset(f32);
f32 random_scaled(f32);
s32 spawn_effect(s32, f32 *, s32 *, f32, f32, s32);
s32 spawn_scaled_particle(f32 *, s32 *, f32, f32);
s32 play_effect_sound(void *, s32);
s32 run_contact_callback(void *, void *);
s32 play_contact_sound(void *);
s32 lookup_effect_kind(u8);
s32 record_contact_hit(void *, void *, void *);
extern s32 gParticleVelBase;
extern s32 D_80036DE4;
extern s32 gSweepState;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} ParticlePosition;
extern ParticlePosition gEffectContactPos;
/* Passes a pointer through a call so GCC keeps &gSweepState + 0x80 as a runtime offset
 * instead of folding it into a single address (the ROM loads %hi/%lo then adds 0x80). */
inline static char *inline_fn(void *arg0)
{
  return (char *) arg0;
}

/**
 * Spawn the effects that accompany one collision contact, selected by the contact phase.
 *
 * Phase 1 drops impact particles at the recorded contact position, picking the particle from
 * the surface kind of the object that was hit, and plays the effect sound. Phases 2 and 0
 * drop their effects at the sweep result position instead: phase 2 first runs the contact's
 * own callback, phase 0 plays the surface sound once. Every phase clears the owner's effect
 * timer at +0x30.
 */
void spawn_contact_effects(void *owner, s32 phase, void *contact)
{
  f32 sweepPos[3];
  ParticlePosition contactPos;
  f32 jitterA;
  f32 sizeD2;
  f32 scaleA;
  f32 jitterB;
  f32 sizeB;
  f32 jitterC;
  f32 sizeC;
  f32 sizeC2;
  f32 jitterD;
  f32 sizeD;
  f32 valueA;
  f32 scaleBaseC;
  f32 scaleBaseD;
  f32 scaleSpreadC;
  f32 scaleSpreadD;
  f32 baseC;
  f32 baseD;
  f32 spreadC;
  f32 spreadD;
  void *hitObject;
  void *hitTarget;
  if (phase == 1)
  {
    hitObject = *((s32 **) (((char *) contact) + 8));
    hitTarget = *((s32 **) (inline_fn(hitObject) + 0x6C));
    record_contact_hit(hitTarget, hitObject, owner);
    if (lookup_effect_kind(*((u8 *) (((char *) hitTarget) + 0x40))) != 2)
    {
      do
      {
        do
        {
          do
          {
            {
              jitterA = *((f32 *) 0x216868);
            }
          }
          while (0);
        }
        while (0);
      }
      while (0);
      contactPos = gEffectContactPos;
      contactPos.x += random_offset(jitterA);
      contactPos.y += random_offset(jitterA);
      contactPos.z += random_offset(jitterA);
      valueA = random_scaled(*((f32 *) 0x21686C)) + (*((f32 *) 0x216870));
      scaleA = *((f32 *) 0x216874);
      spawn_scaled_particle(&contactPos, &gParticleVelBase, valueA, random_scaled(scaleA) + scaleA);
    }
    else
    {
      do
      {
        jitterB = *((f32 *) 0x216878); contactPos = gEffectContactPos;
      }
      while (0);
      contactPos.x += random_offset(jitterB);
      contactPos.y += random_offset(jitterB);
      contactPos.z += random_offset(jitterB);
      sizeB = random_scaled(*((f32 *) 0x21687C)) + (*((f32 *) 0x216880));
      spawn_effect(0x2D, &contactPos, &gParticleVelBase, sizeB, random_scaled(*((f32 *) 0x216884)) + (*((f32 *) 0x216888)), 1);
    }
    play_effect_sound(owner, 5);
    *((s32 *) (inline_fn(owner) + 0x30)) = 0;
    return;
  }
  if (phase == 2)
  {
    jitterC = *((f32 *) 0x21688C);
    run_contact_callback(owner, contact);
    valueA = random_offset(jitterC);
    sweepPos[0] = (*((f32 *) (inline_fn(&gSweepState) + 0x80))) + valueA;
    sweepPos[1] = (*((f32 *) (inline_fn(&gSweepState) + 0x84))) + random_offset(jitterC);
    sweepPos[2] = (*((f32 *) (inline_fn(&gSweepState) + 0x88))) + random_offset(jitterC);
    spreadC = *((f32 *) 0x216890);
    sizeC = random_scaled(spreadC) + (baseC = *((f32 *) 0x216898));
    scaleSpreadC = *((f32 *) 0x216894);
    spawn_effect(3, sweepPos, &D_80036DE4, sizeC, random_scaled(scaleSpreadC) + (scaleBaseC = *((f32 *) 0x21689C)), 1);
    sizeC2 = random_scaled(spreadC) + baseC;
    {
      spawn_effect(0x34, sweepPos, &D_80036DE4, sizeC2, random_scaled(scaleSpreadC) + scaleBaseC, 3);
    }
    *((s32 *) (inline_fn(owner) + 0x30)) = 0;
    return;
  }
  if (phase == 0)
  {
    jitterD = *((f32 *) 0x2168A0);
    valueA = random_offset(jitterD);
    sweepPos[0] = (*((f32 *) (inline_fn(&gSweepState) + 0x80))) + valueA;
    sweepPos[1] = (*((f32 *) (inline_fn(&gSweepState) + 0x84))) + random_offset(jitterD);
    sweepPos[2] = (*((f32 *) (inline_fn(&gSweepState) + 0x88))) + random_offset(jitterD);
    spreadD = *((f32 *) 0x2168A4);
    sizeD = random_scaled(spreadD) + (baseD = *((f32 *) 0x2168AC));
    scaleSpreadD = *((f32 *) 0x2168A8);
    spawn_effect(3, sweepPos, &D_80036DE4, sizeD, random_scaled(scaleSpreadD) + (scaleBaseD = *((f32 *) 0x2168B0)), 1);
    sizeD2 = random_scaled(spreadD) + baseD;
    {
      spawn_effect(0x34, sweepPos, &D_80036DE4, sizeD2, random_scaled(scaleSpreadD) + scaleBaseD, 3);
    }
    if (!((*((u8 *) (inline_fn(owner) + 0x50))) & 4))
    {
      play_contact_sound(owner);
      *((u8 *) (((char *) owner) + 0x50)) = (u8) ((*((u8 *) (((char *) owner) + 0x50))) | 4);
    }
    *((s32 *) (inline_fn(owner) + 0x30)) = 0;
  }
}
