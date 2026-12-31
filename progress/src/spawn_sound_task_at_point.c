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

void *create_task();
s32 get_sound_group_list_heads();
extern char D_10954C[];
extern s32 gSoundGroupIndex;

/* Positional-sound task payload, stored at task+8 in a 0x10-byte task node:
 * the sound point it plays at, a zeroed word, the level author's sound
 * parameter, and the sound id (0..0x1FE) plus its byte parameter. */
typedef struct SoundTaskPayload {
    void *point;
    s16 field04;
    s16 soundParam;
    u8 pad08[4];
    s16 soundId;
    s8 soundParamByte;
} SoundTaskPayload;

/**
 * Queues a positional sound task for a level sound point. Called by
 * load_level_sound_points for the randomly chosen sound of a type-1 point:
 * if the sound id is in range and a point is given, a 0x10-byte task node
 * (handler D_10954C) is appended to the current sound group's task list,
 * holding the point, the sound id, and the point's two sound parameters.
 * Does nothing for an out-of-range id or a missing point.
 */
void spawn_sound_task_at_point(void *point, s16 soundId, s16 soundParam, s8 soundParamByte) {
    void *task;
    SoundTaskPayload *payload;

    if (((u32) (soundId & 0xFFFF) < 0x1FFU)) {
        if ((point != 0)) {
            task = create_task(*(s32 *)((gSoundGroupIndex * 4) + get_sound_group_list_heads()), 0, 0, D_10954C, 0x10);
            payload = (SoundTaskPayload *)((s8 *)task + 8);
            payload->point = point;
            payload->field04 = 0;
            payload->soundParam = soundParam;
            payload->soundId = soundId;
            payload->soundParamByte = soundParamByte;
        }
    }
}
