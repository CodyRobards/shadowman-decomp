extern void *gBody;
void transform_vector(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, void *arg4);

/**
 * Transforms a 10-unit forward step by the actor body's rotation matrix at gBody+0x34, stores it as
 * the body's facing/velocity vector at +0x0C, and advances the body position at +0x24 by that step.
 */
void move_actor_forward(void) {
    f32 forwardStep[3];
    transform_vector(0.0f, 0.0f, 10.0f, forwardStep, (u8 *)gBody + 0x34);
    *(f32 *)((u8 *)gBody + 0xC) = forwardStep[0];
    *(f32 *)((u8 *)gBody + 0x10) = forwardStep[1];
    *(f32 *)((u8 *)gBody + 0x14) = forwardStep[2];
    *(f32 *)((u8 *)gBody + 0x24) = *(f32 *)((u8 *)gBody + 0x24) + forwardStep[0];
    *(f32 *)((u8 *)gBody + 0x28) = *(f32 *)((u8 *)gBody + 0x28) + forwardStep[1];
    *(f32 *)((u8 *)gBody + 0x2C) = *(f32 *)((u8 *)gBody + 0x2C) + forwardStep[2];
}

