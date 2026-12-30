typedef struct { char pad[0x44]; u32 flags; char pad2[0x38]; f32 f80; } S8007;
extern S8007 *gActor;
extern u16 func_80276148(void);
extern f32 get_actor_yaw_difference(void);
extern void commit_actor_attack(s32);

s32 func_8026EFD4(void) {
    f32 f;
    if (func_80276148() < 5) return 0;
    f = get_actor_yaw_difference();
    if (f < *(f32 *)0x213EB0 || *(f32 *)0x213EB4 < f) {
        if (gActor->f80 < *(f32 *)0x213EB8) {
            gActor->flags |= 0x40;
            commit_actor_attack(5);
            return 1;
        }
    }
    return 0;
}

