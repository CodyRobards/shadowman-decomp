extern void *gBody;
extern f32 gAimOrigin[3];
extern f32 gAttackAimTarget[3];
void transform_vector(f32, f32, s32, void *, void *);
void run_trace_sweep_with_mode(void *, void *, f32, s32);

/**
 * Probes clearance from the actor body (gBody) raised by heightOffset. Builds the aim origin at the
 * body position, transforms the direction vector (directionX, 0, directionZBits) by the body rotation
 * matrix at gBody+0x34 into gAttackAimTarget, adds the origin, then runs the trace sweep in mode 3.
 * Callers read a float clearance result left in $f0 by the sweep, even though this definition is
 * declared void with the third float passed in $a2.
 */
void trace_aim_probe(f32 directionX, f32 heightOffset, s32 directionZBits) {
    f32 *body = gBody;
    gAimOrigin[0] = body[0x24 / 4];
    gAimOrigin[1] = body[0x28 / 4] + heightOffset;
    gAimOrigin[2] = body[0x2C / 4];
    transform_vector(directionX, 0.0f, directionZBits, gAttackAimTarget, (char *)gBody + 0x34);
    gAttackAimTarget[1] = gAimOrigin[1];
    gAttackAimTarget[0] += gAimOrigin[0];
    gAttackAimTarget[2] += gAimOrigin[2];
    run_trace_sweep_with_mode(gAimOrigin, gAttackAimTarget, 1.0f, 3);
}

