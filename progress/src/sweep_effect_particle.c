typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad00[0x78]; s32 f78; u8 pad7C[4]; Vec3f f80; s32 f8C; s32 f90; } T_8006A510;
typedef struct { u8 pad00[0x14]; f32 f14; } T_8007DB78;
typedef struct { f32 cx, cy; } Pair;
typedef struct { Vec3f pos; u8 pad0C[0xC]; Vec3f vel; u8 pad24[0x24]; void *f48; u8 pad4C[8]; f32 f54; } Obj;
void setup_face_plane(s32);
f32 trace_sweep(Vec3f *, Vec3f *, f32);
s32 reset_particle_on_impact(Obj *, s32);
s32 set_active_model(s32, s32, s32);
extern s32 gActiveModelId;
extern Vec3f gParticleVelBase;
extern s32 gFallingParticleTag;
extern s32 gObjectList;
extern s32 gActiveModel;
extern s32 gTraceMode;
extern f32 D_8005EA40;
extern f32 D_8005EA44;
extern f32 D_8005EA48;
extern f32 D_8005EA4C;
extern Vec3f gEffectFrameTimes;
extern T_8006A510 gSweepState;
extern T_8007DB78 gEffectState;

static inline u8 nonzero(Vec3f *v) {
    u8 r = 1;
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) r = 0;
    return r;
}

/* Sweeps a particle along its velocity; on a face hit, snaps it to the hit point and reflects its velocity scaled by bounceScale. Returns 0 after a hit, otherwise whether the particle was moving. */
s32 sweep_effect_particle(Obj *particle, f32 bounceScale)
{
    Vec3f from;
    Vec3f to;
    Vec3f velocity;
    Vec3f reflected;
    f32 matrixC, matrixK;
    u8 moving = 1;

    if (particle->vel.x == 0.0f && particle->vel.y == 0.0f && particle->vel.z == 0.0f) {
        moving = 0;
    }
    if (moving) {
        to = particle->pos;
        from = to;
        to.x += particle->vel.x * gEffectFrameTimes.y;
        to.y += particle->vel.y * gEffectFrameTimes.y;
        to.z += particle->vel.z * gEffectFrameTimes.y;
        if (set_active_model(gObjectList, gActiveModelId, 0) == 0) {
            return;
        }
        gTraceMode = 1;
        trace_sweep(&from, &to, 4.0f);
        if (gSweepState.f78 == 1) {
            particle->pos.x = gSweepState.f80.x;
            particle->pos.y = gSweepState.f80.y;
            particle->pos.z = gSweepState.f80.z;
            if (to.y <= gSweepState.f80.y) {
                particle->vel = gParticleVelBase;
                return 0;
            }
            gActiveModel = gSweepState.f8C;
            setup_face_plane(gSweepState.f90);
            matrixC = D_8005EA44;
            velocity = particle->vel;
            matrixK = D_8005EA40;
            reflected.x = velocity.x * matrixC + velocity.z * -D_8005EA4C;
            reflected.y = velocity.y * matrixK + (velocity.x * D_8005EA4C + velocity.z * matrixC) * -D_8005EA48;
            reflected.z = velocity.y * D_8005EA48 + (velocity.x * D_8005EA4C + velocity.z * matrixC) * matrixK;
            reflected.y = -reflected.y;
            velocity.x = reflected.x * matrixC + (reflected.y * -D_8005EA48 + reflected.z * matrixK) * D_8005EA4C;
            velocity.y = reflected.y * matrixK + reflected.z * D_8005EA48;
            velocity.z = reflected.x * -D_8005EA4C + (reflected.y * -D_8005EA48 + reflected.z * matrixK) * matrixC;
            particle->vel.x = velocity.x * bounceScale;
            particle->vel.y = velocity.y * bounceScale;
            particle->vel.z = velocity.z * bounceScale;
            if (particle->f48 == &gFallingParticleTag) {
                reset_particle_on_impact(particle, 0);
            }
            return 0;
        }
    }
    if (particle->f54 != 0.0f) {
        particle->pos.x += particle->vel.x * gEffectFrameTimes.y;
    }
    particle->pos.y += particle->vel.y * gEffectState.f14;
    particle->pos.z += particle->vel.z * gEffectState.f14;
    return moving;
}
