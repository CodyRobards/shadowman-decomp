s32 play_sound(s16,s32,s32);
extern const s16 gIndexedSoundIdTable[];
/**
 * Looks up soundIndex in gIndexedSoundIdTable (a per-effect s16 sound-id table, -1 = none) and, when
 * an id is present, plays it at position with voice mode 0 via play_sound. Used by effect spawners
 * (spawn_effect_burst, fire_weapon_shot, camera aim effects) to play their registered sound.
 */
void play_indexed_sound(s32 position,s32 soundIndex){s16 soundId=gIndexedSoundIdTable[soundIndex];if(soundId!=-1)play_sound(soundId,position,0);}
