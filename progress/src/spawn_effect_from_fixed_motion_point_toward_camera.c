typedef struct { f32 x, y, z; } V3;
void transformVector(f32, f32, f32, V3 *, void *);
s32 transform_motion_point();
s32 spawn_effect_at();
extern s32 D_217BCC;
extern char *gBody;
extern char gCamera[];
extern s32 D_8007AF84;
extern char *gActor;
void spawn_effect_from_fixed_motion_point_toward_camera(void)
{
  V3 out;
  V3 off;
  V3 delta;
  V3 zero;
  V3 res;
  f32 k;
  char *base;

  off.x = 0.0f;
  off.y = *(f32 *)(gBody + 0x1C) - *(f32 *)0x215424;
  off.z = 0.0f;
  {
    f32 z = off.x;
    zero.x = zero.y = zero.z = z;
    transform_motion_point(D_8007AF84, 0xF, &zero, &res);
    k = *(f32 *)0x215428;
    transformVector(z, z, k, &out, gBody + 0x34);
  }
  base = gCamera;
  delta.x = *(f32 *)(base + 0x24) - *(f32 *)(gBody + 0x24);
  delta.y = *(f32 *)(base + 0x28) - *(f32 *)(gBody + 0x28) - k;
  delta.z = *(f32 *)(base + 0x2C) - *(f32 *)(gBody + 0x2C);
  spawn_effect_at(&res, &delta, &D_217BCC, 0, 1, *(u8 *)(gActor + 0x40));
}

