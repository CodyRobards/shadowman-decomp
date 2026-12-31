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

M2C_UNK init_camera_at_active_object(s8);                          /* extern */
extern s8 gSavedSceneObjectId;

/**
 * Re-initializes the camera at the saved scene object: passes gSavedSceneObjectId (the object stored
 * when the scene was saved/loaded) to init_camera_at_active_object, which snaps the camera to that
 * object's position. Called via pointer/table (no direct callers).
 */
void init_camera_at_saved_object(void) {
    init_camera_at_active_object(gSavedSceneObjectId);
}

