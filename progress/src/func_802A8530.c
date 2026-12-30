extern void update_effect(void);
extern void point_in_trigger_volume(f32, f32, void *);
extern void finish_expired_effect(void *);
extern f32 gEffectFrameTimes;

void func_802A8530(void *arg0) {
    void *temp_a0;
    f32 temp_fv0;

    update_effect();
    temp_a0 = *(void **)((s8 *)arg0 + 8);
    if (*(u8 *)((s8 *)(*(s32 *)((s8 *)arg0 + 0x44) * 0x50 + *(s32 *)((s8 *)temp_a0 + 8)) + 0x33) & 1) {
        *(f32 *)((s8 *)arg0 + 0x70) = *(f32 *)((s8 *)arg0 + 0x70) - (*(f32 *)((s8 *)&gEffectFrameTimes + 4) * *(f32 *)0x216350);
    }
    point_in_trigger_volume(*(f32 *)((s8 *)arg0 + 0x54), *(f32 *)((s8 *)arg0 + 0x58), *(s32 *)((s8 *)arg0 + 0x5C));
    temp_fv0 = *(f32 *)((s8 *)arg0 + 0x30) - *(f32 *)((s8 *)&gEffectFrameTimes + 4);
    *(f32 *)((s8 *)arg0 + 0x30) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        *(f32 *)((s8 *)arg0 + 0x30) = 0.0f;
    }
    if (*(f32 *)((s8 *)arg0 + 0x30) <= 0.0f) {
        finish_expired_effect(arg0);
    }
}

