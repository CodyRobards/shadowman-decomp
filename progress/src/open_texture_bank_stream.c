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

s32 alloc_archive_entry_info(M2C_UNK *, M2C_UNK);              /* extern */
extern s32 gTextureBankStream;
extern M2C_UNK gTextureBankArchive;

/**
 * Opens entry 0 of the texture-bank asset archive and stores its stream block in gTextureBankStream,
 * ready for load_texture_bank to read textures through during startup.
 */
void open_texture_bank_stream(void) {
    gTextureBankStream = alloc_archive_entry_info(&gTextureBankArchive, 0);
}

