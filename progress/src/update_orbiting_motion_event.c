typedef struct { f32 x, y, z; } MotionVec;

typedef struct {
    s32 phase;
    MotionVec velocity;
    MotionVec fullVelocity;
    s32 ramp;
    MotionVec org;
    MotionVec rad;
    f32 yaw;
} OrbitMotion;

typedef struct {
    u8 pad00[0x18];
    MotionVec position;
    MotionVec soundSource;
    u8 pad30[0x3C];
    OrbitMotion *motion;
    u8 pad70[0xA];
    s16 trigger;
    s16 reverse;
} MotionActor;

typedef struct {
    u8 pad00[0xC];
    MotionVec velocity;
} MotionSetup;

typedef struct {
    u8 pad00[8];
    MotionActor *actor;
    MotionSetup *setup;
} MotionEvent;

extern s32 gFrameTicks;
f32 math_cos(f32);
f32 math_sin(f32);

/**
 * Runs one frame of a motion event whose sound position sweeps along a fixed
 * direction from a recorded origin: phase 0 stores the setup velocity (negated
 * when the actor is reversed) and records that origin and radius from the
 * actor's current yaw, phase 1 waits for a trigger, phases 2 and 4 ramp the
 * speed up to and back down from full over 300 steps, and phase 3 moves at full
 * speed. From phase 2 on, the sound position is placed along the recorded
 * radius by how far the actor's yaw has turned, and the actor's position is
 * wrapped back into the 0..360 range on every axis.
 */
void update_orbiting_motion_event(MotionEvent *event) {
    MotionActor *actor = event->actor;
    OrbitMotion *motion = actor->motion;
    MotionSetup *setup = event->setup;
    s32 i;
    f32 rampT, cosYaw, sinYaw;

    switch (motion->phase) {
    case 0:
        if (actor->reverse) {
            motion->fullVelocity.x = -setup->velocity.x;
            motion->fullVelocity.y = -setup->velocity.y;
            motion->fullVelocity.z = -setup->velocity.z;
        } else {
            motion->fullVelocity = setup->velocity;
        }
        if (actor->trigger == 1) {
            motion->phase = 1;
            actor->trigger = 0;
        } else {
            motion->phase = 3;
            motion->velocity = motion->fullVelocity;
        }
        cosYaw = math_cos(actor->position.y * 0.017453294f);
        sinYaw = math_sin(actor->position.y * 0.017453294f);
        motion->org.x = actor->soundSource.x - cosYaw * 256.0f;
        motion->org.z = actor->soundSource.z + sinYaw * 256.0f;
        motion->rad.x = cosYaw * 256.0f;
        motion->rad.z = sinYaw * -256.0f;
        motion->yaw = actor->position.y;
        break;
    case 1:
        if (actor->trigger == 1) {
            motion->phase = 2;
            motion->ramp = 0;
            actor->trigger = 0;
        }
        break;
    case 2:
        for (i = 0; i < gFrameTicks; i++) {
            if (motion->ramp < 300) {
                motion->ramp++;
            } else {
                motion->phase = 3;
            }
            rampT = motion->ramp * 0.0033333334f;
            motion->velocity.x = motion->fullVelocity.x * rampT;
            motion->velocity.y = motion->fullVelocity.y * rampT;
            motion->velocity.z = motion->fullVelocity.z * rampT;
            actor->position.x += motion->velocity.x;
            actor->position.y += motion->velocity.y;
            actor->position.z += motion->velocity.z;
        }
        goto orbit;
    case 3:
        actor->position.x += gFrameDelta * motion->velocity.x;
        actor->position.y += gFrameDelta * motion->velocity.y;
        actor->position.z += gFrameDelta * motion->velocity.z;
        if (actor->trigger == 1) {
            motion->phase = 4;
            motion->ramp = 300;
            actor->trigger = 0;
        }
        goto orbit;
    case 4:
        for (i = 0; i < gFrameTicks; i++) {
            if (motion->ramp != 0) {
                motion->ramp--;
            } else {
                motion->phase = 1;
            }
            rampT = motion->ramp * 0.0033333334f;
            motion->velocity.x = motion->fullVelocity.x * rampT;
            motion->velocity.y = motion->fullVelocity.y * rampT;
            motion->velocity.z = motion->fullVelocity.z * rampT;
            actor->position.x += motion->velocity.x;
            actor->position.y += motion->velocity.y;
            actor->position.z += motion->velocity.z;
        }
    orbit:
        cosYaw = math_cos((actor->position.y - motion->yaw) * 0.017453294f);
        actor->soundSource.x = motion->org.x + motion->rad.x * cosYaw;
        actor->soundSource.z = motion->org.z + motion->rad.z * cosYaw;
        break;
    }
    if (actor->position.x > 360.0f) {
        actor->position.x -= 360.0f;
    } else if (actor->position.x < 0.0f) {
        actor->position.x += 360.0f;
    }
    if (actor->position.y > 360.0f) {
        actor->position.y -= 360.0f;
    } else if (actor->position.y < 0.0f) {
        actor->position.y += 360.0f;
    }
    if (actor->position.z > 360.0f) {
        actor->position.z -= 360.0f;
    } else if (actor->position.z < 0.0f) {
        actor->position.z += 360.0f;
    }
}
