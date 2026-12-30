typedef struct { s32 x,y,z; } Vec3;
void *spawn_particle(s32, s32, void *);
void *allocZeroedBlock(s32, s32, s32);
extern s32 D_80036C30;

/**
 * Spawn a particle at position with velocity, then give it an
 * orientation block: a newly allocated 0x18-byte block holding the two
 * vectors firstVector/secondVector is stored at +0x44, the texture id
 * at +0x6C is set to 0x11 (17), the flags byte at +0x72 is cleared, the
 * rotation triple at +0x24 is copied from rotation, the frame word at
 * +0x58 is zeroed, and both duration (+0x50) and life (+0x54) are set
 * to lifetime. The fourth argument is not used by this function.
 * Callers pass euler angles derived from a contact normal, the shared
 * zero-velocity base vector, and a scale vector. Returns the particle,
 * or NULL if spawn_particle found no free slot.
 */
EffectParticle *spawn_oriented_particle(s32 position, s32 velocity, Vec3 *rotation, s32 ignoredArg3, Vec3 *firstVector, Vec3 *secondVector, f32 lifetime) {
 void *unusedBlock;
 EffectParticle *particle;
 Vec3 *orientationBlock;
 particle=(EffectParticle *)spawn_particle(position,velocity,&D_80036C30);
 if (particle != 0) {
  orientationBlock=(Vec3 *)allocZeroedBlock(0x18,2,0);
  *((void **)((char*)particle+0x44))=orientationBlock;
  if (orientationBlock != 0) {
   particle->texture=0x11;
   particle->flags=0;
   *((Vec3*)((char*)particle+0x24))=*rotation;
   *((s32*)((char*)particle+0x58))=0;
   particle->duration=lifetime;
   particle->life=lifetime;
   orientationBlock[0]=*firstVector;
   orientationBlock[1]=*secondVector;
  }
 }
 return particle;
}
