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

void func_802735A8(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0x78) = 0U;
    if (check_point_in_active_model_box() != 0) {
        M2C_FIELD(arg0, u16 *, 0x78) = (u16) (M2C_FIELD(arg0, u16 *, 0x78) | 8);
        if (is_sphere_visible(arg0, (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x64), u16 *, 0x12), 1) != 0) {
            M2C_FIELD(arg0, u16 *, 0x78) = (u16) (M2C_FIELD(arg0, u16 *, 0x78) | 0x10);
            update_object_rotation_matrix(arg0);
            M2C_FIELD(arg0, u16 *, 0x78) = (u16) (M2C_FIELD(arg0, u16 *, 0x78) | object_visibility_test(arg0));
        }
    }
}

