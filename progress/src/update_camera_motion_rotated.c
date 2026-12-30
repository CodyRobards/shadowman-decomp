typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3_673F0;
typedef struct 
{
  u8 pad0[0xC];
  f32 unkC;
  f32 unk10;
  f32 unk14;
  u8 pad18[0xC];
  f32 unk24;
  u8 pad28[0x10];
} Row_673F0;
typedef struct 
{
  u8 pad0[4];
  s16 unk4;
  u8 pad6[0x2A];
  Row_673F0 *unk30;
} S75518_673F0;
typedef struct 
{
  u8 pad0[0x18];
  f32 unk18;
  f32 unk1C;
} S75568_673F0;
typedef struct 
{
  u8 pad0[0x1C];
  Vec3_673F0 unk1C;
} S453D8_673F0;
typedef struct 
{
  u8 pad0[0xC];
  Vec3_673F0 vel;
} Obj_673F0;
typedef struct 
{
  u8 pad[0x10];
  f32 dt;
} S74BB0_673F0;
extern f32 gFrameDelta;
extern S75518_673F0 gCameraMotion;
extern S75568_673F0 gCamera;
extern S453D8_673F0 gCameraSweep;
extern Vec3_673F0 gExternalMotion;
extern Vec3_673F0 gMotionImpulse;
extern f32 gYawMatrix[];
extern f32 gRotMatrix[];
extern struct { s32 value; } gMotionAccum;
f32 powf(f32, f32);
void set_matrix_rot_x(f32);
void buildYawMatrix(f32);
void multiply_3x4_matrices(f32 *, f32 *, f32 *);
void transformVector(f32, f32, f32, Vec3_673F0 *, f32 *);
inline static void scale673F0(Vec3_673F0 *v, f32 s)
{
  v->x *= s;
  v->y *= s;
  v->z *= s;
}

inline static void add673F0(Vec3_673F0 *v)
{
  gCameraSweep.unk1C.x += v->x;
  gCameraSweep.unk1C.y += v->y;
  gCameraSweep.unk1C.z += v->z;
}

inline static f32 weight673F0(f32 t, f32 decay)
{
  if (t == (1.0f))
  {
    return 1.0f;
  }
  return (t * ((1.0f) - decay)) / ((1.0f) - t);
}

static inline void setscale(Vec3_673F0 *o, Vec3_673F0 *a, f32 s) { o->x = a->x * s; o->y = a->y * s; o->z = a->z * s; }
static inline void addv(Vec3_673F0 *o, Vec3_673F0 *a) { o->x += a->x; o->y += a->y; o->z += a->z; }
void update_camera_motion_rotated(Obj_673F0 *obj)
{
  Vec3_673F0 dir;
  f32 mtx[12];
  f32 x, y, z;
  Row_673F0 *row;
  f32 decay, s;
  x = obj->vel.x;
  y = obj->vel.y;
  z = obj->vel.z;
  row = (Row_673F0 *)(gCameraMotion.unk4 * sizeof(Row_673F0) + (s32)gCameraMotion.unk30);

  decay = powf(row->unk24, gFrameDelta);
  set_matrix_rot_x(gCamera.unk18);
  buildYawMatrix(gCamera.unk1C);
  multiply_3x4_matrices(gYawMatrix, gRotMatrix, mtx);
  transformVector(row->unkC, row->unk10, row->unk14, &dir, mtx);
  s = weight673F0(row->unk24, decay);
  x = x * decay + s * dir.x;
  y = y * decay + s * dir.y;
  z = z * decay + s * dir.z;
  gMotionAccum.value = 0;
  obj->vel.x = x;
  obj->vel.y = y;
  obj->vel.z = z;
  gCameraSweep.unk1C.x = obj->vel.x * gFrameDelta;
  gCameraSweep.unk1C.y = obj->vel.y * gFrameDelta;
  gCameraSweep.unk1C.z = obj->vel.z * gFrameDelta;
  gExternalMotion.x *= 0.8f;
  gExternalMotion.y *= 0.8f;
  gExternalMotion.z *= 0.8f;
  gCameraSweep.unk1C.x += gExternalMotion.x;
  gCameraSweep.unk1C.y += gExternalMotion.y;
  gCameraSweep.unk1C.z += gExternalMotion.z;
  gCameraSweep.unk1C.x += gMotionImpulse.x;
  gCameraSweep.unk1C.y += gMotionImpulse.y;
  gCameraSweep.unk1C.z += gMotionImpulse.z;
  gMotionImpulse.x = 0.0f;
  gMotionImpulse.y = 0.0f;
  gMotionImpulse.z = 0.0f;
}
