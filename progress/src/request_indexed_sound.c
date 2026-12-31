extern const s8 gSoundIdByIndexTable[];
extern u8 gSoundRequestIndex;
void send_audio_sound_request(s32,s16,s32,s32);
/**
 * Queues a sound request for the sound id stored at gSoundIdByIndexTable[gSoundRequestIndex]. The
 * other request parameters are fixed: 0, 0 and 127. Has no direct callers, so it is reached through a
 * table.
 */
void request_indexed_sound(void) { send_audio_sound_request(0, gSoundIdByIndexTable[gSoundRequestIndex], 0, 127); }

