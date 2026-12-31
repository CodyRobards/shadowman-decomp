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

M2C_UNK project_and_draw_model(void *, M2C_UNK);             /* extern */
M2C_UNK build_instance_vertex_lights(void *);                      /* extern */
M2C_UNK push_view_matrix(s32);                         /* extern */
M2C_UNK pop_view_matrix(s32);                         /* extern */
M2C_UNK multiply_3x4_matrices(f32 *, f32 *, f32 *);         /* extern */
M2C_UNK build_rotation_matrix(s32, f32 *, s32);             /* extern */
extern s32 gLoadedObject;
extern void *D_80045978;
extern s32 gView;
extern s32 gBody;
extern void *gDetachedSlot0Actor;

typedef struct { unsigned char pad_0[24]; int field_18; int field_1C; float field_20; float field_24; float field_28; float field_2C; float field_30; unsigned char pad_34[48]; void * field_64; unsigned char pad_68[24]; int field_80; } __repair_record_temp_s1;
/**
 * Draws the actor detached from slot 0 by the script (behaviour 0x1D in the main actor update). It
 * builds a rotation matrix from the body's position (with a fixed translation offset and the instance
 * scale applied), folds in the parent instance matrix, pushes the view matrix, and projects and draws
 * the detached actor's model.
 */
void draw_detached_slot0_actor(void) {
    void **__base_D_8007B1D0;
    s32 *__base_D_8005EA2C;
    f32 v[12];
#define sp10 v[0]
#define sp20 v[4]
#define sp30 (&v[8])
    f32 *viewMatrix;
    f32 *instanceMatrix;
    f32 scale;
    void *detachedActor;

    __base_D_8007B1D0 = &gDetachedSlot0Actor;
    if ((*__base_D_8007B1D0) != NULL) {
        detachedActor = M2C_FIELD(gDetachedSlot0Actor, void **, 8);
        ((__repair_record_temp_s1*)detachedActor)->field_18 = 0;
        ((__repair_record_temp_s1*)detachedActor)->field_1C = 0;
        ((__repair_record_temp_s1*)detachedActor)->field_20 = (f32) *(f32 *)0x214ED4;
        build_rotation_matrix(detachedActor + 0x18, &sp10, gBody + 0x24);
        ((__repair_record_temp_s1*)detachedActor)->field_24 = (f32) *(f32 *)0x214ED8;
        ((__repair_record_temp_s1*)detachedActor)->field_28 = (f32) *(f32 *)0x214EE0;
        ((__repair_record_temp_s1*)detachedActor)->field_2C = (f32) *(f32 *)0x214EDC;
        sp30[1] = ((__repair_record_temp_s1*)detachedActor)->field_24;
        sp30[2] = ((__repair_record_temp_s1*)detachedActor)->field_28;
        sp30[3] = ((__repair_record_temp_s1*)detachedActor)->field_2C;
        scale = ((__repair_record_temp_s1*)detachedActor)->field_30;
        if (scale != *(f32 *)0x214EE4) {
            sp10 *= scale;
            sp20 *= ((__repair_record_temp_s1*)detachedActor)->field_30;
            sp30[0] *= ((__repair_record_temp_s1*)detachedActor)->field_30;
        }
        instanceMatrix = detachedActor + 0x34;
        multiply_3x4_matrices(M2C_FIELD(D_80045978, s32 *, 0x40) + 0x400, &sp10, instanceMatrix);
        if (M2C_FIELD(((__repair_record_temp_s1*)detachedActor)->field_64, u16 *, 0x3C) & 8) {
            build_instance_vertex_lights(detachedActor);
        }
        __base_D_8005EA2C = &gView;
        push_view_matrix((*__base_D_8005EA2C) + 0x3C);
        viewMatrix = (*__base_D_8005EA2C) + 0x3C;
        multiply_3x4_matrices(viewMatrix, instanceMatrix, viewMatrix);
        gLoadedObject = ((__repair_record_temp_s1*)detachedActor)->field_80;
        project_and_draw_model(detachedActor, 1);
        pop_view_matrix((*__base_D_8005EA2C) + 0x3C);
    }
}

