/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 start_motion(s32 *, s32 *, s32, s32, s32, s32); /* extern */
s32 init_effect_channel(s32, s32);            /* extern */
extern s32 gInputPressed;
extern s32 gCameraMotion;
extern s32 gCamera;

/**
 * If pressed-input bit 0x200 is set, stores the ROM float at 0x218870 into the field at +0x20C of the
 * object pointed to by gCameraMotion at +0x44 and starts camera motion 0xC3 (frame 0xA, slot 1);
 * effect channel 1 is initialised unconditionally afterwards. Called through a table.
 */
void camera_motion_C3_trigger_and_effect_channel_init(void) {
    s32 *cameraMotion;
    if (gInputPressed & 0x200) {
        cameraMotion = &gCameraMotion;
        (*(f32 *)((char *)((*(void **)((char *)(cameraMotion) + 0x44))) + 0x20C)) = (f32) *(f32 *)0x218870;
        start_motion(&gCamera, cameraMotion, 0xC3, 0xA, 0, 1);
    }
    init_effect_channel(1, 0);
}

