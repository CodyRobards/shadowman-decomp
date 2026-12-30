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
extern s8 D_8007BD98;
extern s8 gCameraObjectEnabled;

void func_802BFA9C(void) {
    if (gCameraViewIndex < 3) {
        D_8007BD98 = 1;
        restore_default_camera_pointers();
        setup_camera_object_and_textures(0);
        gCameraObjectEnabled = 1;
    }
}

