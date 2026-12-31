void turn_body_yaw_scaled(f32);
void normalize_vec(f32 *);
extern void *gBody;

/**
 * Used by script command 12: computes the horizontal distance from the body to the actor's target
 * point (+0x30/+0x38) and returns 1 when the squared distance is below rangeSq, signalling arrival.
 * Otherwise it normalises the direction to the target, dots it with the actor's facing/velocity
 * (+0x10/+0x18), and turns the body yaw by the scaled step at 0x102000 (negated when the dot is below
 * the lower threshold), returning 0.
 */
s32 turn_body_toward_target_point_until_in_range(u8 *actor, f32 rangeSq) {
    f32 direction[3];
    f32 dx;
    f32 dz;
    f32 facingDot;
    f32 turnStep;

    dx = *(f32 *)(actor + 0x30) - *(f32 *)((u8 *)gBody + 0x24);
    direction[1] = 0.0f;
    direction[0] = dx;
    dz = *(f32 *)(actor + 0x38) - *(f32 *)((u8 *)gBody + 0x2C);
    direction[2] = dz;
    if ((dx * dx + dz * dz) < rangeSq) {
        return 1;
    }
    normalize_vec(direction);
    facingDot = *(f32 *)(actor + 0x10) * direction[0] + *(f32 *)(actor + 0x18) * direction[2];
    turnStep = *(f32 *)0x102000;
    if (*(f32 *)0x101FFC < facingDot) {
        turn_body_yaw_scaled(turnStep);
        return 0;
    }
    if (facingDot < *(f32 *)0x102004) {
        turn_body_yaw_scaled(-turnStep);
    }
    return 0;
}

