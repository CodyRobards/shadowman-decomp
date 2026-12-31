/* Partial view of gActor (full type Rec in the shared header) covering
 * only the fields this function touches: the action flags at +0x44/+0x48,
 * the action sub-state byte at +0x54 (the caller writes 0xA to it in some
 * states), the yaw target at +0x6C (-1.0f = no target), and the four
 * action timer words at +0xB4/+0xB8/+0xC0/+0xC8 that func_80289A40 counts
 * down by the frame delta. */
typedef struct { u8 pad0[0x44]; s32 flags; s32 flags2; u8 pad4C[8]; u8 actionSubState; u8 pad55[0x17]; f32 targetYaw; u8 pad70[0x44]; s32 timerB4; s32 timerB8; s32 padBC; s32 timerC0; s32 padC4; s32 timerC8; } PlayerActionState;
extern PlayerActionState *gActor;
void turn_body_yaw(f32);

/**
 * Resets the actor's action state (called by func_80289A40 when a weapon
 * action starts): stops the current action timers, clears the sub-state
 * byte and the yaw target, reconfigures the action flags (dropping
 * 0x400/0x10000/0x10/0x40000/0x1000000, setting 0x80 and 0x8000002, and
 * setting 0x1000 in the second flags word), then turns the body around.
 */
void reset_actor_action_state(void) {
 gActor->flags &= ~0x400;
 gActor->timerB4 = 0; gActor->timerB8 = 0; gActor->timerC0 = 0; gActor->timerC8 = 0;
 gActor->targetYaw = -1.0f;
 gActor->actionSubState = 0;
 gActor->flags |= 0x80;
 gActor->flags &= ~0x10000;
 gActor->flags &= ~0x10;
 gActor->flags |= 0x8000002;
 gActor->flags &= ~0x40000;
 gActor->flags2 |= 0x1000;
 gActor->flags &= ~0x1000000;
 turn_body_yaw(180.0f);
}
