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

extern s8 D_8007C2E0;

/**
 * Table-dispatched event/script handler (no direct callers, like play_sound_event_record next to it):
 * clears the flag byte at D_8007C2E0 and returns scriptCursor + 4, advancing past this operand-less
 * one-word record. The byte sits between gCurrentTextEntryIndex (D_8007C2DC) and D_8007C2E1, which
 * execute_script_command cases 21/22 set/clear to gate the fullscreen overlay sprite in
 * update_frame_phase2; what reads the 0xE0 byte itself was not pinned down, so it keeps its address
 * name.
 */
s32 clear_byte_flag_8007C2E0_and_advance(s32 scriptCursor) {
    D_8007C2E0 = 0;
    return scriptCursor + 4;
}

