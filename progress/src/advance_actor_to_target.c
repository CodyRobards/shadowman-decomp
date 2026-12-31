extern char gFrameTicks[];
s32 play_sound(s32, void *, s32);
s32 point_in_trigger_volume(f32, f32, s32);
s32 retire_actor(void *);
s32 dispatch_flagged_callbacks(s32, void *);
s32 register_actor_spawn(void *, s32);
extern s32 D_24AB48;
extern s32 gFrameCounters;
extern f32 gTriggerVolumeBound;
extern s32 gWantedActorId;
extern f32 gFrameDelta;
/**
 * Step an actor's vertical movement toward a trigger volume.
 *
 * On the first step (state age 0) the actor's current position is saved
 * and nothing else happens. Afterwards the age advances by the frame
 * tick count; once it reaches 6, the actor's vertical step is reduced
 * by the frame delta and added to its y position each step. If the new
 * position lies in a trigger volume past that volume's bound, or the
 * age reaches 0x12D (301) ticks, the saved position is restored, the
 * spawn is re-registered and the entry is retired (the trigger-volume
 * exit also plays sound 0x151 at the restored position). Actors with
 * ids 0x3A/0x3B additionally dispatch the mode-2 flagged callbacks for
 * wanted actor id 0x39 before moving.
 *
 * Note: point_in_trigger_volume's third argument is passed as the raw
 * s32 bits of position.z; the callee moves $a2 into an FPU register
 * (mtc1), so this must not be "fixed" to a float argument.
 */
void advance_actor_to_target(ActorAdvanceEntry *entry) {
    ActorAdvanceNode *actor;
    ActorAdvanceState *state;
    s32 age, newAge;
    f32 newVerticalStep, newY;
    actor = entry->actor;
    state = actor->advanceState;
    age = state->age;
    if (age == 0) {
        state->savedPosition = actor->position;
        return;
    }
    newAge = age + *(s32 *)gFrameTicks;
    state->age = newAge;
    if (newAge >= 6) {
        if ((u32)(entry->actorId - 0x3A) < 2U) {
            gWantedActorId = 0x39;
            dispatch_flagged_callbacks(2, &D_24AB48);
        }
        {
        f32 frameDelta = gFrameDelta;
        f32 currentY = actor->position.y;
        newVerticalStep = actor->verticalStep - frameDelta;
        newY = currentY + newVerticalStep;
        }
        actor->verticalStep = newVerticalStep;
        actor->position.y = newY;
        if ((point_in_trigger_volume(actor->position.x, newY, *(s32 *)&actor->position.z) != 0) && (actor->position.y < gTriggerVolumeBound)) {
            actor->position = state->savedPosition;
            register_actor_spawn(actor, 0);
            play_sound(0x151, &actor->position, 0);
            retire_actor(entry);
        }
    }
    if (state->age >= 0x12D) {
        actor->position = state->savedPosition;
        register_actor_spawn(actor, 0);
        retire_actor(entry);
    }
}
