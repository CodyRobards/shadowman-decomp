f32 math_cos(f32);
s32 random_next(void);
f32 math_sin(f32);
s32 set_mem(f32 *, s32, s32);
f32 random_offset(f32);
f32 random_scaled(f32);
s32 flag_is_set(s32);
void *spawn_effect(s32, f32 *, f32 *, f32, f32, s32);
/* Per-variant start delay, one s32 per variant, copied from ROM at D_2039A8. */
typedef struct 
{
  s32 values[4];
} Delays;
extern Delays D_2039A8;
extern s32 gFrameCounters;
typedef struct 
{
  f32 __repair_v[3];
} __repair_vec3;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} F32x3;
inline static s8 *inline_fn(void *arg0)
{
  return (s8 *) arg0;
}

/**
 * Updates one of the four falling-entity variants (ids 0xC4..0xC7): after a
 * per-variant delay from the ROM delay table and once flag 0x8E is set, it
 * accelerates the entity downward, sways it on a sine path and scatters
 * particle effects in the air column around it, retiring the entity when its
 * height passes the variant's floor.
 */
void update_falling_entity(void *instance)
{
  Delays delays;
  f32 vel[3];
  f32 pos[3];
  f32 size1;
  f32 size2;
  f32 size3;
  f32 sizeScale;
  f32 vyScale;
  f32 speed;
  f32 minTop;
  f32 zOff;
  f32 spawnTop;
  s32 roll;
  s32 state;
  s32 timer;
  s32 pick;
  s32 frames;
  u16 variant;
  void *fall;
  void *entity;
  float temp;
  f32 sway;
  void *temp2;
  {
    delays = D_2039A8;
    temp2 = *((void **) (((char *) instance) + 8));
    entity = temp2;
    fall = *((void **) (((char *) entity) + 0x6C));
    state = *((s32 *) (((char *) fall) + 0));
  }
  switch (state)
  {
    case 0:
      variant = (u16) (*((s16 *) (((char *) instance) + 0x14)));
      if (((u32) (variant - 0xC4)) >= 4U)
    {
      *((s32 *) (((char *) fall) + 0)) = 3;
      return;
    }
      *((s32 *) (((char *) fall) + 4)) = *(s32 *)((((s32)(variant << 16) >> 14) + (u32)delays.values) - 0x310);
      *((s32 *) (((char *) fall) + 0)) = 1;
      return;

    case 1:
      if (flag_is_set(0x8E) != 0)
    {
      *((s32 *) (((char *) fall) + 0)) = 2;
      *((f32 *) (((char *) fall) + 8)) = 0.0f;
      *((f32 *) (((char *) fall) + 0x18)) = 0.0f;
      *((__repair_vec3 *) (inline_fn(fall) + 0xC)) = *((__repair_vec3 *) (inline_fn(entity) + 0x24));
      return;
    }
      return;

    case 2:
      timer = *((s32 *) (((char *) fall) + 4));
      if (timer > 0)
    {
      {
        *((s32 *) (((char *) fall) + 4)) = (s32) (timer - (*((s32 *) (((char *) (&gFrameCounters)) + 4))));
      }
    }
    else
    {
      frames = *((s32 *) (((char *) (&gFrameCounters)) + 4));
      if (frames != 0)
      {
        f32 speedLimit = *((f32 *) 0x2039B8);
        f32 accel = *((f32 *) 0x2039BC);
        do
        {
          speed = *((f32 *) (((char *) fall) + 8));
          if (speed < speedLimit)
          {
            *((f32 *) (((char *) fall) + 8)) = (f32) (speed + accel);
          }
          frames -= 1;
          *((f32 *) (((char *) fall) + 0x10)) = (f32) ((*((f32 *) (((char *) fall) + 0x10))) - (*((f32 *) (((char *) fall) + 8))));
        }
        while (frames != 0);
      }
    }
      if ((*((f32 *) (((char *) fall) + 0x10))) < ((f32) (-((0xC7 - (*((s16 *) (((char *) instance) + 0x14)))) * 0x708))))
    {
      *((s32 *) (((char *) fall) + 0)) = 3;
    }
    {
      *((f32 *) (((char *) fall) + 0x18)) = (f32) ((*((f32 *) (((char *) fall) + 0x18))) + (*((f32 *) 0x2039C0)));
    }
      *((__repair_vec3 *) (inline_fn(entity) + 0x24)) = *((__repair_vec3 *) (inline_fn(fall) + 0xC));
      sway = *((f32 *) 0x2039C4);
      *((f32 *) (((char *) entity) + 0x28)) = (f32) ((*((f32 *) (((char *) entity) + 0x28))) + (math_sin(*((f32 *) (((char *) fall) + 0x18))) * sway));
      *((f32 *) (((char *) entity) + 0x24)) = (f32) ((*((f32 *) (((char *) entity) + 0x24))) + (math_cos((*((f32 *) (((char *) fall) + 0x18))) + (*((f32 *) (((char *) fall) + 0x18)))) * (*((f32 *) 0x2039C8))));
      if ((((u32) (((u16) (*((s16 *) (((char *) instance) + 0x14)))) - 0xC4)) < 4U) && ((*inline_fn(((char *) entity) + 0x71)) == 0))
    {
      set_mem(vel, 0, 0xC);
      *((F32x3 *) (&pos[0])) = *((F32x3 *) (((char *) entity) + 0x24));
      roll = random_next();
      pos[0] += (f32) ((roll % 6000) - 0xBB8);
      minTop = *((f32 *) 0x2039CC);
      spawnTop = (f32) (0x251C - (((*((s16 *) (((char *) instance) + 0x14))) - 0xC4) * 0x708));
      if (spawnTop < minTop)
      {
        spawnTop = minTop;
      }
      pos[1] = (f32) ((random_next() % ((s32) (spawnTop - (*((f32 *) 0x2039D0))))) + 0xBB8);
      pick = random_next() % 16;
      if (pick >= 6)
      {
        if (pick < 0xA)
        {
          pos[0] += random_offset(sway);
          vyScale = *((f32 *) 0x2039D4);
          zOff = pos[2] + random_offset(sway);
          sizeScale = *((f32 *) 0x2039D8);
          temp = 0.0f;
          vel[2] = temp;
          vel[0] = temp;
          pos[2] = zOff;
          vel[1] = random_scaled(vyScale);
          size1 = random_scaled(sizeScale) + (*((f32 *) 0x2039DC));
          *((s16 *) (((char *) spawn_effect(0x2C, pos, vel, size1, random_scaled(*((f32 *) 0x2039E0)) + (*((f32 *) 0x2039E4)), 1)) + 0x70)) = -1;
          vel[1] = random_scaled(vyScale);
          size2 = random_scaled(sizeScale) + (*((f32 *) 0x2039E8));
          *((s16 *) (((char *) spawn_effect(0xF, pos, vel, size2, random_scaled(*((f32 *) 0x2039EC)) + (*((f32 *) 0x2039F0)), 1)) + 0x70)) = -1;
          return;
        }
        if (pick < 0xE)
        {
          f32 zero = 0.0f;
          vel[2] = zero;
          vel[1] = zero;
          vel[0] = zero;
          size3 = random_scaled(*((f32 *) 0x2039F4)) + (*((f32 *) 0x2039F8));
          *((s16 *) (((char *) spawn_effect(0x2D, pos, vel, size3, random_scaled(*((f32 *) 0x2039FC)) + (*((f32 *) 0x203A00)), 1)) + 0x70)) = -1;
        }
      }
    }
      break;

  }

}
