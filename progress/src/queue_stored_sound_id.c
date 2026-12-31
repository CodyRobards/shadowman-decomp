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

M2C_UNK queue_sound(s16, M2C_UNK, M2C_UNK);       /* extern */
extern s16 gQueuedSoundId;

/**
 * Queues the stored sound id (gQueuedSoundId) as a one-shot sound at near-maximum volume 0x7FFF with
 * byte parameter 0x3F, via queue_sound. Reached through a table, like the neighbouring sound-trigger
 * wrappers.
 */
void queue_stored_sound_id(void) {
    queue_sound(gQueuedSoundId, 0x3F, 0x7FFF);
}

