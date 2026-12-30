typedef s16 (*Cb80109318)(s16);
typedef struct { s32 unk0; Cb80109318 cb1; Cb80109318 cb2; } E80109318;
s32 start_sound_voice(s16, s8, s8, s16, f32, u8);
f32 sound_volume_for_distance(void *, s32);
void transform_to_camera_space(void *, s32);
extern E80109318 gSoundTable[];

s32 playSound(s16 arg0, s32 arg1, s32 arg2) {
    u8 sp18[16];
    E80109318 *e;
    s32 len;

    if ((u16)arg0 < 0x1FF) {
        e = &gSoundTable[arg0];
        if (e->cb1 != 0) {
            arg0 = e->cb1(arg0);
        }
        if (e->cb2 != 0) {
            arg0 = e->cb2(arg0);
        }
        if ((u16)arg0 < 0x1FF) {
            goto ok;
        }
    }
    return -1;
ok:
    if (arg1 != 0) {
        transform_to_camera_space(sp18, arg1);
        len = sound_volume_for_distance(sp18, gSoundTable[arg0].unk0);
    } else {
        len = 0x7530;
    }
    return start_sound_voice(arg0, 0, 0x3F, len, *(f32 *)0x10068C, arg2);
}
