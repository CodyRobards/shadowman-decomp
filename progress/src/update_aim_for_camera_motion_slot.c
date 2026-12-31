s8 *set_mem();
void update_aim_entry();
typedef struct { u8 pad0[4]; u16 flags; u8 pad6[0x32]; } MotionEntry802BC8F0;
typedef struct { s16 ids[2]; u16 thirdMotionId; u8 pad6[0x2A]; MotionEntry802BC8F0 *entries; } CameraMotion802BC8F0;
extern CameraMotion802BC8F0 gCameraMotion;
extern char gCameraPitch[];
extern s32 gUnderwater;
extern s32 gAimTargets[];

/**
 * Updates the camera aim entry for one motion slot (called for slots 0 and 1 each frame): aim entry 6
 * for slot 0, entry 10 for slot 1. It releases the aim (update_aim_entry mode 0) when the motion id at
 * gCameraMotion+4 is 0x72..0x75 or 0x28, when the slot's motion id is -1, or when that motion entry's
 * flags at +4 lack bit 8; otherwise it aims (mode 1) at gCameraMotion.entries ? no.
 */
void update_aim_for_camera_motion_slot(s32 slot) {
    char zeroedVector[0x10];
    s32 aimEntryIndex;

    set_mem(zeroedVector, 0, 0xC);
    aimEntryIndex = 0xA;
    if (slot == 0) {
        aimEntryIndex = 6;
    }
    if ((u16)(gCameraMotion.thirdMotionId - 0x72) < 4 || (s16)gCameraMotion.thirdMotionId == 0x28 || gCameraMotion.ids[slot] == -1 || !(gCameraMotion.entries[gCameraMotion.ids[slot]].flags & 8)) {
        update_aim_entry(aimEntryIndex, 0, &gCameraMotion, 0, gCameraPitch, gCameraPitch + 0xC, 0);
    } else if (gAimTargets[slot] == 0 || gUnderwater != 0) {
        update_aim_entry(aimEntryIndex, 1, &gCameraMotion, 0, gCameraPitch, gCameraPitch + 0xC, 0);
    } else {
        update_aim_entry(aimEntryIndex, 1, &gCameraMotion, gAimTargets[slot], gCameraPitch, gCameraPitch + 0xC, 0);
    }
}
