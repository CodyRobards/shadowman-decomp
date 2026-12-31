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

extern s32 D_80045F80;

/**
 * Script command handler reached through a dispatch table: stores the command's float operand at +4,
 * converted to s32, into the global D_80045F80 (zeroed by init_camera_for_new_scene alongside the
 * camera offsets), and returns command+8 so the interpreter advances to the next command.
 */
void *script_advance_storing_float_operand(void *command) {
    D_80045F80 = (s32) M2C_FIELD(command, f32 *, 4);
    return command + 8;
}

