typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad0[0x1C]; s32 soundHandle; u8 pad20[0x34]; Vec3f pos; u8 pad60[0xC]; Vec3f direction; } BurstActor;
s32 play_sound_at(Vec3f *, s32, s16);
void build_z_rotation_matrix(f32);
void build_direction_matrix(void *, f32 *);
void spawn_effect_at(Vec3f *, Vec3f *, void *, s32, s32, s32);
extern const s16 D_216C26;
extern u8 D_217A8C[];
extern f32 gZRotationMatrix[9];
extern Vec3f gBurstBaseDirection;
inline static void mulVecByMatrix(Vec3f *out, Vec3f *in, f32 *m)
{
  f32 x = ((in->x * m[0]) + (in->y * m[1])) + (in->z * m[2]);
  f32 y = ((in->x * m[3]) + (in->y * m[4])) + (in->z * m[5]);
  out->x = x;
  out->y = y;
  out->z = ((in->x * m[6]) + (in->y * m[7])) + (in->z * m[8]);
}

/**
 * One-shot effect burst from this actor (called through the actor table):
 * builds an orientation matrix from the actor's direction, then spawns the
 * effect (definition D_217A8C, kind 2) three times at the actor's position.
 * Each spawn direction is the base direction gBurstBaseDirection rotated
 * about Z by 0, 120 and 240 degrees and then oriented by that matrix. Plays
 * the sound D_216C26 at the actor and stores its handle in the actor.
 */
void spawn_three_way_effect_burst(BurstActor *obj)
{
  Vec3f rotated;
  Vec3f oriented;
  f32 m[12];
  u32 i;
  f32 angle;
  f32 step;
  Vec3f *src;
  build_direction_matrix(&obj->direction, m);
  step = 120.0f;
  for (i = 0, angle = 0.0f; i < 3; i++)
  {
    build_z_rotation_matrix(angle);
    src = &gBurstBaseDirection;
    mulVecByMatrix(&rotated, src, gZRotationMatrix);
    angle += step;
    mulVecByMatrix(&oriented, &rotated, m);
    spawn_effect_at(&obj->pos, &oriented, D_217A8C, 2, 0, 0);
  }
  obj->soundHandle = play_sound_at(&obj->pos, 0x7F, D_216C26);
}
