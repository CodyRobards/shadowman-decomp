typedef struct {
    u8 pad0[0x94];
    u16 variant94;
    u8 pad96[8];
    s16 countdown9E;
    u8 padA0[0x10];
    f32 sizeB0;
    f32 sizeB4;
} ActorEmitterState;

typedef struct {
    u8 pad0[0x34];
    f32 matrix[3][3];
} ActorBodyMatrix;

extern ActorEmitterState *gActor;
extern ActorBodyMatrix *gBody;
extern s32 gMotionPointIndex;
extern f32 gEmitterDirection[3];
extern u8 gEmitterBasePosition[];
extern f32 gEmitterLocalPoint[3];
extern void *D_8007AF84;
extern f32 gParticleDirection[3];
extern f32 gParticleOrigin[3];

void transform_motion_point(void *arg0, s32 arg1, void *arg2, void *arg3);
void *spawn_directional_particle(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 arg5, f32 arg6, f32 arg7, s32 arg8);

typedef struct {
    f32 x, y, z;
} Vec3f;

static inline void multiply_direction_by_matrix(f32 *v, f32 m[3][3], Vec3f *out) {
    out->x = v[0] * m[0][0] + v[1] * m[0][1] + v[2] * m[0][2];
    out->y = v[0] * m[1][0] + v[1] * m[1][1] + v[2] * m[1][2];
    out->z = v[0] * m[2][0] + v[1] * m[2][1] + v[2] * m[2][2];
}

/**
 * Emits one particle of type 0x1B for the current actor: every second
 * call advances the +0x94 variant (cycling 0-3), the local emitter
 * point is transformed to world space, the emitter direction is
 * rotated by the body matrix, and the particle is spawned at that
 * origin with the actor's B0/B4 size floats. The s32 argument is
 * converted to float with the unsigned-range correction at 0x214D98.
 */
void emit_actor_motion_particle(s32 sizeValue) {
    f64 d;
    if ((s16)--gActor->countdown9E <= 0) {
        gActor->countdown9E = 2;
        gActor->variant94 = (gActor->variant94 + 1) & 3;
    }
    transform_motion_point(D_8007AF84, gMotionPointIndex, gEmitterLocalPoint, gParticleOrigin);
    multiply_direction_by_matrix(gEmitterDirection, gBody->matrix, (Vec3f *) gParticleDirection);
    spawn_directional_particle(gParticleOrigin, gParticleDirection, gEmitterBasePosition, 0x1B, gActor->variant94, gActor->sizeB4, ({ d = sizeValue; if (sizeValue < 0) { d += *(f64 *)0x214D98; } (f32)d; }), gActor->sizeB0, 0);
}
