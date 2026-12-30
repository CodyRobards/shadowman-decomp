#define F(e, t, o) (*(t *)((u8 *)(e) + (o)))
s32 create_task();
void *alloc_object();
s32 free_object();
s32 get_sound_group_list_heads();
s32 find_object_spawn_arg();
s32 set_active_model();
extern char D_24F54C[];
extern s32 gSoundGroupIndex;
extern s32 gObjectList;

s32 spawn_unique_object_task(void *arg0, s32 arg1) {
    void *s0;

    s0 = alloc_object();
    set_active_model(gObjectList, F(arg0, s16, 0x24), 1);
    F(s0, u8, 0x71) = F(arg0, u8, 0x25);
    F(s0, u16, 0x7A) = F(arg0, u16, 0x1A);
    F(s0, u16, 0x7C) = F(arg0, u16, 0x1E);
    F(s0, f32, 0x24) = F(arg0, f32, 4);
    F(s0, f32, 0x28) = F(arg0, f32, 8);
    F(s0, f32, 0x2C) = F(arg0, f32, 0xC);
    if (find_object_spawn_arg(s0) != -1) {
        free_object(s0);
        return 0;
    } else {
        F(s0, f32, 0xC) = F(arg0, s32, 0x18);
        F(s0, f32, 0x10) = F(arg0, s32, 0x18);
        F(s0, s32, 0x88) = create_task(*(s32 *)((gSoundGroupIndex * 4) + get_sound_group_list_heads()), s0, arg1, D_24F54C, 0x20000);
        return 1;
    }
    free_object(s0);
    return 0;
}

