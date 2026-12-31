#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 play_actor_anim(s32 animId, s32 animArg);
extern ShadowmanActorNode *gActor;

/**
 * If the current actor's flags48 bit 0x800 is set, play animation animId
 * (forwarding animArg to play_actor_anim), clear the actor's pending
 * goal node, and return 1; otherwise return 0 and do nothing. The actor
 * state machine (update_actor_combat_state, state 2) calls this with animation 9
 * and stops advancing to its target when it returns 1.
 */
s32 try_play_actor_anim_and_clear_goal_node(s32 animId, s32 animArg) {
    if ((gActor->flags48 & 0x800) != 0) {
        play_actor_anim(animId & 0xFFFF, animArg);
        gActor->pendingGoalNode = -1;
        return 1;
    }
    return 0;
}
