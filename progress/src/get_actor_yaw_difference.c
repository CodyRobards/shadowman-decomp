extern char *gActor;
extern char *gBody;

/**
 * Returns the current body yaw (gBody+0x1C) minus the actor yaw (gActor+0x84), wrapped by a full turn
 * (the ROM float constants at 0x213FD8/0x213FDC) into [0, 360). Attack/aim helpers compare it against
 * facing limits to decide whether the target is in front of the actor.
 */
f32 get_actor_yaw_difference(void) {
    f32 actorYaw = *(f32 *)(gActor + 0x84);
    f32 yawDiff = *(f32 *)(gBody + 0x1C) - actorYaw;
    if (yawDiff < 0.0f) {
        yawDiff += *(f32 *)0x213FD8;
    }
    if (*(f32 *)0x213FDC < yawDiff) {
        yawDiff -= *(f32 *)0x213FDC;
    }
    return yawDiff;
}

