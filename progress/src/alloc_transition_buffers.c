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

s32 mem_block_alloc_zeroed();
extern s32 gMaxVertexRange;
extern s32 gTransitionPositions;
extern s32 gTransitionPoints;

/**
 * Allocates the level-transition scratch buffers sized by gMaxVertexRange: a zeroed point array (16
 * bytes per vertex) and a zeroed position array (6 bytes per vertex).
 */
void alloc_transition_buffers(void) {
    gTransitionPoints = mem_block_alloc_zeroed(gMaxVertexRange * 0x10, 2, 0);
    gTransitionPositions = mem_block_alloc_zeroed(gMaxVertexRange * 6, 2, 0, gMaxVertexRange);
}

