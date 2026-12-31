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

M2C_UNK spawn_effect_once(M2C_UNK, M2C_UNK);            /* extern */
s32 camera_event_allowed_in_current_level();                                /* extern */
extern s32 gCameraEventFlags;

/**
 * When camera-event flag bit 3 (value 8) is set and the current level allows camera events, spawns the
 * kind-8 one-off particle effect in camera-motion slots 9, 13, 16 and 20. Called from the camera
 * snap/alignment paths.
 */
void spawn_camera_event_effects(void) {
    if ((gCameraEventFlags & 8) && (camera_event_allowed_in_current_level() != 0)) {
        spawn_effect_once(8, 9);
        spawn_effect_once(8, 0xD);
        spawn_effect_once(8, 0x10);
        spawn_effect_once(8, 0x14);
    }
}

