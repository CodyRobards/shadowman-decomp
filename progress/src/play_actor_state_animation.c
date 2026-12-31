typedef struct { u8 pad0[4]; s16 currentMotionId; } MotionState;
typedef struct { u8 pad0[0x40]; u8 actorIndex; u8 pad41[3]; s32 flags; s32 flags2; u8 pad4C[9]; s8 unk55; s8 animState; u8 pad57[0xB5]; MotionState *motionState; } Actor;
extern Actor *gActor;
s32 force_play_actor_anim(s32, s32);
void start_actor_reaction(s32);
void trigger_actor_reaction_once(void);
void noop_post_state2_anim_hook(void);
s32 lookup_actor_table_value(s32, u32);
s32 lookup_effect_kind(s32);
/**
 * Plays the animation belonging to the actor's current animState (-1, 0, 1 or 2):
 * state0AnimId/state1AnimId/state2AnimId are the motion ids for states 0/1/2 and
 * animArg is passed through to the motion starter. States 1 and 2 clear the
 * 0x08000000 flag bit first and fall back to start_actor_reaction when the wanted
 * motion is -1 or already playing; state 0 returns -1 instead when flags2 bit
 * 0x10 is set, and also returns -1 (after trigger_actor_reaction_once) for the listed actor
 * indexes when unk55 is 1. The result is the animState played, or -1 for an
 * unknown state / no animation played.
 */
s32 play_actor_state_animation(s32 state0AnimId, s32 state1AnimId, s32 state2AnimId, s32 animArg) {
    switch (gActor->animState) {
    case 0:
        if (gActor->unk55 == 1) {
            switch (gActor->actorIndex) {
            case 2:
            case 3:
            case 4:
            case 9:
            case 10:
            case 13:
            case 14:
            case 36:
            case 39:
            case 54:
            case 55:
                trigger_actor_reaction_once();
                return -1;
            }
        }
        if (state0AnimId != -1 && gActor->motionState->currentMotionId != state0AnimId) {
            if (gActor->flags2 & 0x10) {
                force_play_actor_anim(state0AnimId, animArg);
                return -1;
            }
            force_play_actor_anim(state0AnimId, animArg);
            return 0;
        }
        if (lookup_effect_kind(gActor->actorIndex) == 3) {
            trigger_actor_reaction_once();
        }
        return 0;
    case 1:
        gActor->flags &= ~0x08000000;
        if (state1AnimId != -1 && gActor->motionState->currentMotionId != state1AnimId) {
            force_play_actor_anim(state1AnimId, animArg);
        } else {
            start_actor_reaction(state1AnimId);
        }
        return 1;
    case 2:
        gActor->flags &= ~0x08000000;
        if (state2AnimId != -1 && gActor->motionState->currentMotionId != state2AnimId) {
            force_play_actor_anim(state2AnimId, animArg);
        } else {
            start_actor_reaction(state2AnimId);
        }
        switch (lookup_actor_table_value(gActor->actorIndex, gActor->animState)) {
        case 5:
        case 6:
            noop_post_state2_anim_hook();
            break;
        }
        return 2;
    case -1:
    default:
        return -1;
    }
}
