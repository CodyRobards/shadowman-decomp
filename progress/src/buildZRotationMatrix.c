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

f32 math_cos(f32);                             /* extern */
f32 math_sin(f32);                             /* extern */
extern M2C_UNK gZRotationMatrix;

void buildZRotationMatrix(f32 arg0) {
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fv0;

    temp_fs0 = arg0 * *(f32 *)0x20249C;
    temp_fs0_2 = math_sin(temp_fs0);
    temp_fv0 = math_cos(temp_fs0);
    M2C_FIELD(&gZRotationMatrix, f32 *, 0) = temp_fv0;
    M2C_FIELD(&gZRotationMatrix, f32 *, 4) = (f32) -temp_fs0_2;
    M2C_FIELD(&gZRotationMatrix, f32 *, 0xC) = temp_fs0_2;
    M2C_FIELD(&gZRotationMatrix, f32 *, 0x10) = temp_fv0;
}

