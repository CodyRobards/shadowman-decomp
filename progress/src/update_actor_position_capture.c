/**
 * Position-capture step of an actor behaviour: when the behaviour is in
 * phase 2, record the actor's current world position in its capture state
 * (the y/z components truncated to integers, plus the full position),
 * clear the phase counter and advance to phase 3.
 */
void update_actor_position_capture(ActorPositionCaptureEntry *entry) {
    ActorPositionCaptureNode *actor = entry->actor;
    ActorPositionCaptureState *captureState = actor->captureState;

    if (captureState->phase == 2) {
        captureState->capturedPosY = (s32)actor->position.y;
        captureState->capturedPosZ = (s32)actor->position.z;
        captureState->phase = 3;
        captureState->counter = 0;
        captureState->savedPosition = actor->position;
    }
}
