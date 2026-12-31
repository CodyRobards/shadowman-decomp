typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec;
typedef struct 
{
  u8 pad0[0x24];
  Vec pos;
  u8 pad30[4];
  f32 m[3][3];
  u8 pad58[0x14];
  void *unk6C;
} Obj;
typedef struct 
{
  s32 state;
  u8 pad4[8];
  Vec pos;
  f32 t;
  s32 snd;
} State;
typedef struct 
{
  u8 pad0[0xC];
  Vec off;
} Info;
typedef struct 
{
  u8 pad0[8];
  Obj *obj;
  Info *info;
  u8 pad10[4];
  s16 id;
} Arg;
s32 play_sound(s32, Vec *, s32);
s32 play_sound_at(Vec *, s32, s32);
s32 stop_sound(s32);
f32 distance_between_points(void *, Vec *);
s32 send_flagged_nearby_actors_to_node(Obj *, f32);
extern s32 D_8002DC40;
extern s32 gLevelId;
extern f32 gFrameDelta;
extern u8 gCameraPos[];
inline static void rotate(Vec *out, Vec *in, f32 (*m)[3])
{
  out->x = ((in->x * m[0][0]) + (in->y * m[0][1])) + (in->z * m[0][2]);
  out->y = ((in->x * m[1][0]) + (in->y * m[1][1])) + (in->z * m[1][2]);
  out->z = ((in->x * m[2][0]) + (in->y * m[2][1])) + (in->z * m[2][2]);
}

/**
 * Updates a sliding moving platform: state 1 advances it along its offset (rotated by its matrix) to
 * the far end, state 2 returns it to the stored start position, and state 3 waits until the camera is
 * beyond the threshold before switching back to state 2, playing start/end/loop sounds for special
 * platform ids.
 */
void update_moving_platform(Arg *a0)
{
  Obj *obj = a0->obj;
  State *s = obj->unk6C;
  Info *info = a0->info;
  Vec *pos;
  Vec v;
  Vec out;
  f32 prevT;
  send_flagged_nearby_actors_to_node(obj, 40000.0f);
  switch (s->state)
  {
    case 3:
        pos = &obj->pos;
        {
      f32 d = distance_between_points(gCameraPos, pos);
      D_8002DC40 = 1;
      if ((*((f32 *) 0x202E30)) < d)
      {
        if (a0->id == 0x164)
        {
          s->snd = play_sound_at(pos, 0x7F, 0xF4);
        }
        s->state = 2;
        if (a0->id == 0x21F)
        {
          play_sound(0x184, pos, 0);
        }
        if (gLevelId == 0xE)
        {
          play_sound(-1, pos, 0);
        }
      }
    }
        break;

    case 2:
        prevT = s->t;
        D_8002DC40 = 1;
        s->t -= gFrameDelta * (*((f32 *) 0x202E34));
        if (s->t <= 0.0f)
    {
      s->t = 0.0f;
      s->state = 0;
      if (gLevelId == 0xE)
      {
        play_sound(0x1CE, &obj->pos, 0);
      }
      obj->pos = s->pos;
      if (a0->id == 0x164)
      {
        stop_sound(s->snd);
        s->snd = 0;
      }
      break;
    }
        if (((a0->id == 0x21F) && ((*((f32 *) 0x202E38)) < prevT)) && (s->t <= (*((f32 *) 0x202E38))))
    {
      play_sound(0x182, &obj->pos, 0);
    }
        v.x = s->t * info->off.x;
        v.y = s->t * info->off.y;
        v.z = s->t * info->off.z;
        rotate(&out, &v, obj->m);
        obj->pos.x = s->pos.x + out.x;
        obj->pos.y = s->pos.y + out.y;
        obj->pos.z = s->pos.z + out.z;
        break;

    case 1:
        s->t += gFrameDelta * (*((f32 *) 0x202E3C));
        D_8002DC40 = 1;
        if ((*((f32 *) 0x202E40)) <= s->t)
    {
      s->t = *((f32 *) 0x202E40);
      s->state = 3;
      if (a0->id == 0x21F)
      {
        play_sound(0x183, &obj->pos, 0);
      }
      if (a0->id == 0x164)
      {
        stop_sound(s->snd);
        s->snd = 0;
      }
    }
        v.x = s->t * info->off.x;
        v.y = s->t * info->off.y;
        v.z = s->t * info->off.z;
        rotate(&out, &v, obj->m);
        obj->pos.x = s->pos.x + out.x;
        obj->pos.y = s->pos.y + out.y;
        obj->pos.z = s->pos.z + out.z;
        break;

}

}
