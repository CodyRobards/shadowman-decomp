typedef struct { u8 pad0[4]; s16 id; u8 pad6[0x16]; u16 flags; } Inner;
typedef struct { u8 pad[0x10C]; Inner *inner; } Outer;
extern Outer *gActor;
extern u8 play_actor_anim(s32, s32);

/**
 * Starts one of a pair of actor animations at the given rate. If the current animation id (the Inner
 * at gActor+0x10C, id at +4) is neither firstAnimId nor secondAnimId, it plays firstAnimId. Otherwise
 * it masks the current animation's flags word (+0x1C) down to bit 1: if that bit was clear, or the
 * second animation is already playing, it returns 0 without starting anything; if the first animation
 * is playing and the bit was set, it plays secondAnimId instead. Returns play_actor_anim's result when
 * one is started.
 */
u8 try_play_actor_anim_pair(s32 firstAnimId, s32 secondAnimId, s32 animRate) {
    Inner *currentAnim;
    if (gActor->inner->id != firstAnimId && gActor->inner->id != secondAnimId) {
        return play_actor_anim(firstAnimId, animRate);
    }
    currentAnim = gActor->inner;
    currentAnim->flags &= 2;
    if (currentAnim->flags == 0) return 0;
    if (gActor->inner->id == secondAnimId) return 0;
    return play_actor_anim(secondAnimId, animRate);
}

