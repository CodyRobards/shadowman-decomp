extern char gFrameTicks[];
typedef struct { u32 a, b, c; } V3;
s32 playSound(s32, void *, s32);
s32 point_in_trigger_volume(f32, f32, s32);
s32 retire_actor(void *);
s32 func_80266D74(s32, void *);
s32 register_actor_spawn(void *, s32);
extern s32 D_24AB48;
extern s32 gFrameCounters;
extern f32 D_8005E9E0;
extern s32 D_8007338C;
extern f32 gFrameDelta;
void func_8024E1F8(void *arg0) {
    char *s0;
    char *s1;
    s32 v1, v0;
    f32 fv0, fa1;
    s0 = *(char **)((char *)arg0 + 8);
    s1 = *(char **)(s0 + 0x6C);
    v1 = *(s32 *)s1;
    if (v1 == 0) {
        *(V3 *)(s1 + 4) = *(V3 *)(s0 + 0x24);
        return;
    }
    v0 = v1 + *(s32 *)((char *)&gFrameTicks);
    *(s32 *)s1 = v0;
    if (v0 >= 6) {
        if ((u32)(*(u16 *)((char *)arg0 + 0x14) - 0x3A) < 2U) {
            D_8007338C = 0x39;
            func_80266D74(2, &D_24AB48);
        }
        {
        f32 g = gFrameDelta;
        f32 o = *(f32 *)(s0 + 0x28);
        fv0 = *(f32 *)(s0 + 0x10) - g;
        fa1 = o + fv0;
        }
        *(f32 *)(s0 + 0x10) = fv0;
        *(f32 *)(s0 + 0x28) = fa1;
        if ((point_in_trigger_volume(*(f32 *)(s0 + 0x24), fa1, *(s32 *)(s0 + 0x2C)) != 0) && (*(f32 *)(s0 + 0x28) < D_8005E9E0)) {
            *(V3 *)(s0 + 0x24) = *(V3 *)(s1 + 4);
            register_actor_spawn(s0, 0);
            playSound(0x151, s0 + 0x24, 0);
            retire_actor(arg0);
        }
    }
    if (*(s32 *)s1 >= 0x12D) {
        *(V3 *)(s0 + 0x24) = *(V3 *)(s1 + 4);
        register_actor_spawn(s0, 0);
        retire_actor(arg0);
    }
}

