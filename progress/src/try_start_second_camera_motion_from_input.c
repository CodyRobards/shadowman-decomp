extern s32 gInputPressed;
extern s32 gObjectListHeads;
extern s32 gCameraTargetFound;
extern s32 gCameraTargetActorId;
extern s32 gSoundGroupIndex;
extern struct { s32 a; f32 b; f32 c; } gCameraTargetOffset;
extern s16 D_8007551A;
extern void *D_80075510;
extern char gCameraMotion[];
extern char gCamera[];
extern char D_2C1034[];
extern s32 gUnderwater;
extern u8 gFreezeUpdates;
s32 start_motion();
s32 invoke_callback_on_flagged_objects();

/**
 * When the 0x200 input bit is pressed, updates are not frozen, and the camera motion id at
 * gCameraMotion+4 is not 0x82, this tries to start a camera motion. It clears the gCameraTargetFound request
 * flag and, unless underwater, fills the request fields (gCameraTargetActorId = 0x1F7 and gCameraTargetOffset = {0, two
 * ROM floats at 0x218864/0x218868}) and walks the current sound group's object list calling the
 * callback at D_2C1034 on entries flagged with 2. If that sets the flag, it starts slot-2 motion 0x82
 * (frame 0xA, arg4 0x28), resets the slot-1 motion id at +2 to -1 and sets the s16 at D_80075510+0x16
 * to 1; otherwise it
 */
void try_start_second_camera_motion_from_input(void) {
    char *cameraMotionState;

    if ((gInputPressed & 0x200) && (gFreezeUpdates == 0) && (*(s16 *)((cameraMotionState = gCameraMotion) + 4) != 0x82)) {
        gCameraTargetFound = 0;
        if (gUnderwater == 0) {
            gCameraTargetActorId = 0x1F7;
            gCameraTargetOffset.a = 0;
            gCameraTargetOffset.b = *(f32 *)0x218864;
            gCameraTargetOffset.c = *(f32 *)0x218868;
            invoke_callback_on_flagged_objects(((struct { s32 m; } *)((s32 **)gObjectListHeads)[gSoundGroupIndex])->m, 2, D_2C1034);
        }
        if (gCameraTargetFound != 0) {
            start_motion(gCamera, cameraMotionState, 0x82, 0xA, 0x28, 2);
            *(s16 *)(cameraMotionState + 2) = -1;
            *(s16 *)((u8 *)D_80075510 + 0x16) = 1;
            return;
        }
        if (*(u16 *)(*(u32 *)(cameraMotionState + 0x30) + (*(s16 *)(cameraMotionState + 4) * 0x38) + 4) & 4) {
            start_motion(gCamera, cameraMotionState, 0xC5, 0xA, 0x14, 1);
        } else {
            start_motion(gCamera, cameraMotionState, 0x103, 0xA, 0x1E, 1);
        }
    }
}
