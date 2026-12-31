typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u32 count;
    f32 timer;
    Vec3f rot[15];
    Vec3f vel[15];
    f32 height[15];
    f32 unk1AC;
    Vec3f pos;
    u8 flags[4];
} Ring;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[5];
    u8 unk15;
    u8 pad16[3];
    u8 unk19;
    u8 pad1A[6];
    Ring *ring;
} RingObj;

typedef struct {
    u8 pad0[0x3E];
    s16 count;
} Model;

typedef struct {
    u8 pad0[0x3F];
    u8 unk3F;
    u8 kind;
    u8 unk41;
    u8 pad42[2];
    s32 flags;
    u8 pad48[0xC4];
    Model *model;
} RingActor;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f unk24;
} RingArg;

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
    u8 pad3C[0xA];
    u16 unk46;
    u8 pad48[0x24];
} KindInfo;

extern KindInfo D_00212078[];
extern s32 *gLoadedObject;
extern s32 D_80036B9C[];
extern f32 gRingHeightCycle[];
extern RingActor *gActor;
extern f32 gEffectDelta;
extern u8 gFreezeUpdates;

s32 random_next(void);
void set_mem(void *, s32, s32);
s32 alloc_vertices(s32);
void queue_primitive(s32, s32, s32, s32, s32, s32 *);
void set_vertex(s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32 *);
f32 random_offset(f32);
f32 random_scaled(f32);
void angles_to_matrix(Vec3f *, f32 *);
void transform_motion_point(Model *, u32, Vec3f *, Vec3f *);
void spawn_spinning_particle(Vec3f *, Vec3f *);
void spawn_debris_particle(s32, s32, Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, f32);
void spawn_scaled_particle(Vec3f *, Vec3f *, f32, f32);
void spawn_particle_with_base_velocity(Vec3f *, f32, s32);
void spawn_particle_scatter(Vec3f *, f32);
void play_indexed_sound(Vec3f *, s32);
void free_sound_node(RingObj *, s32);
void forward_actor_sound_command(s32, s32, s32);

static inline void xform(Vec3f *in, Vec3f *out, f32 *m)
{
  f32 x = in->x;
  f32 y = in->y;
  f32 z = in->z;
  out->x = x * m[0] + y * m[1] + z * m[2];
  out->y = x * m[3] + y * m[4] + z * m[5];
  out->z = x * m[6] + y * m[7] + z * m[8];
}

/**
 * Updates a spinning-ring particle effect node: on first run it seeds 15 ring points with random
 * rotations/velocities, when triggered it bursts debris particles from the actor (or its model points)
 * with sound, and each frame it draws every active point as a rotating, height-animated 5-vertex
 * cross.
 */
void update_spinning_ring_particle_effect(RingObj *arg0, RingActor *arg1, RingArg *arg2)
{
  Vec3f spawnOffset;
  Vec3f spawnRot;
  Vec3f spawnVel;
  Vec3f pointPos;
  Vec3f surfacePoint;
  Vec3f ringCenter;
  Vec3f ringTop;
  Vec3f spA0[5];
  Vec3f spE0[5];
  Vec3f effectOrigin;
  f32 rotMatrix[12];
  u8 sp160[5][4];
  Vec3f actorPoint;
  Vec3f spinVel;
  Ring *ring;
  u32 i;
  u32 ic;
  u32 j;
  u32 n;
  u32 m;
  u32 k;
  s32 dl;
  s32 obj;
  s32 obj_c;
  Model *model;
  f32 lim;
  f32 a;
  f32 b;
  f32 c;
  f32 t;
  f32 t2;
  f32 b3;
  f32 a3;
  f32 c2;
  f32 b2;
  f32 a2;
  f32 b1;
  f32 a1;
  f32 cc;
  f32 lm;
  f32 x;
  f32 y;
  f32 z;
  Vec3f *p;
  f64 d;
  u32 u;
  if (arg0->ring != NULL)
  {
    ring = arg0->ring;
    if (ring->count == 0)
    {
      a1 = 1.25f;
      b1 = 0.25f;
      ring->timer = 40.0f;
      ring->count++;
      for (k = 0; k < 15; k++)
      {
        ring->rot[k].x = random_next() % 360;
        ring->rot[k].y = random_next() % 360;
        ring->rot[k].z = random_next() % 360;
        ring->vel[k].x = random_offset(a1) + b1;
        ring->vel[k].y = random_offset(a1) + b1;
        ring->vel[k].z = random_offset(a1) + b1;
        ring->height[k] = 0;
      }
      if (arg1->kind == 0x19)
      {
        play_indexed_sound(&arg2->unk24, 0x4A);
      }
    }
    ring->pos = arg2->unk24;
    ring->pos.y += D_00212078[arg1->kind].unk38;
    if (arg0->unk19 == 0 && ring->timer <= 0.0f)
    {
      if (ring->count != 0)
      {
        if (ring->count < 15)
        {
          ring->count++;
          ring->timer = 40 / ring->count;
        }
      }
    }
    if (arg0->unk15 == 1)
    {
      if (arg0->unk19 == 0)
      {
        ring->timer = 0;
        ring->unk1AC = 0.5f;
        ring->flags[0] = 0;
        ring->flags[1] = 0;
        ring->flags[2] = 0;
        ring->flags[3] = 0;
        arg0->unk19 = 1;
      }
      if (arg0->unk15 == 1 && arg0->unk19 == 1 && ring->flags[0] == 0)
      {
        set_mem(&pointPos, 0, 12);
        gActor = arg1;
        arg1->flags |= 0x10;
        ring->flags[0] = 1;
        model = arg1->model;
        if (model == NULL)
        {
          lim = 12.0f;
          m = (u16)(D_00212078[arg1->kind].unk46 / 12);
          if (m < 13)
          {
            lim = (s32)m;
          }
          a2 = 28.0f;
          b2 = 360.0f;
          c2 = 0.4f;
          for (i = 0; (f32)i < lim; i++)
          {
            spawnOffset.x = random_offset(a2);
            spawnOffset.y = random_scaled(15.0f) + 5.0f;
            spawnOffset.z = random_offset(a2);
            spawnRot.x = random_scaled(b2);
            spawnRot.y = random_scaled(b2);
            spawnRot.z = random_scaled(b2);
            spawnVel.x = random_offset(c2);
            spawnVel.y = random_offset(c2);
            spawnVel.z = random_offset(c2);
            obj = random_next();
            obj %= 3;
            t = random_scaled(1.5f) + 0.5f;
            spawn_debris_particle(13, obj, &ring->pos, &spawnOffset, &spawnRot, &spawnVel, t, random_next() % 50 + 100);
          }
        }
        else
        {
          lim = D_00212078[arg1->kind].unk46 * 0.083333336f;
          if (lim < 1.0f)
          {
            lim = 1.0f;
          }
          u = lim;
          n = u;
          if (model->count != 0)
          {
            n /= (u32)model->count;
          }
          if (n == 0)
          {
            n = 1;
          }
          n = (n >= 3) ? 2 : n;
          i = 0;
          if (model->count != 0)
          {
            a3 = 15.0f;
            b3 = 0.4f;
            do
            {
              for (j = 0; j < n; j++)
              {
                transform_motion_point(model, i, &pointPos, &surfacePoint);
                spawnOffset.x = random_offset(a3);
                spawnOffset.y = random_scaled(5.5f) + 2.5f;
                spawnOffset.z = random_offset(a3);
                spawnRot.x = random_next() % 360;
                spawnRot.y = random_next() % 360;
                spawnRot.z = random_next() % 360;
                spawnVel.x = random_offset(b3);
                spawnVel.y = random_offset(b3);
                spawnVel.z = random_offset(b3);
                obj_c = random_next();
                obj_c %= 3;
                t = random_scaled(1.5f) + 0.5f;
                spawn_debris_particle(13, obj_c, &surfacePoint, &spawnOffset, &spawnRot, &spawnVel, t, random_next() % 50 + 100);
              }
              spawnOffset.x = spawnOffset.y = spawnOffset.z = 0.0f;
              spawnOffset.y = random_scaled(0.6f) + 0.15f;
              t = random_scaled(4.5f) + 3.0f;
              spawn_scaled_particle(&surfacePoint, &spawnOffset, t, random_scaled(200.0f) + 180.0f);
              i++;
            }
            while (i < model->count);
          }
        }
        play_indexed_sound(&arg2->unk24, 0x28);
        switch (arg0->unkC)
        {
          case 5:
          spawn_particle_with_base_velocity(&ring->pos, 100.0f, arg1->unk3F);
          break;
          case 6:
          spawn_particle_scatter(&ring->pos, arg1->unk41);
          break;
        }
      }
    }
    if (ring->timer > 0.0f)
    {
      ring->timer -= gEffectDelta;
    }
    if (ring->count != 0 && gFreezeUpdates == 0)
    {
      gLoadedObject = D_80036B9C;
      spA0[1].x = 0.0f;
      spA0[3].x = 0.0f;
      cc = 5.0f;
      ic = 0;
      if (ring->count != 0)
      {
        do
        {
          dl = alloc_vertices(5);
          if (dl == 0)
          {
            break;
          }
          model = arg1->model;
          if (model != NULL)
          {
            set_mem(&actorPoint, 0, 12);
            transform_motion_point(model, 0, &actorPoint, &effectOrigin);
          }
          else
          {
            effectOrigin = arg2->pos;
          }
          ringCenter.x = ringCenter.y = ringCenter.z = 0.0f;
          ringTop = ringCenter;
          ringTop.y += ring->height[ic];
          sp160[0][0] = 0xFF;
          sp160[0][1] = 0xFF;
          sp160[0][2] = 0xFF;
          sp160[1][0] = 0x43;
          sp160[1][1] = 0xFF;
          sp160[1][2] = 0xF9;
          sp160[2][0] = 0;
          sp160[2][1] = 0xFF;
          sp160[2][2] = 0xEA;
          sp160[3][0] = 0x43;
          sp160[3][1] = 0xFF;
          sp160[3][2] = 0xF8;
          sp160[4][0] = 0xFF;
          sp160[4][1] = 0xFF;
          sp160[4][2] = 0xFF;
          if (arg0->unk15 == 1 && arg0->unk19 == 1)
          {
            f32 s;
            f32 e;
            s = ring->timer * 0.5f;
            if (s < 0.0f)
            {
              s = 0.0f;
            }
            e = s * 190.0f;
            sp160[0][3] = (u32)e;
            sp160[1][3] = 0;
            sp160[2][3] = 0;
            sp160[3][3] = 0;
            e = s * 190.0f;
            sp160[4][3] = (u32)e;
            e = 10.0f - s * 20.0f;
            spA0[1].x -= e;
            spA0[3].x += e;
            ringTop.y += 50.0f - s * 100.0f;
          }
          else
          {
            sp160[0][3] = 0xBE;
            sp160[1][3] = 0;
            sp160[2][3] = 0;
            sp160[3][3] = 0;
            sp160[4][3] = 0xBE;
          }
          spA0[0] = ringCenter;
          spA0[0].x -= cc;
          spA0[1] = ringTop;
          spA0[1].x = spA0[1].x - cc - 10.0f;
          spA0[1].y -= ringTop.y * 0.2f;
          spA0[2] = ringTop;
          spA0[3] = ringTop;
          spA0[3].x = spA0[3].x + cc + 10.0f;
          spA0[3].y -= ringTop.y * 0.2f;
          spA0[4] = ringCenter;
          spA0[4].x += cc;
          angles_to_matrix(&ring->rot[ic], rotMatrix);
          for (j = 0; j < 5; j++)
          {
            xform(&spA0[j], &spE0[j], rotMatrix);
            p = &spE0[j];
            p->x += effectOrigin.x;
            p->y += effectOrigin.y;
            p->z += effectOrigin.z;
            set_vertex(dl + j * 16, p->x, p->y, p->z, 0, 0, 0, sp160[j][0], sp160[j][1], sp160[j][2], sp160[j][3], gLoadedObject);
          }
          if (gLoadedObject != NULL)
          {
            queue_primitive(dl, 0, 0, 5, 0, gLoadedObject);
          }
          if (ring->height[ic] < (gRingHeightCycle[(ic + 1) % 3]))
          {
            ring->height[ic] += ((gRingHeightCycle[(ic + 1) % 3]) - ring->height[ic]) * 0.16666667f;
          }
          ring->rot[ic].x += ring->vel[ic].x;
          ring->rot[ic].y += ring->vel[ic].y;
          ring->rot[ic].z += ring->vel[ic].z;
          ic++;
        }
        while (ic < ring->count);
      }
      if (random_next() % 10 >= 4)
      {
        a = 6.0f;
        spinVel.x = random_offset(a);
        spinVel.y = random_offset(a);
        spinVel.z = random_offset(a);
        spawn_spinning_particle(&effectOrigin, &spinVel);
      }
    }
    if (arg0->unk15 == 1 && arg0->unk19 == 1 && ring->timer <= 0.0f)
    {
      free_sound_node(arg0, 0);
    }
  }
  else
  {
    forward_actor_sound_command(4, arg0->unk0, arg0->unk8);
  }
}

