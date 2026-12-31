void transform_vector(f32, f32, f32, f32 *, void *);
double fabs(double);
void update_object_rotation_matrix(void *);

/* Actor body object (gBody): velocity at +0x0C, rotation angles at +0x18,
 * position (the rotation matrix's translation) at +0x24, scale at +0x30 and
 * the 3x3 rotation matrix built from the angles at +0x34. */
typedef struct {
    u8 pad00[0xC];
    f32 velX, velY, velZ;
    u8 pad18[0xC];
    f32 posX, posY, posZ;
    f32 scale;
    f32 matrix[9];
} MoveBody;

/* Actor state (gActor): target point at +0x70, movement state at +0x9E
 * (4 = slow variant), forward speed at +0xB0 and side speed at +0xB4. */
typedef struct {
    u8 pad00[0x70];
    f32 targetX, targetY, targetZ;
    u8 pad7C[0x9E - 0x7C];
    s16 state;
    u8 padA0[0xB0 - 0xA0];
    f32 forwardSpeed;
    f32 sideSpeed;
} MoveActorState;

extern MoveBody *gBody;
extern MoveActorState *gActor;
extern s32 gFrameTicks;

/**
 * Move the actor body toward its target for this frame. Refreshes the
 * body's rotation matrix, then works out a step direction from the
 * forward speed (and a side speed, signed by whether the target is
 * below the body, when the target height differs by at least 100),
 * transforms it by the body matrix, and integrates it into the body
 * velocity over gFrameTicks damped sub-steps, adding the accumulated
 * velocity to the body position.
 */
void update_body_movement_toward_target(void)
{
    f32 dir[3];
    f32 velX, velY, velZ;
    f32 dispX, dispY, dispZ;
    f32 side;
    f32 speed;
    f32 i;
    f32 damping;

    velX = gBody->velX;
    velY = gBody->velY;
    velZ = gBody->velZ;
    update_object_rotation_matrix(gBody);
    side = 0.0f;
    speed = gActor->forwardSpeed;
    {
        f32 sideSpeed = gActor->sideSpeed;
        if (!(fabs(gBody->posY - gActor->targetY) < 100.0)) {
            side = sideSpeed;
            if (gActor->targetY < gBody->posY) {
                side = -side;
            }
        }
    }
    if (gActor->state == 4) {
        speed = gActor->forwardSpeed * 0.1f;
    }
    transform_vector(0.0f, side, speed, dir, gBody->matrix);
    dispX = 0.0f; dispY = 0.0f; dispZ = 0.0f;
    damping = 0.93f;
    velX += dir[0]; velY += dir[1]; velZ += dir[2];
    for (i = 0.0f; i < gFrameTicks; i += 1.0f) { velX += dir[0]; velX *= damping; dispX += velX; velY += dir[1]; velZ += dir[2]; velZ *= damping; velY *= damping; dispY += velY; dispZ += velZ; }
    gBody->velX = velX;
    gBody->velY = velY;
    gBody->velZ = velZ;
    gBody->posX += dispX;
    gBody->posY += dispY;
    gBody->posZ += dispZ;
}
