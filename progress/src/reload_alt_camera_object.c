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

M2C_UNK setup_camera_object_and_textures(M2C_UNK);                     /* extern */
M2C_UNK restore_default_camera_pointers();                            /* extern */
extern s32 gCameraViewIndex;
extern s8 gCameraLevelKind;
extern s8 gCameraObjectEnabled;

/**
 * Script-command handler: when the camera view index is below 3, forces the alternate camera-object
 * kind (gCameraLevelKind = 1), restores the default camera pointers, re-setups the camera object and
 * textures, and marks the camera object enabled.
 */
void reload_alt_camera_object(void) {
    if (gCameraViewIndex < 3) {
        gCameraLevelKind = 1;
        restore_default_camera_pointers();
        setup_camera_object_and_textures(0);
        gCameraObjectEnabled = 1;
    }
}

