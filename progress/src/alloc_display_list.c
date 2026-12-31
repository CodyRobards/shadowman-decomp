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

extern s32 gDisplayListRemainingUnits;
extern s32 gDisplayListCursor;

/**
 * Bump-allocates units 8-byte display-list words from the current frame's display-list buffer: if
 * remainingAfterAlloc (gDisplayListRemainingUnits minus units) is at least 2, returns the old
 * gDisplayListCursor address, advances the cursor by units*8, and stores the reduced remaining count;
 * otherwise returns 0 without allocating.
 */
s32 alloc_display_list(s32 units) {
    s32 *cursorPtr;
    s32 remainingAfterAlloc;
    s32 result;

    remainingAfterAlloc = gDisplayListRemainingUnits - units;
    result = 0;
    if (remainingAfterAlloc >= 2) {
        cursorPtr = &gDisplayListCursor;
        result = (*cursorPtr);
        gDisplayListRemainingUnits = remainingAfterAlloc;
        (*cursorPtr) = result + (units * 8);
    }
    return result;
}

