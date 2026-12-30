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

M2C_UNK activate_first_entry_of_type(M2C_UNK);                     /* extern */

/**
 * Activates the first entry of each type in the game's fixed default list (26 calls, in order: 0,
 * 0x16, 0x18, 0x17, 0x1D, 0xA, 3, 0x1E, 4, 0x12, 7, 9, 6, 0xB, 0x14, 0x14, 1, 0x10, 0x1A, 2, 0x14,
 * 0x1C, 0xE, 0xC, 0xD, 0x1A) via activate_first_entry_of_type, repeating types 0x14 and 0x1A. Called
 * during the level-load reset in game mode 3 to restore the default active entry set.
 */
void activate_default_entry_types(void) {
    activate_first_entry_of_type(0);
    activate_first_entry_of_type(0x16);
    activate_first_entry_of_type(0x18);
    activate_first_entry_of_type(0x17);
    activate_first_entry_of_type(0x1D);
    activate_first_entry_of_type(0xA);
    activate_first_entry_of_type(3);
    activate_first_entry_of_type(0x1E);
    activate_first_entry_of_type(4);
    activate_first_entry_of_type(0x12);
    activate_first_entry_of_type(7);
    activate_first_entry_of_type(9);
    activate_first_entry_of_type(6);
    activate_first_entry_of_type(0xB);
    activate_first_entry_of_type(0x14);
    activate_first_entry_of_type(0x14);
    activate_first_entry_of_type(1);
    activate_first_entry_of_type(0x10);
    activate_first_entry_of_type(0x1A);
    activate_first_entry_of_type(2);
    activate_first_entry_of_type(0x14);
    activate_first_entry_of_type(0x1C);
    activate_first_entry_of_type(0xE);
    activate_first_entry_of_type(0xC);
    activate_first_entry_of_type(0xD);
    activate_first_entry_of_type(0x1A);
}

