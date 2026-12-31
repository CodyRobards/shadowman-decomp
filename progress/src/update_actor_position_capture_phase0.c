/**
 * Phase-0 step of the actor position-capture behaviour: while the capture
 * state is in phase 0, record the actor's current world position (the y/z
 * components truncated to integers, plus the full position), clear the
 * counter and advance to phase 1. The phase-2 counterpart is
 * update_actor_position_capture.
 */
void update_actor_position_capture_phase0(ActorPositionCaptureEntry *entry) {
    ActorPositionCaptureNode *actor = entry->actor;
    ActorPositionCaptureState *captureState = actor->captureState;

    if (captureState->phase == 0) {
        captureState->capturedPosY = (s32)actor->position.y;
        captureState->phase = 1;
        captureState->capturedPosZ = (s32)actor->position.z;
        captureState->counter = 0;
        captureState->savedPosition = actor->position;
    }
}
