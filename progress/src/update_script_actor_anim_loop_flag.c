/* One animation definition entry (0x38 bytes) in the current actor's
 * animState->defs table, indexed by animState->anim:
 *   loop (+0x2E) 1 when this animation loops. */
typedef struct {
    u8 pad00[0x2E];
    s16 loop;
    u8 pad30[8];
} ActorAnimDefEntry;

/* Animation state of the current actor (pointed to by gActor+0x10C):
 *   anim     (+0x04) current animation index into defs
 *   counter  (+0x16) advances as the animation plays; a drop below the
 *            previously stored value signals the animation looped
 *   flags    (+0x1C) bit 1 set when a restart/finish is pending
 *   defs     (+0x30) animation definition table */
typedef struct {
    u8 pad00[4];
    s16 anim;
    u8 pad06[0x10];
    s16 counter;
    u8 pad18[4];
    u16 flags;
    u8 pad1E[0x12];
    ActorAnimDefEntry *defs;
} ActorAnimState;

/* Current actor node as far as its animation state: animState at +0x10C. */
typedef struct {
    u8 pad00[0x10C];
    ActorAnimState *animState;
} CurrentActorAnimNode;

/* Script-actor fields tracking the current actor's animation progress:
 *   previousAnimCounter (+0x60) animState->counter seen last tick
 *   animLooped          (+0x64) set when the counter wrapped (looping
 *                               animation) or flag bit 1 was set; read
 *                               back by func_8010D988's anim-done check */
typedef struct {
    u8 pad00[0x60];
    s32 previousAnimCounter;
    s8 animLooped;
} ScriptActorAnimTracker;

extern CurrentActorAnimNode *gActor;

/**
 * Track the current actor's animation for a script actor, once per tick.
 * When the current animation loops (defs[anim].loop == 1), animLooped is
 * set if the animation counter has dropped below the value stored last
 * tick, i.e. the animation wrapped around; for a non-looping animation
 * animLooped instead mirrors anim flag bit 1. The current counter is then
 * stored as the new previous value. Callers (the script-actor tick and the
 * state-22 case in func_80282AB0) read animLooped via func_8010D988 to
 * decide whether to advance their animation state.
 */
void update_script_actor_anim_loop_flag(ScriptActorAnimTracker *actor) {
    ActorAnimState *animState;

    animState = gActor->animState;
    if (animState->defs[animState->anim].loop == 1) {
        if (animState->counter < actor->previousAnimCounter) {
            actor->animLooped = 1;
        } else {
            actor->animLooped = 0;
        }
    } else if (animState->flags & 2) {
        actor->animLooped = 1;
    } else {
        actor->animLooped = 0;
    }
    actor->previousAnimCounter = gActor->animState->counter;
}
