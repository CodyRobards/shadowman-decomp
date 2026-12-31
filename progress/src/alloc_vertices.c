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

s32 alloc_display_list(s32 units);
extern s32 gDisplayListCursor;

/**
 * Allocate space for vertexCount vertices in the display-list buffer.
 * Each vertex takes two 8-byte display-list units. If the buffer cursor
 * is not 16-byte aligned, one unit is skipped first so the vertices start
 * aligned. Returns the address of the vertex buffer, or 0 when the
 * display-list allocation fails (callers test for that).
 */
s32 alloc_vertices(s32 vertexCount) {
    if (gDisplayListCursor & 0xF) {
        alloc_display_list(1);
    }
    return alloc_display_list(vertexCount * 2);
}
