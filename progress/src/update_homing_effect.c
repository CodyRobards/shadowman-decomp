f32 random_scaled(f32);
s32 vec3_normalize(f32 *);
s32 spawn_scatter_particle(void *, f32 *, f32, f32, s32);
s32 spawn_glow_particle(void *, f32, f32, s32, s32, s32);
s32 update_effect(void *);
s32 free_effect(void *);
extern struct
{
  char pad[0x14];
  f32 m14;
} gEffectState;
typedef struct
{
  s32 w[3];
} __repair_words3;
typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} Vec802ADE84;

/* The effect entity itself. */
typedef struct
{
  char pad0[0xC];
  void *trail;            /* 0xC trail block, released by free_effect */
  char pad10[0x1C];
  f32 lifeTotal;          /* 0x2C life the timer was loaded with */
  f32 lifeLeft;           /* 0x30 counts down by the frame delta */
  f32 age;                /* 0x34 accumulates the frame delta */
  char pad38[0x19];
  s8 phase;               /* 0x51 0 falling, 1 seeking, 2 glowing */
  char pad52[0x2];
  f32 posX;               /* 0x54 world position */
  f32 posY;
  f32 posZ;
  char pad60[0xC];
  Vec802ADE84 velocity;   /* 0x6C */
} EffectEnt;

/* View of gEffectState through the cached base register. */
typedef struct
{
  char pad[0x14];
  f32 frameDelta;         /* seconds since the previous frame */
} EffectStateRef;

/* The effect's trail block: a newest-first stack of 12 past positions plus the
 * object whose actor the effect seeks. */
typedef struct
{
  u32 count;              /* 0x0 valid rows, capped at 12 */
  char pad4[4];
  f32 row0x;              /* 0x8 newest row, written after the shift */
  f32 row0y;
  f32 row0z;
  char rows[0x84];        /* 0x14..0x98 the older rows, shifted up by the repair loop */
  void *owner;            /* 0x98 object whose actor this effect seeks */
} EffectTrail;

/* The object that owns the effect; its actor is the seek target. */
typedef struct
{
  char pad0[0x8];
  void *actor;            /* 0x8 */
} EffectOwner;

/* World position of the actor being sought, at offset 0x24 of the actor. */
typedef struct
{
  char pad0[0x24];
  f32 x;
  f32 y;
  f32 z;
} ActorPos;

/**
 * Updates one homing effect entity each frame: it counts the life timer down by
 * the frame delta, runs the entity's phase - falling under gravity, then seeking
 * its owner's actor, with the glow colour taken from the remaining life once the
 * phase reaches 2 - and keeps a twelve-point trail of past positions behind it.
 * Each frame it emits a glow particle and, at random, a scatter spark travelling
 * against its velocity. When the life timer runs out it releases the entity
 * through free_effect.
 */
void update_homing_effect(void *effect)
{
  s32 *__base_D_8007DB78;
  f32 scatterVel[3];
  Vec802ADE84 dir;
  f32 newLife;
  f32 redScale;
  f32 greenScale;
  f32 seekScale;
  f32 remaining;
  f32 redLimit;
  f32 greenLimit;
  f32 glowLife;
  s32 row;
  s32 red;
  s32 redRaw;
  s32 green;
  s32 phase;
  void *owner;
  void *trail;
  void *target;
  void *rowSrc;
  void *rowDst;
  void *pos;

  trail = ((EffectEnt *) effect)->trail;
  __base_D_8007DB78 = &gEffectState;
  remaining = ((EffectEnt *) effect)->lifeLeft - ((EffectStateRef *) __base_D_8007DB78)->frameDelta;
  owner = ((EffectTrail *) trail)->owner;
  ((EffectEnt *) effect)->lifeLeft = remaining;
  if (remaining <= 0.0f)
  {
    ((EffectEnt *) effect)->lifeLeft = 0.0f;
  }
  phase = ((EffectEnt *) effect)->phase;
  ((EffectEnt *) effect)->age = (f32) (((EffectEnt *) effect)->age + (((EffectStateRef *) __base_D_8007DB78)->frameDelta * (*((f32 *) 0x2166C4))));
  if (phase == 0)
  {
    f32 rate;
    update_effect(effect);
    rate = *((f32 *) 0x2166C8);
    ((EffectEnt *) effect)->velocity.y -= ((EffectStateRef *) __base_D_8007DB78)->frameDelta * rate;
    if (((EffectEnt *) effect)->lifeLeft <= (*((f32 *) 0x2166CC)))
    {
      newLife = *((f32 *) 0x2166D0);
      ((EffectEnt *) effect)->lifeTotal = newLife;
      ((EffectEnt *) effect)->lifeLeft = newLife;
      ((EffectEnt *) effect)->phase = (s8) (((u8) ((EffectEnt *) effect)->phase) + 1);
    }
  }
  else
    if (phase == 1)
  {
    if (trail != NULL)
    {
      if (owner != NULL)
      {
        target = ((EffectOwner *) owner)->actor;
        if (target != NULL)
        {
          dir.x = ((ActorPos *) target)->x - ((EffectEnt *) effect)->posX;
          dir.y = ((ActorPos *) target)->y - ((EffectEnt *) effect)->posY;
          dir.z = ((ActorPos *) target)->z - ((EffectEnt *) effect)->posZ;
          vec3_normalize(&dir.x);
          seekScale = *((f32 *) 0x2166D4);
          dir.x *= seekScale - ((((EffectEnt *) effect)->lifeLeft / ((EffectEnt *) effect)->lifeTotal) * seekScale);
          dir.y *= seekScale - ((((EffectEnt *) effect)->lifeLeft / ((EffectEnt *) effect)->lifeTotal) * seekScale);
          dir.z *= seekScale - ((((EffectEnt *) effect)->lifeLeft / ((EffectEnt *) effect)->lifeTotal) * seekScale);
          ((EffectEnt *) effect)->velocity = dir;
        }
      }
      else
      {
        f32 rate = *((f32 *) 0x2166D8);
        ((EffectEnt *) effect)->velocity.y -= ((EffectStateRef *) __base_D_8007DB78)->frameDelta * rate;
      }
    }
    update_effect(effect);
  }
  if (!(((EffectEnt *) effect)->phase != 2))
  {
    /* Float to u32 conversion, split at the 2^31 pool constant. */
    redScale = (((EffectEnt *) effect)->lifeLeft / ((EffectEnt *) effect)->lifeTotal) * (*((f32 *) 0x2166DC));
    redLimit = *((f32 *) 0x2166E0);
    if (!(redLimit <= redScale))
    {
      redRaw = (s32) redScale;
    }
    else
    {
      redRaw = (s32) (redScale - redLimit); redRaw = redRaw | 0x80000000;
    }
    greenScale = (((EffectEnt *) effect)->lifeLeft / ((EffectEnt *) effect)->lifeTotal) * (*((f32 *) 0x2166E4));
    greenLimit = *((f32 *) 0x2166E8);
    if (!(greenLimit <= greenScale))
    {
      green = (s32) greenScale;
    }
    else
    {
      green = (s32) (greenScale - greenLimit); green = green | 0x80000000;
    }
    pos = effect + 0x54;
    red = redRaw & 0xFF;
    glowLife = (((EffectEnt *) effect)->lifeLeft / ((EffectEnt *) effect)->lifeTotal) * (*((f32 *) 0x2166EC));
    ;
    spawn_glow_particle(pos, 2.0f, glowLife, red, green & 0xFF, 0);
  }
  else
  {
    pos = effect + 0x54;
    red = 0xFF;
    glowLife = 500.0f;
    do
    {
      {
        spawn_glow_particle(pos, 2.0f, glowLife, red, 0xF7, 0);
      }
    }
    while (0);
  }
  if ((*((f32 *) 0x2166F4)) < random_scaled(*((f32 *) 0x2166F0)))
  {
    scatterVel[0] = -((EffectEnt *) effect)->velocity.x;
    scatterVel[1] = -((EffectEnt *) effect)->velocity.y;
    scatterVel[2] = -((EffectEnt *) effect)->velocity.z;
    spawn_scatter_particle(effect + 0x54, scatterVel, 0.8f, 30.0f, 2);
  }
  if (trail != NULL)
  {
    row = 0xB;
    __repair_rows:
    {
      rowDst = trail + (row * 0xC);
      do { row -= 1; rowSrc = trail + (row * 0xC); *((__repair_words3 *) (((char *) rowDst) + 0x8)) = *((__repair_words3 *) (((s8 *) rowSrc) + 0x8)); } while (0);
    }

    if (row != 0)
    {
      goto __repair_rows;
    }
    ((EffectTrail *) trail)->row0x = (f32) (((EffectEnt *) effect)->posX - ((EffectEnt *) effect)->velocity.x);
    ((EffectTrail *) trail)->row0y = (f32) (((EffectEnt *) effect)->posY - ((EffectEnt *) effect)->velocity.y);
    ((EffectTrail *) trail)->row0z = ((EffectEnt *) effect)->posZ - ((EffectEnt *) effect)->velocity.z;
    if ((++((EffectTrail *) trail)->count) > 12U)
    {
      ((EffectTrail *) trail)->count = 12U;
    }
  }
  if (((EffectEnt *) effect)->lifeLeft <= 0.0f)
  {
    free_effect(effect);
  }
}
