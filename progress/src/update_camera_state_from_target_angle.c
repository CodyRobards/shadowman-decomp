extern f32 gCamera[];
extern s32 D_80045C40;
extern s32 D_8007C2C0;
f32 sqrtf(f32, f32);
void unlink_and_free_list_node(void *);
#define K(n) (*(f32 *)(0x21AC98 + n))

/**
 * Buckets the camera-relative angle to the entry's target point (entry+8) into the camera state word
 * D_80045C40: computes atan2 (the two-argument sqrtf helper) of the target-vs-camera offsets, converts
 * to degrees and subtracts the camera yaw field, then selects state 4/5 below the first limit, 8/9
 * above the second, or state 1 in between — the in-between case also clears D_8007C2C0 and splices the
 * entry node to the active list via unlink_and_free_list_node. Called through a table, no direct callers.
 */
void update_camera_state_from_target_angle(void *entry) {
    f32 *camera = gCamera;
    f32 *targetPoint = *(f32 **)((char *)entry + 8);
    f32 angleDiff = sqrtf(targetPoint[1] - camera[9], targetPoint[3] - camera[11]) * K(0) - camera[7];
    if (angleDiff < K(4)) {
        D_80045C40 = 4;
        if (K(8) < angleDiff) {
            D_80045C40 = 5;
        }
    } else if (K(12) < angleDiff) {
        D_80045C40 = 8;
        if (angleDiff < K(16)) {
            D_80045C40 = 9;
        }
    } else {
        D_80045C40 = 1;
        D_8007C2C0 = 0;
        unlink_and_free_list_node(entry);
    }
}

