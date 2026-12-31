typedef struct { s16 anim; s16 blend; } AnimLink;
typedef struct { u8 p0[8]; AnimLink *link; u8 p1[0x1C]; void (*callback)(void); s16 seqIndex; s16 loopMode; u8 p2[8]; } MotionAnim;
typedef struct { u8 p0[8]; s16 *length; } AnimSeq;
typedef struct {
    s16 ids[3];
    s16 delay[3];
    u8 p0[6];
    s16 times[3];
    u16 flags[3];
    u8 p1[0xC];
    u16 elapsed[3];
    MotionAnim *anims;
    AnimSeq *seqs;
    s16 next[3];
} MotionState;
extern s32 gFrameTicks;
extern void *gBody;
extern s32 D_8006A504;
extern u8 gCamera[];
void load_texture_entry_with_eviction_retries(AnimSeq *);
void angles_to_matrix(f32 *, f32 *);
void update_object_rotation_matrix(void *);
void start_motion(void *, void *, s32, s32, s32, s32);
void tick_motion_events(MotionState *, u8 *);

/**
 * Builds the node's orientation matrix from its rotation angles (the camera
 * node additionally gets its scaled/positioned matrix), then ticks each of
 * the node's three motion slots: runs the current motion's callback, advances
 * its elapsed time, and when its sequence runs past its length either loops
 * it or follows its link into the next motion. Returns nothing.
 */
void update_node_motions(u8 *node, MotionState *motions) {
    s32 slot;

    gBody = node;
    angles_to_matrix((f32 *)(node + 0x18), (f32 *)(node + 0x34));
    if (node == gCamera) {
        update_object_rotation_matrix(node);
    }
    for (slot = 0; slot < 3; slot++) {
        if (motions->ids[slot] != -1) {
            MotionAnim *anim = (MotionAnim *)(motions->ids[slot] * sizeof(MotionAnim) + (uintptr_t)motions->anims);
            if (anim->callback != 0) {
                anim->callback();
            }
            motions->flags[slot] &= ~2;
            load_texture_entry_with_eviction_retries(&motions->seqs[motions->anims[motions->ids[slot]].seqIndex]);
            motions->elapsed[slot] += gFrameTicks;
            if (motions->ids[slot] >= 0) {
                if (motions->delay[slot] == 0) {
                    s32 seqIndex = motions->anims[motions->ids[slot]].seqIndex;
                    if (seqIndex >= 0) {
                        s16 *seqLength = motions->seqs[seqIndex].length;
                        AnimLink *link = anim->link;
                        motions->times[slot] += gFrameTicks * (D_8006A504 + 5);
                        if (*seqLength < motions->times[slot]) {
                            switch (anim->loopMode) {
                            case 1:
                                motions->times[slot] = motions->times[slot] - *seqLength + 10;
                                tick_motion_events(motions, node);
                                motions->next[slot] = 0;
                                break;
                            case 0:
                                tick_motion_events(motions, node);
                                motions->flags[slot] |= 2;
                                motions->times[slot] = *seqLength;
                                if (link != 0 && link->anim >= 0) {
                                    start_motion(node, motions, link->anim, 10, link->blend, slot);
                                }
                                break;
                            }
                        }
                    }
                } else {
                    motions->delay[slot] -= gFrameTicks * (D_8006A504 + 5);
                    if (motions->delay[slot] < 0) {
                        motions->delay[slot] = 0;
                    }
                }
            }
        }
    }
}
