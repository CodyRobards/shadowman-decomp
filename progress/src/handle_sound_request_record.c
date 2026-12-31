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

M2C_UNK send_audio_sound_request(s32, s16, s32, s32);          /* extern */

/**
 * Handle one sound-request record: queue a sound request from its fields at +4, +0xA (the sound id),
 * +0xC and +0x10 via send_audio_sound_request, then return the next record at +0x14.
 */
void *handle_sound_request_record(const void *record) {
    send_audio_sound_request(M2C_FIELD(record, const s32 *, 4), M2C_FIELD(record, const s16 *, 0xA), M2C_FIELD(record, const s32 *, 0xC), M2C_FIELD(record, const s32 *, 0x10));
    return record + 0x14;
}

