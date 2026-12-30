typedef struct { f32 x, y, z; } Vec290C;
typedef struct { u8 pad0[0x24]; Vec290C pos; u8 pad30[0x10]; } Node290C;
typedef struct { u8 pad0[0x3E]; s16 count; Node290C *nodes; } Skel290C;
typedef struct { u8 pad0[0x44]; s32 flags; u8 pad48[0x10C - 0x48]; Skel290C *skel; } Obj290C;
typedef struct { u8 pad0[0x12]; u16 radius; } Shape290C;
typedef struct { Vec290C pos; u8 padC[0x64 - 0xC]; Shape290C *shape; u8 pad68[4]; Obj290C *obj; } Actor290C;
typedef struct { u8 pad0[8]; Actor290C *actor; } Arg290C;
s32 segment_point_within_radius(Vec290C *a, Vec290C *b, f32 r1, Vec290C *p, f32 r2);
extern s8 gAimSweepHitSkeleton;
extern Obj290C *gActor;
extern Vec290C gAimSweepStart;
extern Vec290C gAimTargetPoint;
extern Vec290C gAimSweepEnd;

/**
 * Aim-sweep callback dispatched over flagged objects during update_aim_sweep_and_marker. If the
 * actor's object has flag 0x08000000 and the actor is within radius of the aim sweep, it scans the
 * skeleton node positions: a node within 16 units of the sweep becomes gAimTargetPoint and sets
 * gAimSweepHitSkeleton, which the marker drawing then reads.
 */
void aim_check_actor_skeleton_for_target(Arg290C *arg0) {
    Actor290C *actor = arg0->actor;
    Obj290C *obj;
    Skel290C *skel;
    Node290C *node;
    Vec290C pos;
    u16 nodeIndex;

    if (actor != NULL) {
        obj = actor->obj;
        gActor = obj;
        if (obj->flags & 0x08000000) {
            if (segment_point_within_radius(&gAimSweepStart, &gAimSweepEnd, 2.0f, &actor->pos, actor->shape->radius)) {
                skel = obj->skel;
                if (skel == NULL) {
                    gAimSweepHitSkeleton = 1;
                    return;
                }
                node = skel->nodes;
                for (nodeIndex = 0; nodeIndex < skel->count; nodeIndex++) {
                    pos.x = node->pos.x;
                    pos.y = node->pos.y;
                    pos.z = node->pos.z;
                    if (segment_point_within_radius(&gAimSweepStart, &gAimSweepEnd, 2.0f, &pos, 16.0f)) {
                        gAimTargetPoint = pos;
                        gAimSweepHitSkeleton = 1;
                    } else {
                        node++;
                    }
                }
            }
        }
    }
}
