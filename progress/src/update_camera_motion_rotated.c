typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} MotionVec673F0;
typedef struct
{
  u8 pad0[0xC];
  MotionVec673F0 motion;
  u8 pad18[0xC];
  f32 factor;
  u8 pad28[0x10];
} MotionEntry673F0;
typedef struct
{
  u8 pad0[4];
  s16 index;
  u8 pad6[0x2A];
  MotionEntry673F0 *entries;
} MotionPlayer673F0;
typedef struct
{
  u8 pad0[0x18];
  f32 pitch;
  f32 yaw;
} CameraAngles673F0;
typedef struct
{
  u8 pad0[0x1C];
  MotionVec673F0 velocity;
} MotionOutput673F0;
typedef struct
{
  u8 pad0[0xC];
  MotionVec673F0 velocity;
} MotionObject673F0;
typedef struct
{
  s32 ticks;
} MotionAccum673F0;
extern f32 gFrameDelta;
extern MotionPlayer673F0 gCameraMotion;
extern CameraAngles673F0 gCamera;
extern MotionOutput673F0 gCameraSweep;
extern MotionVec673F0 gExternalMotion;
extern MotionVec673F0 gMotionImpulse;
extern f32 gYawMatrix[];
extern f32 gRotMatrix[];
extern MotionAccum673F0 gMotionAccum;
f32 powf(f32, f32);
void set_matrix_rot_x(f32);
void build_yaw_matrix(f32);
void multiply_3x4_matrices(f32 *, f32 *, f32 *);
void transform_vector(f32, f32, f32, MotionVec673F0 *, f32 *);

inline static f32 blend_weight(f32 t, f32 decay)
{
  if (t == (1.0f))
  {
    return 1.0f;
  }
  return (t * ((1.0f) - decay)) / ((1.0f) - t);
}

/**
 * Alternate camera-motion update, used instead of update_camera_motion when
 * the 0x100 camera-motion mode bit is set. The current motion entry is first
 * rotated by the camera's pitch and yaw, then blended into the camera
 * velocity with the same exponential decay as elsewhere. The frame motion
 * (velocity, plus the once-decayed external motion and the one-frame impulse)
 * is written to gCameraSweep and the impulse is cleared.
 */
void update_camera_motion_rotated(MotionObject673F0 *obj)
{
  MotionVec673F0 worldMotion;
  f32 combinedMatrix[12];
  f32 x, y, z;
  MotionEntry673F0 *entry;
  f32 decay, amount;
  x = obj->velocity.x;
  y = obj->velocity.y;
  z = obj->velocity.z;
  entry = (MotionEntry673F0 *)(gCameraMotion.index * sizeof(MotionEntry673F0) + (s32)gCameraMotion.entries);

  decay = powf(entry->factor, gFrameDelta);
  set_matrix_rot_x(gCamera.pitch);
  build_yaw_matrix(gCamera.yaw);
  multiply_3x4_matrices(gYawMatrix, gRotMatrix, combinedMatrix);
  transform_vector(entry->motion.x, entry->motion.y, entry->motion.z, &worldMotion, combinedMatrix);
  amount = blend_weight(entry->factor, decay);
  x = x * decay + amount * worldMotion.x;
  y = y * decay + amount * worldMotion.y;
  z = z * decay + amount * worldMotion.z;
  gMotionAccum.ticks = 0;
  obj->velocity.x = x;
  obj->velocity.y = y;
  obj->velocity.z = z;
  gCameraSweep.velocity.x = obj->velocity.x * gFrameDelta;
  gCameraSweep.velocity.y = obj->velocity.y * gFrameDelta;
  gCameraSweep.velocity.z = obj->velocity.z * gFrameDelta;
  gExternalMotion.x *= 0.8f;
  gExternalMotion.y *= 0.8f;
  gExternalMotion.z *= 0.8f;
  gCameraSweep.velocity.x += gExternalMotion.x;
  gCameraSweep.velocity.y += gExternalMotion.y;
  gCameraSweep.velocity.z += gExternalMotion.z;
  gCameraSweep.velocity.x += gMotionImpulse.x;
  gCameraSweep.velocity.y += gMotionImpulse.y;
  gCameraSweep.velocity.z += gMotionImpulse.z;
  gMotionImpulse.x = 0.0f;
  gMotionImpulse.y = 0.0f;
  gMotionImpulse.z = 0.0f;
}
