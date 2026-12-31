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

M2C_UNK setMem(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK reset_menu_entry_flags_and_cursor();                            /* extern */
M2C_UNK init_level_gauge_values();                            /* extern */
extern M2C_UNK entryStats;
extern M2C_UNK gEntryTotals;
extern s8 gAreaId;
extern M2C_UNK gCollectedEntryFlags;
extern s16 gSpawnRecordTable;

void clear_entry_totals(s32 arg0) {
    M2C_UNK *__base_D_80030610;
    s32 var_v1;
    void *var_v0;

    reset_menu_entry_flags_and_cursor();
    setMem(&gEntryTotals, 0, 0x34);
    var_v1 = 0xF;
    __base_D_80030610 = &entryStats;
    var_v0 = (void *) ((0x1E) + (s32) __base_D_80030610);
    do {
        M2C_FIELD(var_v0, s8 *, 1) = 0;
        var_v1 -= 1;
        var_v0 -= 2;
    } while (var_v1 >= 0);
    setMem(&gCollectedEntryFlags, 0, 0x11);
    gAreaId = -1;
    if (arg0 != 0) {
        init_level_gauge_values();
    }
    gSpawnRecordTable = 1;
}

