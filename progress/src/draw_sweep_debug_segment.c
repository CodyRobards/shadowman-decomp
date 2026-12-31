/* machine draft (m2c) for ido-7.1 -O2 -G 0 -mips2 -32 -non_shared -Xcpluscomm -Wab,-r4300_mul -DNON_MATCHING, tried by autopilot */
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

/**
 * Empty stub (retail build): takes no action at all. Both trace-sweep wrappers
 * (actor_sweep_ahead_and_maybe_attack, update_actor_body_height_from_sweep) call it with the sweep
 * segment start/end points and the arguments 0xFF, 0, 0xFF immediately after running their sweep and
 * before reading the result, suggesting a compiled-out debug draw of the sweep segment. IDO still
 * spills the first four argument registers to the stack home slots, which are the only instructions.
 */
void draw_sweep_debug_segment(s32 arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {

}

