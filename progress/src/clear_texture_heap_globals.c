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

extern s32 gTextureTable;
extern s32 gTextureHeapSlots;
extern s32 gTextureHeapData;
extern s32 gTextureHeapFailedAllocSize;

/**
 * Resets the texture heap state to empty: clears its slot count, heap base pointer, texture table and
 * the recorded failed-allocation size. Called when the texture heap is initialised.
 */
void clear_texture_heap_globals(void) {
    gTextureHeapSlots = 0;
    gTextureHeapData = 0;
    gTextureTable = 0;
    gTextureHeapFailedAllocSize = 0;
}

