typedef struct { char pad[0x3B]; u8 actorState; char pad2[0x14]; s8 animStep; } ActorAnimPlayer;
extern ActorAnimPlayer *gActor;
extern void play_actor_anim(s16, s16);
extern u8 set_state_if_anim_done(u8);

/**
 * Steps an actor through a table of animation pairs (anim, arg) in
 * order. The current step index is kept in gActor->animStep: step 0
 * starts the first pair, and each time set_state_if_anim_done()
 * reports the current animation finished, the index advances and the
 * next pair starts. Returns 1 (and resets the index to 0) when the
 * last of pairCount pairs finishes, otherwise 0. Used for the
 * multi-part attack animation in state 2 of the actor update.
 */
s32 play_sequential_actor_anim_until_done(s32 unused, s16 *animPairs, u8 pairCount) {
    if (gActor->animStep == 0) {
        play_actor_anim(animPairs[0], animPairs[1]);
    }
    if (set_state_if_anim_done(gActor->actorState) == 1) {
        if (++gActor->animStep == pairCount) {
            gActor->animStep = 0;
            return 1;
        }
        play_actor_anim(animPairs[gActor->animStep * 2], animPairs[gActor->animStep * 2 + 1]);
    }
    return 0;
}
