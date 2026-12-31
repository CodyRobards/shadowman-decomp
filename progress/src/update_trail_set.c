f32 random_scaled(f32);
void build_euler_rotation_matrix(void *, void *);

/* A 3-float vector: a trail point, or a spin/angle/offset triple. */
typedef struct { f32 x, y, z; } TrailVec;

/* One arm of the trail effect: a 30-slot ring of trail points and their stored
 * velocities, plus the arm's spin (added to its angle every frame), its current
 * euler angle, the tip position that the rotation computes from offset, and the
 * unrotated offset it rotates. */
typedef struct {
    TrailVec trail[30];
    TrailVec vel[30];
    TrailVec spin;
    TrailVec angle;
    TrailVec pos;
    TrailVec offset;
} TrailArm;

/* The ten arms of one trail group, plus the power that widens group 1's drift. */
typedef struct { TrailArm arms[10]; f32 power; } TrailGroup;

/* Whole trail effect state: frame counts down from 29 and wraps to 29, indexing
 * every arm's 30-slot trail ring; groups[0] is the normal arm set and groups[1]
 * the set driven while updates are frozen. */
typedef struct { s32 frame; s32 pad4; TrailGroup groups[2]; } TrailState;

extern TrailState *gTrailSet;
extern u8 gFreezeUpdates;

static inline void rotate(TrailVec *out, f32 *m, TrailVec *in) {
    f32 x = in->x, y = in->y, z = in->z;
    out->x = x * m[0] + y * m[1] + z * m[2];
    out->y = x * m[3] + y * m[4] + z * m[5];
    out->z = x * m[6] + y * m[7] + z * m[8];
}

/**
 * Advances the trail effect once per frame: wraps the frame counter that indexes
 * every arm's 30-point trail ring, picks the arm group (charging up group 1's
 * power while updates are frozen), and for each arm in that group turns it by
 * its spin, rebuilds its rotation matrix, records the arm's new tip position and
 * velocity into the trail, then pushes all 30 trail points along by the arm's
 * drift and their own stored velocity.
 */
void update_trail_set(void) {
    f32 matrix[12];
    TrailGroup *group;
    TrailArm *arm;
    s32 i, j, k;
    f32 scale;
    f32 ox, oy, oz;

    if (gTrailSet == NULL) {
        return;
    }
    if (--gTrailSet->frame == -1) {
        gTrailSet->frame = 29;
    }
    if (gFreezeUpdates == 1) {
        group = &gTrailSet->groups[1];
        group->power += 0.25f;
    } else {
        group = &gTrailSet->groups[0];
    }
    for (i = 0; i < 10; i++) {
        arm = &group->arms[i];
        arm->angle.x += arm->spin.x;
        arm->angle.y += arm->spin.y;
        arm->angle.z += arm->spin.z;
        build_euler_rotation_matrix(&arm->angle, matrix);
        if (random_scaled(10.0f) > 9.9f) {
            arm->spin.x = -arm->spin.x;
        }
        if (random_scaled(10.0f) > 9.9f) {
            arm->spin.y = -arm->spin.y;
        }
        if (random_scaled(10.0f) > 9.9f) {
            arm->spin.z = -arm->spin.z;
        }
        if (group == &gTrailSet->groups[1]) {
            if (arm->spin.x < 0.0f) arm->spin.x -= 0.02f; else arm->spin.x += 0.02f;
            if (arm->spin.y < 0.0f) arm->spin.y -= 0.02f; else arm->spin.y += 0.02f;
            if (arm->spin.z < 0.0f) arm->spin.z -= 0.02f; else arm->spin.z += 0.02f;
            scale = group->power * 0.125f + 0.215f;
        } else {
            scale = 0.215f;
        }
        ox = arm->pos.x;
        oy = arm->pos.y;
        oz = arm->pos.z;
        rotate(&arm->pos, matrix, &arm->offset);
        arm->trail[gTrailSet->frame] = arm->pos;
        arm->vel[gTrailSet->frame].x = (arm->pos.x - ox) * 1.5f;
        arm->vel[gTrailSet->frame].y = (arm->pos.y - oy) * 1.5f;
        arm->vel[gTrailSet->frame].z = (arm->pos.z - oz) * 1.5f;
        ox = (arm->pos.x - arm->offset.x) * scale;
        oy = (arm->pos.y - arm->offset.y) * scale;
        oz = (arm->pos.z - arm->offset.z) * scale;
        k = gTrailSet->frame;
        for (j = 30; j != 0; j--) {
            arm->trail[k].x += ox + arm->vel[k].x;
            arm->trail[k].y += oy + arm->vel[k].y;
            arm->trail[k].z += oz + arm->vel[k].z;
            if (++k == 30) {
                k = 0;
            }
        }
    }
}
