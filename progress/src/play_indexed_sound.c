s32 playSound(s16,s32,s32);
extern const s16 gIndexedSoundIdTable[];
/**
 * Looks up soundIndex in gIndexedSoundIdTable (a per-effect s16 sound-id table, -1 = none) and, when
 * an id is present, plays it at position with voice mode 0 via playSound. Used by effect spawners
 * (spawnEffectBurst, fire_weapon_shot, camera aim effects) to play their registered sound.
 */
void play_indexed_sound(s32 position,s32 soundIndex){s16 soundId=gIndexedSoundIdTable[soundIndex];if(soundId!=-1)playSound(soundId,position,0);}
