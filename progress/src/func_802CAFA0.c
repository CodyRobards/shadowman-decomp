typedef struct { char pad[8]; s16 f8; char pad2[0x2A]; } Ent34;
s32 start_motion();
s32 camera_path_clear();
extern Ent34 gLevels[];
extern s32 gInputHeld;
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];

void func_802CAFA0(void) {
    if ((gInputHeld & 1) && (camera_path_clear() != 0)) {
        if (gLevels[gLevelId].f8 == 0) {
            start_motion(gCamera, gCameraMotion, 0x20, 0xA, 0x28, 2);
        } else {
            start_motion(gCamera, gCameraMotion, 0x1F, 0xA, 0x28, 2);
        }
    }
}

