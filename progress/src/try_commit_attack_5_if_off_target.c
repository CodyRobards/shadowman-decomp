typedef struct { char pad[0x44]; u32 flags44; char pad2[0x38]; f32 targetDistanceSq; } ActorAttackNode;
extern ActorAttackNode *gActor;
extern u16 get_actor_weapon_stat_decile(void);
extern f32 get_actor_yaw_difference(void);
extern void commit_actor_attack(s32);

/**
 * Tries to force attack 5 when the actor is badly off target: requires
 * the weapon stat (in tenths) to be at least 5, the yaw difference to
 * the target to be outside the aim window given by the constants at
 * 0x213EB0/0x213EB4, and the squared target distance (actor +0x80) to
 * be below the limit at 0x213EB8. On success it sets flag 0x40 (which
 * makes commit_actor_attack use the alternate yaw tolerance) and
 * commits attack 5, returning 1; otherwise it returns 0. Called at
 * the end of the actor attack dispatch in update_actor_attack_or_move_to_goal_node.
 */
s32 try_commit_attack_5_if_off_target(void) {
    f32 yawDiff;
    if (get_actor_weapon_stat_decile() < 5) return 0;
    yawDiff = get_actor_yaw_difference();
    if (yawDiff < *(f32 *)0x213EB0 || *(f32 *)0x213EB4 < yawDiff) {
        if (gActor->targetDistanceSq < *(f32 *)0x213EB8) {
            gActor->flags44 |= 0x40;
            commit_actor_attack(5);
            return 1;
        }
    }
    return 0;
}
