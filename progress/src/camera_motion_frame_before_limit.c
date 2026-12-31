typedef struct {
    u8 pad00[0x2C];
    s16 seqIndex;
    u8 pad2E[0xA];
} CameraMotionAnim;
typedef struct {
    u8 pad00[8];
    s16 *length;
} CameraMotionSeq;
typedef struct {
    s16 ids[3];
    u8 pad06[0x0C];
    s16 times[3];
    u8 pad18[0x18];
    CameraMotionAnim *anims;
    CameraMotionSeq *seqs;
} CameraMotionState;
extern CameraMotionState gCameraMotion;
extern s32 gFrameTicks;
extern s32 D_8006A504;

/**
 * Reports whether slot 2's camera motion is about to run past its sequence
 * length: returns 1 when the selected sequence has no length pointer, and
 * otherwise compares its length against slot 2's elapsed time plus this
 * tick's advance (gFrameTicks frames worth, scaled by D_8006A504 + 5, the
 * same increment update_node_motions adds to a slot's time). Camera input
 * handlers call it to decide whether directional input may still snap or
 * align the camera while the motion has frames left.
 */
s32 camera_motion_frame_before_limit(void) {
    s16 *seqLength = gCameraMotion.seqs[gCameraMotion.anims[gCameraMotion.ids[2]].seqIndex].length;
    if (seqLength == NULL) {
        return 1;
    }
    return *seqLength < gCameraMotion.times[2] + gFrameTicks * (D_8006A504 + 5);
}
