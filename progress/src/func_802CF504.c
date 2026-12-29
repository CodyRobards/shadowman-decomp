/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 start_motion(s32 *, s32 *, s32, s32, s32, s32); /* extern */
s32 init_effect_channel(s32, s32);            /* extern */
extern s32 gInputPressed;
extern s32 gCameraMotion;
extern s32 gCamera;

void func_802CF504(void) {
    s32 *__base_D_80075518;
    if (gInputPressed & 0x200) {
        __base_D_80075518 = &gCameraMotion;
        (*(f32 *)((char *)((*(void **)((char *)(__base_D_80075518) + 0x44))) + 0x20C)) = (f32) *(f32 *)0x218870;
        start_motion(&gCamera, __base_D_80075518, 0xC3, 0xA, 0, 1);
    }
    init_effect_channel(1, 0);
}

