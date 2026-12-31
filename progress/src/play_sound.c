typedef s16 (*SoundIdRemap)(s16);
typedef struct { s32 innerDistSq; SoundIdRemap idRemap1; SoundIdRemap idRemap2; } SoundTableEntry;
s32 start_sound_voice(s16, s8, s8, s16, f32, u8);
f32 sound_volume_for_distance(void *, s32);
void transform_to_camera_space(void *, s32);
extern SoundTableEntry gSoundTable[];

/**
 * Plays a positional sound. The sound id must be below 0x1FF; the table
 * entry's two optional remap callbacks may rewrite it, and it is validated
 * again afterwards (returning -1 when out of range). With a position, the
 * point is transformed to camera space and the volume is computed from
 * the distance by sound_volume_for_distance using the entry's squared
 * inner distance; without one, full volume (30000) is used. The voice is
 * started with the pitch constant at 0x10068C and returns its result.
 */
s32 play_sound(s16 soundId, s32 position, s32 voiceMode) {
    u8 cameraSpacePos[16];
    SoundTableEntry *entry;
    s32 volume;

    if ((u16)soundId < 0x1FF) {
        entry = &gSoundTable[soundId];
        if (entry->idRemap1 != 0) {
            soundId = entry->idRemap1(soundId);
        }
        if (entry->idRemap2 != 0) {
            soundId = entry->idRemap2(soundId);
        }
        if ((u16)soundId < 0x1FF) {
            goto ok;
        }
    }
    return -1;
ok:
    if (position != 0) {
        transform_to_camera_space(cameraSpacePos, position);
        volume = sound_volume_for_distance(cameraSpacePos, gSoundTable[soundId].innerDistSq);
    } else {
        volume = 0x7530;
    }
    return start_sound_voice(soundId, 0, 0x3F, volume, *(f32 *)0x10068C, voiceMode);
}
