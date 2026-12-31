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

extern s8 gSavePakScanViaQueue;

/**
 * Sets the save-menu Pak scan flag gSavePakScanViaQueue to 1, so the next begin_save_pak_scan posts
 * its scan message through the Pak queue instead of directly to the save-menu state queue
 * (begin_save_pak_scan then clears the flag). Called through a table with no known direct callers; its
 * sibling at 0x802DA5B0 clears the flag.
 */
void set_save_pak_scan_via_queue(void) {
    gSavePakScanViaQueue = 1;
}

