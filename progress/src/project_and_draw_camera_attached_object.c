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

s32 project_and_draw_model(void *, s32);             /* extern */
s32 push_view_matrix(s32);                         /* extern */
s32 pop_view_matrix(s32);                         /* extern */
s32 multiply_3x4_matrices(s32 *, s32 *, s32 *); /* extern */
s32 advance_object_animation(void *);                      /* extern */
s32 update_object_rotation_matrix(void *);                      /* extern */
extern s32 gLoadedObject;
extern f32 gTransitionRadiusSq;
extern s32 gView;
extern s32 D_80072BE4;
extern s32 gUpdateFlags;
extern s32 gAltViewActive;
extern s32 gCameraMotion;
extern u8 gCameraObjectEnabled;
extern s32 gTransitionCenter;

void project_and_draw_camera_attached_object(void *arg0) {
    s32 *__base_D_80075518;
    void * __repair_hoisted;

    s32 *__base_D_8005EA2C;
    char sp10[0x30];
    s32 *temp_a0;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    void *temp_s1;
    void *temp_v0;

    if ((gUpdateFlags & 2) && ((*(s16 *)((s8 *)(__base_D_80075518 = &gCameraMotion) + 4)) != 0xB0) && (gCameraObjectEnabled != 0) && (gAltViewActive == 0) && ((temp_s1 = (__repair_hoisted = (*(void **)((s8 *)arg0 + 8))), !(gTransitionRadiusSq > 0.0f)) || (temp_v0 = (D_80072BE4 << 6) + (*(s32 *)((s8 *)__base_D_80075518 + 0x40)), temp_fv0f = (*(f32 *)((s8 *)temp_v0 + 0x24)) - (*(f32 *)((s8 *)&gTransitionCenter + 0)), temp_fv1f = (*(f32 *)((s8 *)temp_v0 + 0x28)) - (*(f32 *)((s8 *)&gTransitionCenter + 4)), temp_fv0 = (*(f32 *)((s8 *)temp_v0 + 0x2C)) - (*(f32 *)((s8 *)&gTransitionCenter + 8)), !(((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f) + (temp_fv0 * temp_fv0)) < gTransitionRadiusSq)))) {
        __base_D_8005EA2C = &gView;
        push_view_matrix((*__base_D_8005EA2C) + 0x3C);
        advance_object_animation(temp_s1);
        update_object_rotation_matrix(temp_s1);
        multiply_3x4_matrices((*(s32 *)((s8 *)__base_D_80075518 + 0x40)) + (D_80072BE4 << 6), temp_s1 + 0x34, sp10);
        temp_a0 = (*__base_D_8005EA2C) + 0x3C;
        multiply_3x4_matrices(temp_a0, sp10, temp_a0);
        gLoadedObject = (*(s32 *)((s8 *)temp_s1 + 0x80));
        project_and_draw_model(temp_s1, 1);
        do { pop_view_matrix((*__base_D_8005EA2C) + 0x3C); } while (0);
    }
}

