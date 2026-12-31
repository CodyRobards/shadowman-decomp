extern const s8 gSoundIdByIndexTable[];
extern u8 gSoundRequestIndex;
void send_audio_sound_request(s32,s16,s32,s32);
void request_indexed_sound(void) { send_audio_sound_request(0, gSoundIdByIndexTable[gSoundRequestIndex], 0, 127); }

