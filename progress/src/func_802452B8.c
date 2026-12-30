typedef struct { f32 x, y, z; } Vec3f;
extern void register_spawn_at(Vec3f *v, s32 a);
extern s32 tick_countdown_timer(void *a);
extern void complete_state_transition(void *a);
extern void queue_sound(s32 a, s32 b, s32 c);
extern void send_audio_sound_request(s32 a, s32 b, s32 c, s32 d);
extern void func_80274A3C(s32 a);

s32 func_802452B8(char *self) {
    char *obj = *(char **)(self + 0xC);
    if (obj == 0) {
        return 1;
    }
{
    Vec3f *src = *(Vec3f **)(obj + 0x6C);
    Vec3f tmp;
    switch ((u32)(*(s32 *)(self + 8))) {
    case 0:
        break;
    case 1:
        tmp = *src;
        register_spawn_at(&tmp, 0x7F);
        *(s32 *)(self + 8) = 2;
        break;
    case 2:
        if (tick_countdown_timer(self) != 0) {
            if (*(s32 *)((char *)src + 0x44) & 0x10010000) {
                queue_sound(0x65, 0x3F, 0x7FFF);
                send_audio_sound_request(10, 0x38, 1, 0x7F);
                func_80274A3C(*(s32 *)(obj + 0x6C));
            }
            *(s32 *)(self + 8) = 4;
        }
        break;
    case 3:
        complete_state_transition(self);
        break;
    }
}
return 1;
}

