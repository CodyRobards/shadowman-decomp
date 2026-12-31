/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 start_motion(s32 *, s32 *, s32, s32, s32, s32); /* extern */
s32 init_effect_channel(s32, s32);            /* extern */
extern s32 gInputPressed;
extern s32 gCameraMotion;
extern s32 gCamera;

/**
 * When input bit 0x100 is pressed (gInputPressed), sets the float at offset +0x14C of the object
 * referenced at gCameraMotion+0x44 to the ROM float at 0x21886C, then starts camera motion 194 (0xC2)
 * at frame 10 on the camera via start_motion. Always resets effect channel 0 with
 * init_effect_channel(0, 0). No direct callers are known (called through a pointer/table).
 */
void try_start_camera_motion_194(void) {
    s32 *cameraMotion;
    if (gInputPressed & 0x100) {
        cameraMotion = &gCameraMotion;
        (*(f32 *)((char *)((*(void **)((char *)(cameraMotion) + 0x44))) + 0x14C)) = (f32) *(f32 *)0x21886C;
        start_motion(&gCamera, cameraMotion, 0xC2, 0xA, 0, 0);
    }
    init_effect_channel(0, 0);
}

