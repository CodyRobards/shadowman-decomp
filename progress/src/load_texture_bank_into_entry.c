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

M2C_UNK empty_pre_archive_load_hook(M2C_UNK *, s16);              /* extern */
s32 load_texture_bank(s16, M2C_UNK, s32);               /* extern */
extern M2C_UNK gTextureBankArchive;

/**
 * Loads the texture bank named by the s16 id at entry+0x14 and stores the loaded texture entries at
 * entry+8. It first calls the empty archive-entry hook empty_pre_archive_load_hook with gTextureBankArchive and the
 * bank id (the same hook other archive loaders call before opening an entry), then calls
 * load_texture_bank(bankId, NULL, bankId == 0x35); the third argument selects the alternate allocation
 * arena for bank 0x35.
 */
void load_texture_bank_into_entry(void *entry) {
    s16 textureBankId;

    empty_pre_archive_load_hook(&gTextureBankArchive, M2C_FIELD(entry, s16 *, 0x14));
    textureBankId = M2C_FIELD(entry, s16 *, 0x14);
    M2C_FIELD(entry, s32 *, 8) = load_texture_bank(textureBankId, 0, textureBankId == 0x35);
}

