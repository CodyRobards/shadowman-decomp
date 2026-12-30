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

s16 start_sound_voice(s16, M2C_UNK, M2C_UNK, s16, f32, s32); /* extern */
M2C_UNK update_sound_voice(s32, s16, M2C_UNK, M2C_UNK, s32, f32); /* extern */
f32 sound_volume_for_distance(M2C_UNK *, s32);                  /* extern */
M2C_UNK transform_to_camera_space(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK gSoundTable;

/**
 * Plays a positional sound at a world position, starting a new voice when voiceId is -1 and updating
 * the existing voice otherwise. The volume is computed from the camera-space distance with
 * sound_volume_for_distance and the base value in the sound's gSoundTable entry; returns the (possibly
 * new) voice id.
 */
s16 start_or_update_positional_sound(s16 voiceId, s16 soundId, M2C_UNK worldPosition) {
    M2C_UNK *soundTable;
    s16 currentVoiceId = voiceId;
    char cameraSpacePosition[0x10];
    f32 volume;

    transform_to_camera_space(cameraSpacePosition, worldPosition);
    soundTable = &gSoundTable;
    volume = sound_volume_for_distance(cameraSpacePosition, (soundTable)[soundId * 3]);
    if (voiceId != -1) {
        update_sound_voice((u8)currentVoiceId, soundId, 0, 0x3F, (s32) (s16) (s32) volume, *(f32 *)0x100690);
    } else {
        currentVoiceId = start_sound_voice(soundId, 0, 0x3F, (s16) (s32) volume, *(f32 *)0x100694, 1);
    }
    return currentVoiceId;
}

