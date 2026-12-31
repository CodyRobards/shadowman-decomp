f32 random_offset(f32);
f32 random_scaled(f32);
void *spawn_effect(s32, f32 *, void *, f32, f32, s32);
void *spawn_effect_actor(f32, s32, s32, s32);
void play_sound_by_index(void *, s32);
void run_contact_callback(void *, void *);
void record_contact_hit(s32, void *, void *);
extern s32 gParticleVelBase;
extern s32 gEffectContactList;
extern s32 gEffectContactIndex;
typedef f32 (*Atan2Fn)(f32, f32);
typedef struct
{
  u8 pad0[0x1C];
  f32 *verts;
} VertexModel;
typedef struct
{
  u8 pad0[8];
  u16 idx;
} FaceRef;
typedef struct
{
  VertexModel *a;
  FaceRef *b;
  s32 *c;
} ContactInfo;
typedef struct
{
  u8 pad0[0x2C];
  f32 unk_2C;
  f32 unk_30;
  u8 pad34[0x1D];
  s8 state;
  u8 pad52[2];
  f32 x;
  f32 y;
  f32 z;
  u8 pad60[0x24];
  f32 unk_84;
  f32 unk_88;
  s32 unk_8C;
} EffectContactObject;

/**
 * Contact handler for an effect object, dispatched by message while the object is in state 1. Message
 * 0 derives two angles from the contacted face vertex, switches the object to state 2 and spawns a
 * small burst of spark effects (type 0x29) around it. Message 1 records the contact hit, plays sound
 * 6, spawns a larger spark burst plus an effect actor, and clears the paired fields at 0x2C/0x30.
 * Message 2 just forwards to the generic contact callback.
 */
void effect_contact_handler(EffectContactObject *effectObj, s32 message, ContactInfo *contact)
{
  f32 spawnPos[3];
  u32 sparkIndex;
  f32 *vertex;
  if (effectObj->state == 1) {
    if (message == 2) {
      run_contact_callback(effectObj, contact);
    } else if (message == 1) {
      record_contact_hit(contact->c[0x6C / 4], contact->c, effectObj);
      play_sound_by_index(effectObj, 6);
      spawnPos[0] = effectObj->x;
      spawnPos[1] = effectObj->y;
      spawnPos[2] = effectObj->z;
      spawn_effect(0x29, spawnPos, &gParticleVelBase, 8.0f, random_scaled(0.15f) + 0.15f, 1);
      for (sparkIndex = 0; sparkIndex < 6; sparkIndex++) {
        spawnPos[0] = effectObj->x + random_offset(75.0f);
        spawnPos[1] = effectObj->y + random_offset(75.0f);
        spawnPos[2] = effectObj->z + random_offset(75.0f);
        spawn_effect(0x29, spawnPos, &gParticleVelBase, random_scaled(4.0f) + 2.0f, random_scaled(0.45f) + 0.15f, 1);
      }
      spawn_effect_actor(40.0f, gEffectContactList, gEffectContactIndex, 1);
      effectObj->unk_30 = effectObj->unk_2C = 0.0f;
    } else if (message == 0) {
      vertex = &contact->a->verts[contact->b->idx * 4];
      effectObj->unk_84 = ((Atan2Fn) sqrtf)(__builtin_sqrtf((vertex[0] * vertex[0]) + (vertex[2] * vertex[2])), -vertex[1]);
      effectObj->unk_88 = ((Atan2Fn) sqrtf)(-vertex[0], -vertex[2]);
      effectObj->unk_8C = 0;
      effectObj->state = 2;
      effectObj->unk_30 = effectObj->unk_2C = 25.0f;
      for (sparkIndex = 0; sparkIndex < 6; sparkIndex++) {
        spawnPos[0] = effectObj->x + random_offset(50.0f);
        spawnPos[1] = effectObj->y + random_offset(50.0f);
        spawnPos[2] = effectObj->z + random_offset(50.0f);
        spawn_effect(0x29, spawnPos, &gParticleVelBase, random_scaled(3.0f) + 1.5f, random_scaled(0.45f) + 0.15f, 1);
      }
    }
  }
}
