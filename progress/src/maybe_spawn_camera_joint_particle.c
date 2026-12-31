typedef struct { s32 x; s32 y; s32 z; } V3i;
extern V3i D_2186F8;
extern f32 D_218704;
extern f32 gWaterLevel;
extern s32 gCameraMotionJointIndex;
extern f32 gWaterSurfaceHeightFromCamera;
extern char gCameraMotion[];
extern f32 gCameraPosY;
s32 random_next(void);
s8 *set_mem(s8 *, s8, s32);
void transform_motion_point(void *, s32, void *, void *);
void *spawn_ambient_particle(s32, s32, f32);
void maybe_spawn_camera_joint_particle(s32 arg0) {
  V3i a;
  union { f32 f[3]; s32 w[3]; } b;
  if ((random_next() % arg0) == 0) {
    f32 temp;
    a = D_2186F8;
    set_mem((s8 *)&b, 0, 0xC);
    transform_motion_point(gCameraMotion, gCameraMotionJointIndex, &b, &b);
    temp = gWaterSurfaceHeightFromCamera + (gCameraPosY - b.f[1]);
    if ((temp - *(f32 *)0x218704) > 0.0f)
      spawn_ambient_particle((s32)&b, (s32)&a, gWaterLevel);
  }
}
