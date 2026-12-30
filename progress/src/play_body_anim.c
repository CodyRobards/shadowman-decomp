typedef struct { char pad[4]; s16 currentMotionId; char pad2[0x1C-6]; u16 flags; } Inner;
typedef struct { char pad[0x3B]; u8 actorType; char pad2[4]; u8 actorMode; char pad3[0x108-0x41]; void *soundHandle; Inner *motionState; } Obj;
extern Obj *gActor;
extern u16 gCurrentActorType;
extern void *gBody;
void start_motion();
void stop_sound();

/**
 * Starts a body animation on the current actor. If the actor's slot-2
 * motion is not already the requested one and the actor's type byte
 * matches the current actor type, it starts the motion on the body
 * (slot 2), clears bit 1 of the motion state's flags, and stops the
 * actor's sound unless its mode is 0x20 or 0x23. Returns 1 when it
 * started the motion, and 0 when the motion is already current or the
 * actor type does not match.
 */
s32 play_body_anim(s32 motionId, s32 startFrame, s32 motionArg) {
    Obj *actor = gActor;
    if (actor->motionState->currentMotionId != motionId) {
        if (actor->actorType == gCurrentActorType) {
            start_motion(gBody, actor->motionState, motionId, startFrame, motionArg, 2);
            gActor->motionState->flags &= 0xFFFD;
            actor = gActor;
            if (actor->actorMode != 0x20) {
                if (actor->actorMode == 0x23) return 1;
                if (actor->soundHandle == 0) return 1;
                stop_sound(actor->soundHandle);
                gActor->soundHandle = 0;
            }
            return 1;
        }
    }
    return 0;
}
