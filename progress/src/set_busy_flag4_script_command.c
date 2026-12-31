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

extern s32 D_8007C2B0;

/**
 * Script command handler (called through the dispatch table): raises script busy flag 4
 * (gScriptBusyFlags[4], the word at D_8007C2B0) and returns scriptCursor + 4, advancing past this
 * operand-less one-word command. The script queue waits while the flag is set, as with the
 * neighbouring busy-flag timer commands.
 */
s32 set_busy_flag4_script_command(s32 scriptCursor) {
    D_8007C2B0 = 1;
    return scriptCursor + 4;
}

