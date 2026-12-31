typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0xC]; f32 accelX; f32 accelY; f32 accelZ; u8 pad18[0xC]; f32 damping; u8 pad28[0x10]; } AnimMoveEntry;
typedef struct { u8 pad0[4]; s16 entryIndex; u8 pad6[0x16]; s16 animFlags; u8 pad1E[0x12]; AnimMoveEntry *entries; } ActorAnim;
typedef struct { u8 pad0[0x44]; s32 actorFlags; u8 pad48[0xC4]; ActorAnim *anim; } Actor;
typedef struct { u8 pad0[0xC]; Vec vel; u8 pad18[0x1C]; u8 rotationMatrix[4]; } Camera;
typedef struct { u8 pad0[0x1C]; Vec displacement; } SweepState;
extern void transform_vector(f32, f32, f32, Vec *, void *);
extern void move_body_with_sweep_collision(void);
extern void move_actor(f32, f32, f32, s16);
extern s32 gFrameCounters[];
extern Camera *gBody;
extern SweepState *gActiveSweepState;
extern Actor *gActor;

/**
 * Advances the actor body's velocity by the current animation entry's acceleration (rotated into
 * world space by the body's matrix), damping it each substep, gFrameCounters[1] times, and
 * accumulates the total displacement. The updated velocity is stored back on the body. Unless
 * actor flag 0x10000000 is set: if flag 0x100000 is clear the actor is moved directly with
 * move_actor; otherwise the displacement is written into the active sweep state and
 * move_body_with_sweep_collision moves the body with swept collision instead.
 */
void accumulate_actor_velocity_and_move(void) {
    Vec worldAccel;
    f32 velX, velY, velZ;
    f32 displacementX, displacementY, displacementZ;
    f32 damping;
    s32 i;
    ActorAnim *anim;
    AnimMoveEntry *moveEntry;
    Camera *body;

    if (!(gActor->actorFlags & 0x10000000)) {
        displacementY = 0.0f;
        displacementX = displacementY;
        displacementZ = displacementY;
        body = gBody;
        anim = gActor->anim;
        velX = body->vel.x;
        velY = body->vel.y;
        velZ = body->vel.z;
        damping = anim->entries[anim->entryIndex].damping;
        transform_vector(anim->entries[anim->entryIndex].accelX, anim->entries[anim->entryIndex].accelY, anim->entries[anim->entryIndex].accelZ, &worldAccel, body->rotationMatrix);
        for (i = 0; i < gFrameCounters[1]; i++) {
            velX += worldAccel.x;
            velY += worldAccel.y;
            velZ += worldAccel.z;
            velX *= damping;
            velZ *= damping;
            if (gActor->anim->animFlags & 0x20) {
                velY *= damping;
            }
            displacementX += velX;
            displacementY += velY;
            displacementZ += velZ;
        }
        gBody->vel.x = velX;
        gBody->vel.y = velY;
        gBody->vel.z = velZ;
        if (!(gActor->actorFlags & 0x100000)) {
            move_actor(displacementX, displacementY, displacementZ, gActor->anim->animFlags);
        } else {
            gActiveSweepState->displacement.x = displacementX;
            gActiveSweepState->displacement.y = displacementY;
            gActiveSweepState->displacement.z = displacementZ;
            move_body_with_sweep_collision();
        }
    }
}
