typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad0[0x3E]; s16 count; } CameraMotionHeader;
typedef struct { u8 pad0[0x18]; Vec3f vel; } SwirlParticleRec;
typedef struct { u8 pad0[0x72]; u8 flags; s8 state; } SwirlParticleState;
u32 random_next(void);
void start_screen_fade(s32, s32, s32, s32, s32);
s32 screen_fade_active(void);
f32 random_offset(f32);
f32 random_scaled(f32);
void transform_motion_point();
SwirlParticleRec *spawn_swirl_particle();
void spawn_camera_mote_particle();
extern char gParticleVelBase[];
extern CameraMotionHeader gCameraMotion;
extern char gCameraPos[];

/**
 * Per-frame update of a swirl particle (called through the particle update
 * table).  On its first frame (state 0), if no screen fade is running, it
 * starts a short white fade-in and marks itself started.  While its flag
 * byte is set it then keeps seeding the effect around the camera: most
 * frames it spawns a new swirl particle at the camera position with a
 * random velocity, and for each camera-motion point it occasionally
 * spawns a drifting mote particle at the jittered point transformed from
 * that point.
 */
void update_swirl_particle(SwirlParticleState *particle) {
    Vec3f vel;
    Vec3f pos;
    u32 i;
    SwirlParticleRec *p;

    if (particle->state == 0 && !(screen_fade_active() & 0xFF)) {
        start_screen_fade(1, 0xA, 0xFF, 0xFF, 0xFF);
        particle->state = 1;
    }
    if (particle->flags != 0) {
        if ((s32)random_next() % 10 >= 2) {
            f32 r = *(f32 *)0x2160E4;
            vel.x = random_offset(r);
            vel.y = random_scaled(*(f32 *)0x2160E8);
            vel.z = random_offset(r);
            p = spawn_swirl_particle(gCameraPos, particle->flags);
            if (p != NULL) {
                p->vel = vel;
            }
        }
        i = 0;
        if (gCameraMotion.count != 0) {
            f32 a = *(f32 *)0x2160EC;
            f32 b = *(f32 *)0x2160F0;
            do {
                if ((s32)random_next() % 10 >= 6) {
                    transform_motion_point(&gCameraMotion, i, gParticleVelBase, &pos);
                    pos.x += random_offset(a);
                    pos.y += random_offset(a);
                    pos.z += random_offset(a);
                    vel.x = random_offset(b);
                    vel.z = random_offset(b);
                    vel.y = random_scaled(*(f32 *)0x2160F4);
                    spawn_camera_mote_particle(&pos, &vel);
                }
                i++;
            } while (i < gCameraMotion.count);
        }
    }
}
