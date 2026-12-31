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

M2C_UNK free_texture_table_entry(s32);                         /* extern */
M2C_UNK compact_texture_slots_once();                            /* extern */
extern s32 D_8002D264;
extern s32 gFrameCounter;
extern u8 *gTextureTable;

/**
 * Periodically free stale texture table entries. Runs only when the low
 * three bits of D_8002D264 are zero and the texture table is loaded:
 * compacts the texture heap slots once, then walks all 0x76C table
 * entries (0x20 bytes each, pointed to by entry and by fieldCursor at
 * entry+0x1C). An entry is freed when the flags word at entry+4 has
 * low bits == 2 (the same state free_texture_table_entry acts on) and
 * the last-used frame stamp at entry+0x1C is at least 0x12D frames
 * behind gFrameCounter. Called once per frame from game_main_loop.
 */
void cleanup_stale_texture_table_entries(void) {
    u8 *entry;
    u32 entryIndex;
    u8 *fieldCursor;

    if (!(D_8002D264 & 7) && (gTextureTable != 0)) {
        entryIndex = 0;
        compact_texture_slots_once();
        entry = gTextureTable;
        fieldCursor = entry + 0x1C;
        do {
            if (((*(s32 *)(fieldCursor - 0x18) & 3) == 2) && ((gFrameCounter - *(s32 *)fieldCursor) >= 0x12D)) {
                free_texture_table_entry((s32)entry);
            }
            entryIndex += 1;
            fieldCursor += 0x20;
            entry += 0x20;
        } while (entryIndex < 0x76CU);
    }
}
