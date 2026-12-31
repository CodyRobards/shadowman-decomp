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

s32 object_visibility_test(void *);                          /* extern */
s32 is_sphere_visible(void *, f32, M2C_UNK);            /* extern */
M2C_UNK update_object_rotation_matrix(void *);                      /* extern */
s32 check_point_in_active_model_box();                                /* extern */

/**
 * Recomputes an object's visibility flags (u16 at +0x78): clears them, sets bit 0x8 when
 * check_point_in_active_model_box passes, sets bit 0x10 when is_sphere_visible passes for the bounding
 * radius at (obj+0x64)+0x12, then updates the rotation matrix and ORs in object_visibility_test's
 * frustum result (1 outside, 2 crossing, 4 inside).
 */
void update_object_visibility_flags(void *obj) {
    M2C_FIELD(obj, u16 *, 0x78) = 0U;
    if (check_point_in_active_model_box() != 0) {
        M2C_FIELD(obj, u16 *, 0x78) = (u16) (M2C_FIELD(obj, u16 *, 0x78) | 8);
        if (is_sphere_visible(obj, (f32) M2C_FIELD(M2C_FIELD(obj, void **, 0x64), u16 *, 0x12), 1) != 0) {
            M2C_FIELD(obj, u16 *, 0x78) = (u16) (M2C_FIELD(obj, u16 *, 0x78) | 0x10);
            update_object_rotation_matrix(obj);
            M2C_FIELD(obj, u16 *, 0x78) = (u16) (M2C_FIELD(obj, u16 *, 0x78) | object_visibility_test(obj));
        }
    }
}

