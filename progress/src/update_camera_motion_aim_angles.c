typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V2BCB58;
typedef struct 
{
  u8 pad0[0x20];
  V2BCB58 vel;
  f32 f2C;
} E2BCB58;
typedef struct 
{
  u8 pad0[0x44];
  E2BCB58 *ents;
} W2BCB58;
typedef struct 
{
  u8 pad0[0x24];
  V2BCB58 pos;
} P2BCB58;
f32 func_8011B7E0(f32, f32);
s32 setMem(void *, s32, s32);
extern s32 D_800458F0;
extern s32 D_80052770[];
extern E2BCB58 *D_8007555C;
extern W2BCB58 gCameraMotion;
extern P2BCB58 gCamera;
extern V2BCB58 *gAimTargetPos;
extern V2BCB58 *gPrevAimTargetPos;
inline static E2BCB58 *inline_fn(E2BCB58 *arg0)
{
  return arg0;
}

void update_camera_motion_aim_angles(void)
{
    float limit;
  V2BCB58 v;
  V2BCB58 d;
  f32 t;
  f32 k;
  s32 i;
  s32 n;
  s32 j;
  E2BCB58 *e;
  V2BCB58 *p;
  setMem(&v, 0, 0xC);
  i = 5;
  if (((gAimTargetPos == 0) || (gAimTargetPos != gPrevAimTargetPos)) || (D_800458F0 != 0))
  {
    e = inline_fn(&gCameraMotion.ents[i]);
    if (e->f2C != 0.0f)
    {
      e->f2C = e->f2C - (e->f2C * (*((f32 *) 0x218084)));
      e = inline_fn(&gCameraMotion.ents[i]);
      if (__builtin_fabsf(e->f2C) < (*((f32 *) 0x218088)))
      {
        e->f2C = 0.0f;
        gCameraMotion.ents[i].vel.x = 0.0f;
        gCameraMotion.ents[i].vel.y = 0.0f;
        do
        {
          gCameraMotion.ents[i].vel.z = 0.0f;
        }
        while (0);
        p = gAimTargetPos;
        goto set;
      }
    }
    else
    {
      p = gAimTargetPos;
      if (p != 0)
      {
        set:
        gPrevAimTargetPos = p;

      }
    }
  }
  else
  {
    do { do { d.x = gAimTargetPos->x - gCamera.pos.x;
    d.y = gAimTargetPos->y - gCamera.pos.y;
    d.z = gAimTargetPos->z - gCamera.pos.z;
    t = __builtin_sqrtf((d.x * d.x) + (d.z * d.z));
    limit = 0.0f; } while (0); } while (0);
    if (t != limit)
    {
      k = *((f32 *) 0x21808C);
      v.x = func_8011B7E0(-d.y, t) * k;
      if (d.z != 0.0f)
      {
        v.y = func_8011B7E0(d.x, d.z) * k;
      }
      else
      {
        v.y = (f32) ((((f64) (d.x * (*((f32 *) 0x218090)))) / __builtin_fabs((f64) d.x)) * (*((f64 *) 0x218098)));
      }
      if (v.y < (*((f32 *) 0x2180A0)))
      {
        v.y += *((f32 *) 0x2180A4);
      }
      if (v.y > (*((f32 *) 0x2180A8)))
      {
        v.y -= *((f32 *) 0x2180AC);
      }
      n = D_80052770[1];
      j = 0;
      if (n > 0)
      {
        f32 target = *(const f32 *)0x2180B0;
        f32 factor = *(const f32 *)0x2180B4;
        do
        {
          f32 f = gCameraMotion.ents[i].f2C;
          gCameraMotion.ents[i].f2C = f + ((target - f) * factor);
          j++;
        }
        while (j < n);
      }
      D_8007555C[i].vel = v;
    }
  }
}


