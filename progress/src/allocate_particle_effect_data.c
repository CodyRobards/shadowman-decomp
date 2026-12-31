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

s32 alloc_zeroed_block(s32 size, s32 alignShift, s32 unused); /* extern */

/**
 * Lazily allocates the effect node's particle data: stores a zeroed 0x708-byte
 * block (aligned to 1<<2) at effectNode+0x20. update_effect_nodes calls this
 * only while that field is still null, then spawns particles from the node.
 */
void allocate_particle_effect_data(void *effectNode) {
    M2C_FIELD(effectNode, s32 *, 0x20) = alloc_zeroed_block(0x708, 2, 0);
}
