/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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
M2C_UNK push_view_matrix(s32);                         /* extern */
M2C_UNK pop_view_matrix(s32);                         /* extern */
M2C_UNK multiply_3x4_matrices(s32, s32, s32);               /* extern */
extern s32 gLoadedObject;
extern s32 gView;
extern s32 gUpdateFlags;

/**
 * If update flag bit 1 is set, push the current view matrix, multiply it by the entry object's matrix
 * (at +0x34), set gLoadedObject from the object (+0x80), project and draw the object, then pop the
 * view matrix. This is the drawing tail also used by draw_object, without building the object's matrix
 * first.
 */
void push_view_and_draw_object(void *entry) {
    s32 viewMatrix;
    void *object;

    if (gUpdateFlags & 2) {
        object = M2C_FIELD(entry, void **, 8);
        push_view_matrix(gView + 0x3C);
        viewMatrix = gView + 0x3C;
        multiply_3x4_matrices(viewMatrix, object + 0x34, viewMatrix);
        gLoadedObject = M2C_FIELD(object, s32 *, 0x80);
        project_and_draw_model(object, 1);
        pop_view_matrix(gView + 0x3C);
    }
}

