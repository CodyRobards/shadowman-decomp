extern const s8 D_201400[];
extern u8 D_8002C970;
void send_audio_sound_request(s32,s16,s32,s32);
void func_80228648(void) { send_audio_sound_request(0, D_201400[D_8002C970], 0, 127); }

