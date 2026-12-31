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

M2C_UNK init_face_chain_and_scale_matrix();                            /* extern */
extern M2C_UNK gActiveObjectViewPos;
extern void *gView;

/**
 * Fallback used by emit_active_model_display_lists when the view/fixed matrix cannot be built:
 * subtracts the active object's view position (gActiveObjectViewPos xyz) from the velocity triple at
 * gView+0x60, then calls init_face_chain_and_scale_matrix, which fills gMaterialFaceHeadIndex[256] with -1 and rebuilds the fixed
 * diagonal-scale matrix at gFixedScaleMatrix.
 */
void fallback_decay_view_velocity(void) {
    M2C_FIELD(gView, f32 *, 0x60) = (f32) (M2C_FIELD(gView, f32 *, 0x60) - M2C_FIELD(&gActiveObjectViewPos, f32 *, 0));
    M2C_FIELD(gView, f32 *, 0x64) = (f32) (M2C_FIELD(gView, f32 *, 0x64) - M2C_FIELD(&gActiveObjectViewPos, f32 *, 4));
    M2C_FIELD(gView, f32 *, 0x68) = (f32) (M2C_FIELD(gView, f32 *, 0x68) - M2C_FIELD(&gActiveObjectViewPos, f32 *, 8));
    init_face_chain_and_scale_matrix();
}

