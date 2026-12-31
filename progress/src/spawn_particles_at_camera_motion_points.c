typedef struct { u8 pad[0x3E]; s16 count; } S5A30;
extern S5A30 gCameraMotion;
extern char gParticleVelBase[];
s32 random_next(void);
f32 random_scaled(f32);
s32 transform_motion_point(void *, s32, void *, void *);
s32 spawn_effect(s32, void *, void *, f32, f32, s32);
s32 spawn_scatter_particle(void *, void *, f32, f32, s32);
static inline s32 Count5A30(S5A30 *p) { return p->count; }

/**
 * Random particle/effect emission along the camera motion path
 */
void spawn_particles_at_camera_motion_points(void) {
    s32 motionPos[4];
    f32 velocity[3];
    s32 pointIndex;
    f32 zero;

    pointIndex = 0;
    if (Count5A30(&gCameraMotion) > 0) {
        do {
            s32 r = random_next();
            if ((r % 10) >= 5) {
                transform_motion_point(&gCameraMotion, pointIndex, gParticleVelBase, motionPos);
                zero = 0.0f;
                velocity[2] = zero;
                velocity[0] = zero;
                velocity[1] = random_scaled(2.0f) + 0.5f;
                if ((random_next() % 10) >= 5) {
                    spawn_scatter_particle(motionPos, velocity, 0.9f, 15.0f, 2);
                } else {
                    spawn_effect(0x2C, motionPos, velocity, random_scaled(4.0f) + 0.2f, random_scaled(0.6f) + 0.2f, 1);
                }
                if ((random_next() % 10) >= 9) {
                    spawn_effect(0x2B, motionPos, velocity, random_scaled(8.0f) + 1.4f, random_scaled(0.4f) + 0.1f, 1);
                }
            }
            pointIndex++;
        } while (pointIndex < Count5A30(&gCameraMotion));
    }
}
