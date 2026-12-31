extern f32 distance_sq_between_points();
extern s32 ***gTeamListHeads;

typedef struct N { struct N *next; s32 pad; struct { u8 p[0x6C]; struct { u8 q[0x48]; u32 flags; } *info; } *obj; } N;

/**
 * Returns 1 if any actor on the same team list (selected by the byte at actor+0x71 into
 * gTeamListHeads) whose info flags have bit 0x40 set is within maxDistSq (squared distance) of actor;
 * positions are read at +0x24 on both actors. Returns 0 when the list ends. The rising mechanism uses
 * it to resume rising when a flagged teammate comes close.
 */
s32 flagged_actor_within_dist(u8 *actor, f32 maxDistSq) {
    N *node = (N *)**(s32 **)((s32)gTeamListHeads + (s32)(((s8 *)actor)[0x71]) * 4);
    while (node != 0) {
        if (node->next == 0) return 0;
        if (node->obj->info->flags & 0x40) {
            if (distance_sq_between_points((u8 *)node->obj + 0x24, actor + 0x24) < maxDistSq) return 1;
        }
        node = node->next;
    }
    return 0;
}

