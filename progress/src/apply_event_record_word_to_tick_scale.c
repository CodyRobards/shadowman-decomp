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

extern s32 D_8006A504;

/**
 * Event-stream handler (like play_sound_event_record, reached through a table): copies the record's
 * word at +4 into the tick-scaling global D_8006A504 (0x8006A504, also zeroed by
 * init_camera_for_new_scene/reload_current_scene and read by animation/camera motion code; exact
 * meaning unpinned, so the global keeps its D_ name) and returns the next record (record + 8).
 */
void *apply_event_record_word_to_tick_scale(void *record) {
    D_8006A504 = M2C_FIELD(record, s32 *, 4);
    return record + 8;
}

