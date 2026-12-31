f32 random_offset(f32);
f32 random_scaled(f32);
s32 quat_rotate_vec(void *, void *, void *);
s32 quat_limit_w(void *, f32);
s32 quat_from_vectors(void *, void *, void *);
s32 vec3_normalize(void *);
s32 spawn_effect(s32, s32, s32, f32, f32, s32);
s32 finish_expired_effect(void *);
s32 play_sound_by_index(void *, s32);
s32 update_effect();
typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 w, x, y, z; } Quat;
typedef struct { char pad0[0x24]; Vec3 v24; } D75568_t;
extern D75568_t gCamera;
extern Vec3 gParticleVelBase;
extern f32 gEffectDelta;
typedef struct {
    char pad0[0x2C];
    f32 lifeTotal;
    f32 lifeRemaining;
    char pad34[0x1C];
    u8 flags;
    s8 state;
    char pad52[2];
    Vec3 position;
    char pad60[0xC];
    Vec3 direction;
    char pad78[0xC];
    Vec3 rotation;
    Vec3 rotationStep;
} S_update_fading_effect_rec;

/*
 * Update for draw_fading_effect_copies. State 0: run the common effect
 * update, advance the rotation by rotationStep, and when flags bit 1 is
 * set steer the direction toward the camera (limited turn, then scaled
 * by the factor at *(0x217BD4)+0x1C). State 1: spawn one effect at
 * position - 2*direction plus three jittered ones, then move to state 2.
 * Life then counts down by gEffectDelta; on expiry state 0 restarts with
 * 20 life (zeroed rotation, sound 0x2D) and any other state finishes.
 */
void update_fading_effect(S_update_fading_effect_rec *r) {
    Vec3 jitteredPos;
    Vec3 burstPos;
    Vec3 toCamera;
    Vec3 turnDir;
    Quat turnQuat;
    f32 headingSpeed;
    u32 i;

    if (r->state == 0) {
        update_effect();
        r->rotation.x += r->rotationStep.x;
        r->rotation.y += r->rotationStep.y;
        r->rotation.z += r->rotationStep.z;
        if (r->flags & 2) {
            toCamera.x = gCamera.v24.x - r->position.x;
            toCamera.y = gCamera.v24.y - r->position.y;
            toCamera.z = gCamera.v24.z - r->position.z;
            turnDir = r->direction;
            vec3_normalize(&turnDir);
            quat_from_vectors(&turnDir, &toCamera, &turnQuat);
            quat_limit_w(&turnQuat, 0.9992f);
            quat_rotate_vec(&turnQuat, &turnDir, &r->direction);
            headingSpeed = *(f32 *)(*(u8 **)0x217BD4 + 0x1C);
            r->direction.x *= headingSpeed;
            r->direction.y *= headingSpeed;
            r->direction.z *= headingSpeed;
        }
    } else if (r->state == 1) {
        burstPos = r->position;
        burstPos.x -= r->direction.x * 2.0f;
        burstPos.y -= r->direction.y * 2.0f;
        burstPos.z -= r->direction.z * 2.0f;
        spawn_effect(0x46, (s32)&burstPos, (s32)&gParticleVelBase, 8.0f, random_scaled(0.15f) + 0.15f, 1);
        for (i = 0; i < 3; i++) {
            jitteredPos = burstPos;
            jitteredPos.x += random_offset(75.0f);
            jitteredPos.y += random_offset(75.0f);
            jitteredPos.z += random_offset(75.0f);
            spawn_effect(0x46, (s32)&jitteredPos, (s32)&gParticleVelBase, random_scaled(4.0f) + 2.0f, random_scaled(0.45f) + 0.15f, 1);
        }
        r->state++;
    }
    r->lifeRemaining -= gEffectDelta;
    if (r->lifeRemaining <= 0.0f) {
        r->lifeRemaining = 0.0f;
    }
    if (r->lifeRemaining <= 0.0f) {
        if (r->state == 0) {
            r->rotation = gParticleVelBase;
            r->state++;
            r->lifeTotal = 20.0f;
            r->lifeRemaining = 20.0f;
            play_sound_by_index(r, 0x2D);
        } else {
            finish_expired_effect(r);
        }
    }
}
