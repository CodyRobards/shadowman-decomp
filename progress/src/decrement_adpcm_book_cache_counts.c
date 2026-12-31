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

extern void *gAdpcmBookCacheList;

/**
 * Ages the ADPCM book cache: walks gAdpcmBookCacheList (linked by the pointer at +0) and decrements
 * each entry's u16 counter at +8 by one, stopping at zero. render_audio_buffer calls it once per audio
 * buffer rendered.
 */
void decrement_adpcm_book_cache_counts(void) {
    u16 count;
    void *entry;

    entry = gAdpcmBookCacheList;
    if (entry != NULL) {
        do {
            count = M2C_FIELD(entry, u16 *, 8);
            if (count != 0) {
                M2C_FIELD(entry, u16 *, 8) = (u16) (count - 1);
            }
            entry = M2C_FIELD(entry, void **, 0);
        } while (entry != NULL);
    }
}

