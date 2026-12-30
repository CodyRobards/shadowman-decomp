typedef struct { f32 x, y, z; } V2F4;
typedef struct { u8 pad0[0x20]; V2F4 col; f32 alpha; } E2F4;
typedef struct { u8 pad0[0x1C]; u16 flags; u8 pad1E[0x26]; E2F4 *entries; } G2F4;
typedef struct { u8 pad0[0x110]; V2F4 col; } C2F4;
extern s32 gFrameTicks;
extern G2F4 gCameraMotion;
extern C2F4 *gCameraMotionEntriesPtr;
extern s32 gUnderwater;
extern s32 gAimTargetPos;
extern s32 gPrevAimTargetPos;
f64 fabs(f64);

/**
 * Updates camera-motion entry 3, part of the aim-smoothing chain run by the camera update after
 * entries 5 and 4. While an aim target is held, not underwater, and flag 0x400 is clear, it lerps
 * entry 3's scalar toward its target over gFrameTicks steps and copies entry 5's vector into it;
 * otherwise it decays the scalar to zero (zeroing the vector once tiny). gCameraMotionEntriesPtr is kept as its own
 * extern (the entries pointer read through its field address) because folding it into gCameraMotion
 * changes the match.
 */
void update_camera_motion_entry3(void) {
    s32 tick;
    s32 entryIndex = 3;

    if (gUnderwater != 0 || gAimTargetPos == 0 || gAimTargetPos != gPrevAimTargetPos || (gCameraMotion.flags & 0x400)) {
        if (gCameraMotion.entries[entryIndex].alpha != 0.0f) {
            for (tick = 0; tick < gFrameTicks; tick++) {
                gCameraMotion.entries[entryIndex].alpha -= gCameraMotion.entries[entryIndex].alpha * *(f32 *)0x218018;
            }
            if (fabs(gCameraMotion.entries[entryIndex].alpha) < *(f64 *)0x218020) {
                gCameraMotion.entries[entryIndex].alpha = 0.0f;
                gCameraMotion.entries[entryIndex].col.x = 0.0f;
                gCameraMotion.entries[entryIndex].col.y = 0.0f;
                gCameraMotion.entries[entryIndex].col.z = 0.0f;
            }
        }
    } else {
        for (tick = 0; tick < gFrameTicks; tick++) {
            gCameraMotion.entries[entryIndex].alpha += (*(f32 *)0x218028 - gCameraMotion.entries[entryIndex].alpha) * *(f32 *)0x21802C;
        }
        ((E2F4 *)gCameraMotionEntriesPtr)[entryIndex].col = ((E2F4 *)gCameraMotionEntriesPtr)[5].col;
    }
}

