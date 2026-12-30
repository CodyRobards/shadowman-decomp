extern struct { s32 a; f32 b; f32 c; } D_80045680;
extern short gCameraMotion;
extern int gCameraMotionEntries;
s32 start_motion();
s32 invoke_callback_on_flagged_objects();
extern char D_2C1034[];
extern s32 gInputPressed;
extern s32 gObjectListHeads;
extern s32 D_80045678;
extern s32 D_8004567C;
extern s32 gSoundGroupIndex;
extern void *D_80075510;
extern char gCamera[];
extern s32 gUnderwater;
extern u8 gFreezeUpdates;

/**
 * When the 0x100 input bit is pressed, updates are not frozen, and the camera's current slot-0 motion
 * id (at gCameraMotion+4) is not 0x81, this tries to start a camera motion. It clears the D_80045678
 * request flag and, unless underwater, fills the request fields (D_8004567C = 0x1F7 and D_80045680 =
 * {0, two ROM floats}) and walks the current sound group's object list calling the callback at
 * D_2C1034 on entries flagged with 2. If that sets the flag, it starts slot-2 motion 0x81 (frame 0xA,
 * arg4 0x28), resets the camera motion id to -1 and sets the s16 at D_80075510+0x16 to 1; otherwise it
 * starts s
 */
void try_start_camera_motion_from_input(void) {
    s32 motionId;
    s32 flaggedMotionArg4;
    s32 plainMotionArg4;
    char *cameraMotionState;

    if ((gInputPressed & 0x100) && (gFreezeUpdates == 0) && (*(s16 *)((cameraMotionState = (char *)&gCameraMotion) + 4) != 0x81)) {
        D_80045678 = 0;
        if (gUnderwater == 0) {
            D_8004567C = 0x1F7;
            D_80045680.a = 0;
            D_80045680.b = *(f32 *)0x21885C;
            D_80045680.c = *(f32 *)0x218860;
            invoke_callback_on_flagged_objects(((struct { s32 m; } *)((s32 **)gObjectListHeads)[gSoundGroupIndex])->m, 2, D_2C1034);
        }
        if (D_80045678 != 0) {
            start_motion(gCamera, cameraMotionState, 0x81, 0xA, 0x28, 2);
            gCameraMotion = -1;
            *(s16 *)((char *)D_80075510 + 0x16) = 1;
            return;
        }
        if (*(u16 *)((char *)(*(s16 *)(cameraMotionState + 4) * 0x38 + *(s32 *)(cameraMotionState + 0x30)) + 4) & 4) {
            flaggedMotionArg4 = 0x14;
            motionId = 0xC4;
          start_motion(gCamera, cameraMotionState, motionId, 0xA, flaggedMotionArg4, 0);
        } else {
            motionId = 0x102;
            plainMotionArg4 = 0x1E;
          start_motion(gCamera, cameraMotionState, motionId, 0xA, plainMotionArg4, 0);
        }
    }
}

