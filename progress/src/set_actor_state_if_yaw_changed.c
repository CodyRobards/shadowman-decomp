extern s32 set_actor_state(s32);
extern f32 absolute_yaw_difference(f32, f32);
extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;

/**
 * If the actor body's current yaw (gBody rotation) differs from the yaw saved on the actor node
 * (gActor+0x2C) by at least yawChangeThreshold degrees, sets the actor state to newState (low byte)
 * and returns 1; otherwise returns 0 without changing state.
 */
s32 set_actor_state_if_yaw_changed(f32 yawChangeThreshold, s32 newState) {
    f32 savedYaw = (f32) gActor->savedYaw;
    if (yawChangeThreshold <= absolute_yaw_difference(gBody->rotation[1], savedYaw)) {
        set_actor_state(newState & 0xFF);
        return 1;
    }
    return 0;
}
