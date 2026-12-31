typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s32 bone[3]; } Bones;
typedef struct { u8 pad0[0xC]; Vec3f vel; u8 pad18[0xC]; Vec3f pos; } Player;
f32 random_offset(f32);
f32 random_scaled(f32);
void transform_motion_point(void *, s32, Vec3f *, Vec3f *);
void spawn_ambient_particle(Vec3f *, Vec3f *, s32);
extern s32 gWaterLevel;
extern s32 D_80072BD4;
extern s32 D_80072BD8;
extern s32 gCameraMotionJointIndex;
extern f32 gWaterSurfaceHeightFromCamera;
extern s32 gCameraMotion;
extern Player gCamera;

/**
 * Spawns ambient particles around three camera-motion joints (the requested count split evenly between
 * them; the camera update passes 5, giving one per joint). For each joint far enough below the camera,
 * particles spawn at the joint's world position jittered by up to 0.64 units, with velocities scaled
 * from the camera velocity, tagged with gWaterLevel.
 */
void spawn_camera_joint_particles(u32 count) {
    Vec3f pos;
    Vec3f vel;
    Vec3f offset;
    Vec3f joint;
    s32 bones[3] = { D_80072BD4, D_80072BD8, gCameraMotionJointIndex };
    u32 n = 3;
    u32 each = count / n;
    u32 i, j;

    for (i = 0; i < n; i++) {
        offset.x = offset.y = offset.z = 0.0f;
        transform_motion_point(&gCameraMotion, bones[i], &offset, &joint);
        if (gWaterSurfaceHeightFromCamera + (gCamera.pos.y - joint.y) - 93.0f > 0.0f) {
            for (j = 0; j < each; j++) {
                pos.x = joint.x + random_offset(0.64f);
                pos.y = joint.y + random_offset(0.64f);
                pos.z = joint.z + random_offset(0.64f);
                vel.x = gCamera.vel.x * random_scaled(1.0f);
                vel.y = gCamera.vel.y * random_scaled(1.0f);
                vel.z = gCamera.vel.z * random_scaled(1.0f);
                spawn_ambient_particle(&pos, &vel, gWaterLevel);
            }
        }
    }
}
