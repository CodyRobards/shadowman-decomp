typedef struct { f32 x, y, z; } Vec3f;
extern s32 gLevelId;
extern void set_flag(s32);
extern void register_spawn_at(Vec3f *v, s32 a);
extern s32 tick_countdown_timer(void *a);
extern void complete_state_transition(void *a);
extern void func_80274A3C(void *a);

s32 func_802439A0(char *self) {
    char *obj = *(char **)(self + 0xC);
    if (obj == 0) {
        return 1;
    }
{
    char *src = *(char **)(obj + 0x6C);
    Vec3f tmp;
    switch ((u32)(*(s32 *)(self + 8))) {
    case 0:
        break;
    case 1:
        if (gLevelId == 0 && *(u8 *)(src + 0x40) == 0x24) {
            set_flag(0x8C);
        } else {
            tmp = **(Vec3f **)(obj + 0x6C);
            register_spawn_at(&tmp, 0x7F);
        }
        *(s32 *)(self + 8) = 2;
        break;
    case 2:
        if (tick_countdown_timer(self) != 0) {
            func_80274A3C(src);
            *(s32 *)(self + 8) = 3;
        }
        break;
    case 3:
        complete_state_transition(self);
        break;
    }
}
return 1;
}

