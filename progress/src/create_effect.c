typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  s32 unk00;
  Vec3 pos;
  s32 angleX;
  s32 angleY;
  s32 color;
  s32 flag;
  s32 unk20;
  s16 id;
} EffectInput;
typedef struct 
{
  u8 pad[0x70];
  u16 id;
} Effect;
typedef struct 
{
  u16 radius;
  u8 r;
  u8 g;
  u8 b;
  u8 pad;
} EffectColor;
typedef f32 Matrix[4][3];
extern s32 gObjectList;
extern Vec3 gEffectPos;
extern u32 gLightColorCount;
extern EffectColor gLightColorTable[];
extern const Vec3 D_20DCB8;
void set_active_model(s32, s16, s32);
s8 *set_mem(s8 *, s8, s32);
f32 random_scaled(f32);
void build_euler_rotation_matrix(Vec3 *, Matrix);
s32 test_flag(s32);
Effect *spawn_particle_with_sound(Vec3 *, f32);
Effect *spawn_static_particle(Vec3 *);
Effect *spawn_rising_particle(Vec3 *, Vec3 *);
Effect *spawn_light(Vec3 *, f32, u8, u8, u8, s32);
Effect *spawn_random_lifetime_particle(Vec3 *);
Effect *spawn_velocity_effect_particle(Vec3 *, Vec3 *, f32, f32);
Effect *spawn_particle_with_base_velocity(Vec3 *, f32, s32);
Effect *spawn_tinted_velocity_particle(Vec3 *, Vec3 *);
inline static void transform(Vec3 *out, const Vec3 *in, Matrix matrix)
{
  out->x = ((in->x * matrix[0][0]) + (in->y * matrix[0][1])) + (in->z * matrix[0][2]);
  out->y = ((in->x * matrix[1][0]) + (in->y * matrix[1][1]) + (in->z * matrix[1][2]));
  out->z = ((in->x * matrix[2][0]) + (in->y * matrix[2][1]) + (in->z * matrix[2][2]));
}

inline static void scale(Vec3 *v, f32 amount)
{
  v->x *= amount;
  v->y *= amount;
  v->z *= amount;
}


/**
 * Makes sure the entity named by input->id is set up in the current scene, then spawns the
 * visual effect selected by effectKind at the input's position, aimed by the input's angles
 * and coloured from input->color; the new effect is tagged with input->id. Kind 6 only
 * records the position and kind 3 is skipped when its flag bit is already set, so neither
 * one creates an effect. Always returns 1.
 */
s32 create_effect(EffectInput *input, u32 effectKind)
{
  EffectColor *colors;
  Vec3 pos;
  Vec3 angles;
  Effect *effect;
  u32 colorIndex;
  EffectColor *entry;
  set_active_model(gObjectList, input->id, 1);
  pos.x = input->pos.x;
  pos.y = input->pos.y;
  pos.z = input->pos.z;
  angles.x = input->angleX;
  angles.y = input->angleY;
  angles.z = 0;
  switch (effectKind)
  {
    case 12:
      effect = spawn_particle_with_sound(&pos, 0.9f);
      break;

    case 0:
      effect = spawn_particle_with_sound(&pos, 1.0f);
      break;

    case 13:
      effect = spawn_particle_with_sound(&pos, 2.5f);
      break;

    case 1:
      effect = spawn_static_particle(&pos);
      break;

    case 4:
    {
      Vec3 dir;
      dir.x = (dir.z = 0.0f);
      dir.y = 12.0f;
      effect = spawn_rising_particle(&pos, &dir);
      break;
    }

    case 5:
    {
      Effect *spawned;
      colorIndex = input->color % 10;
      if (colorIndex >= gLightColorCount)
      {
        spawned = spawn_light(&pos, 64.0f, 255, 255, 255, 0);
      }
      else
      {
        colors = gLightColorTable;
        entry = colors + colorIndex;
        spawned = spawn_light(&pos, entry->radius, entry->r, entry->g, entry->b, 0);
      }
      effect = spawned;
      break;
    }

    case 6:
      gEffectPos = pos;
      goto __shared_return_1;

    case 7:
      effect = spawn_random_lifetime_particle(&pos);
      break;

    case 8:
    {
      Vec3 dir;
      set_mem((s8 *) (&dir), 0, sizeof(dir));
      dir.y = random_scaled(6.0f) + (4.0f);
      effect = spawn_velocity_effect_particle(&pos, &dir, 7.0f, 60.0f);
      break;
    }

    case 9:
    {
      Vec3 baseDir;
      Vec3 dir;
      Matrix matrix;
      baseDir = D_20DCB8;
      build_euler_rotation_matrix(&angles, matrix);
      transform(&dir, &baseDir, matrix);
      scale(&dir, 12.0f);
      effect = spawn_velocity_effect_particle(&pos, &dir, 7.0f, 60.0f);
      break;
    }

    case 10:
    {
      Vec3 dir;
      Matrix matrix;
      set_mem((s8 *) (&dir), 0, sizeof(dir));
      build_euler_rotation_matrix(&angles, matrix);
      {
        f32 x = dir.x;
        f32 y = dir.y;
        f32 z = dir.z;
        dir.x = ((x * matrix[0][0]) + (y * matrix[0][1]) + (z * matrix[0][2]));
        dir.y = ((x * matrix[1][0]) + (y * matrix[1][1]) + (z * matrix[1][2]));
        dir.z = ((x * matrix[2][0]) + (y * matrix[2][1]) + (z * matrix[2][2]));
      }
      effect = spawn_velocity_effect_particle(&pos, &dir, 16.0f, 5.0f);
      break;
    }

    case 3:
      if (test_flag(input->flag) != 0)
      {
        goto __shared_return_1;
      }
      effect = spawn_particle_with_base_velocity(&pos, 100.0f, input->flag);
      break;

    case 11:
    {
      Vec3 baseDir;
      Vec3 dir;
      Matrix matrix;
      baseDir = D_20DCB8;
      build_euler_rotation_matrix(&angles, matrix);
      transform(&dir, &baseDir, matrix);
      scale(&dir, 12.0f);
      effect = spawn_tinted_velocity_particle(&pos, &dir);
      break;
    }

    default:
      goto __shared_return_1;

  }

  if (effect != NULL)
  {
    effect->id = input->id;
  }
  __shared_return_1:
    return 1;

}
