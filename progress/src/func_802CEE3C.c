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

M2C_UNK setMem(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK transform_motion_point(M2C_UNK *, s32, M2C_UNK *, M2C_UNK *); /* extern */
s32 spawn_effect_at(M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK, s32, s32); /* extern */
M2C_UNK play_indexed_sound(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK D_21792C;
extern s32 D_80072BC8;
extern M2C_UNK gCameraMotion;

void func_802CEE3C(void) {
    char sp18[0x10];
    char sp28[0x10];

    setMem(sp18, 0, 0xC);
    transform_motion_point(&gCameraMotion, D_80072BC8, sp18, sp28);
    if (spawn_effect_at(sp28, sp18, &D_21792C, 0, 0, 0) == 0) {
        play_indexed_sound(sp28, 0x48);
    }
}

