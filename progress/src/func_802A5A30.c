typedef struct { u8 pad[0x3E]; s16 count; } S5A30;
extern S5A30 gCameraMotion;
extern char gParticleVelBase[];
s32 randomNext(void);
f32 randomScaled(f32);
s32 transform_motion_point(void *, s32, void *, void *);
s32 spawn_effect(s32, void *, void *, f32, f32, s32);
s32 spawn_scatter_particle(void *, void *, f32, f32, s32);
static inline s32 Count5A30(S5A30 *p) { return p->count; }

void func_802A5A30(void) {
    s32 sp18[4];
    f32 sp28[3];
    s32 i;
    f32 zero;

    i = 0;
    if (Count5A30(&gCameraMotion) > 0) {
        do {
            s32 r = randomNext();
            if ((r % 10) >= 5) {
                transform_motion_point(&gCameraMotion, i, gParticleVelBase, sp18);
                zero = 0.0f;
                sp28[2] = zero;
                sp28[0] = zero;
                sp28[1] = randomScaled(2.0f) + 0.5f;
                if ((randomNext() % 10) >= 5) {
                    spawn_scatter_particle(sp18, sp28, 0.9f, 15.0f, 2);
                } else {
                    spawn_effect(0x2C, sp18, sp28, randomScaled(4.0f) + 0.2f, randomScaled(0.6f) + 0.2f, 1);
                }
                if ((randomNext() % 10) >= 9) {
                    spawn_effect(0x2B, sp18, sp28, randomScaled(8.0f) + 1.4f, randomScaled(0.4f) + 0.1f, 1);
                }
            }
            i++;
        } while (i < Count5A30(&gCameraMotion));
    }
}
