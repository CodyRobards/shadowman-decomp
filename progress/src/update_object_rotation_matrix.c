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

s32 build_rotation_matrix(void *, void *, void *);     /* extern */

/**
 * Rebuilds an object's rotation matrix from its angles (+0x18) and
 * position (+0x24), then applies the object's uniform scale (+0x30) to
 * the matrix diagonal (elements 0, 4 and 8 at +0x34/+0x44/+0x54) unless
 * the scale equals the ROM constant at 0x2024B0.
 */
void update_object_rotation_matrix(ObjectTransform *object) {
    f32 scale;

    build_rotation_matrix(object->rotationAngles, object->matrix, object->position);
    scale = object->scale;
    if (scale != *(f32 *)0x2024B0) {
        object->matrix[0] = (f32) (object->matrix[0] * scale);
        object->matrix[4] = (f32) (object->matrix[4] * object->scale);
        object->matrix[8] = (f32) (object->matrix[8] * object->scale);
    }
}
