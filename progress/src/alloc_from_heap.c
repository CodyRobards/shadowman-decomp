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

/** Bump-allocates count * itemSize bytes (rounded up to 16) from the linear
 * heap (ShadowmanHeap: base/nextFree/size at +0/+4/+8): returns the old
 * nextFree and advances it, or 0 without advancing if the request would
 * pass base+size. The first two arguments are unused (callers pass 0, 0).
 * Used all over audio setup to carve filter/synth state from a fixed heap. */
u32 alloc_from_heap(s32 unusedArg0, s32 unusedArg1, ShadowmanHeap *heap, s32 count, s32 itemSize) {
    u32 start;
    u32 newNextFree;
    u32 result;

    start = M2C_FIELD(heap, u32 *, 4);
    newNextFree = start + (((count * itemSize) + 0xF) & ~0xF);
    result = 0;
    if ((u32) (M2C_FIELD(heap, s32 *, 0) + M2C_FIELD(heap, s32 *, 8)) >= newNextFree) {
        result = start;
        M2C_FIELD(heap, u32 *, 4) = newNextFree;
    }
    return result;
}
