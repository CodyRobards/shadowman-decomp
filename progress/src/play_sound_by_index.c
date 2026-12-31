s32 play_sound(s16, s32, s32);
extern const s16 gIndexedSoundIdTable[];

/**
 * Plays the sound whose id is gIndexedSoundIdTable[soundIndex] (-1 in
 * the table means no sound, so nothing plays) at the position stored at
 * +0x54 in the effect record, with voice mode 0. Callers pass small
 * indexes (for example 0xB for the scatter effect) identifying which
 * indexed sound the effect should start with.
 */
void play_sound_by_index(void *effect, s32 soundIndex) {
    s16 soundId = gIndexedSoundIdTable[soundIndex];
    if (soundId != -1) {
        play_sound(soundId, (s32)effect + 0x54, 0);
    }
}
