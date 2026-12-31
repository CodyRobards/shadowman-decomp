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

M2C_UNK start_screen_fade(s32, s32, u8, u8, s32);       /* extern */

/**
 * Plays one 0x18-byte screen-fade record (called through a table): passes the s32 mode at +4, duration
 * at +8 and colour bytes at +0xF/+0x13/+0x17 to start_screen_fade, then returns record+0x18, the next
 * record.
 */
void *play_screen_fade_record(void *record) {
    start_screen_fade(M2C_FIELD(record, s32 *, 4), M2C_FIELD(record, s32 *, 8), M2C_FIELD(record, u8 *, 0xF), M2C_FIELD(record, u8 *, 0x13), (s32) M2C_FIELD(record, u8 *, 0x17));
    return record + 0x18;
}

