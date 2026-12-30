typedef struct { char pad[0x3B]; u8 f3B; char pad2[0x14]; s8 idx; } S;
extern S *gActor;
extern void play_actor_anim(s16, s16);
extern u8 set_state_if_anim_done(u8);

s32 play_sequential_actor_anim_until_done(s32 arg0, s16 *arg1, u8 arg2) {
    if (gActor->idx == 0) {
        play_actor_anim(arg1[0], arg1[1]);
    }
    if (set_state_if_anim_done(gActor->f3B) == 1) {
        if (++gActor->idx == arg2) {
            gActor->idx = 0;
            return 1;
        }
        play_actor_anim(arg1[gActor->idx * 2], arg1[gActor->idx * 2 + 1]);
    }
    return 0;
}

