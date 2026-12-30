/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
s32 camera_water_depth_above_first_limit();                                /* extern */
M2C_UNK start_camera_held_motion();                            /* extern */
M2C_UNK update_camera_ground_contact();                            /* extern */
M2C_UNK update_camera_idle_motion();                            /* extern */
M2C_UNK pan_camera_with_stick(f32);                         /* extern */
M2C_UNK update_camera_contact_motion();                            /* extern */
M2C_UNK update_camera_underwater_motion();                            /* extern */
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;

void func_802C6ED8(void) {
    update_camera_contact_motion();
    update_camera_idle_motion();
    pan_camera_with_stick(*(f32 *)0x218534);
    update_camera_ground_contact();
    update_camera_underwater_motion();
    start_camera_held_motion();
    if (camera_water_depth_above_first_limit() != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x31, 0xA, 0x28, 2);
    }
}

