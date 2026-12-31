typedef struct { char pad[8]; s16 f8; char pad2[0x2A]; } Ent34;
s32 start_motion();
s32 camera_path_clear();
extern Ent34 gLevels[];
extern s32 gInputHeld;
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];

/**
 * When input bit 1 is held and camera_path_clear() reports the path free, start camera motion 0x20 in
 * slot 2 (frame 0xA, arg 0x28) if the current level's f8 variant field is 0, otherwise motion 0x1F.
 * Called through a pointer, so it has no direct callers.
 */
void maybe_start_camera_motion(void) {
    if ((gInputHeld & 1) && (camera_path_clear() != 0)) {
        if (gLevels[gLevelId].f8 == 0) {
            start_motion(gCamera, gCameraMotion, 0x20, 0xA, 0x28, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0x1F, 0xA, 0x28, 2);
        }
    }
}

