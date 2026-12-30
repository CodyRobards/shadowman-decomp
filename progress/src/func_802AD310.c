/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 randomNext();                                /* extern */
f32 randomOffset(f32);                             /* extern */
s32 spawn_scatter_particle(void *, f32 *, f32, f32, s32); /* extern */
s32 finish_expired_effect(void *);                      /* extern */
s32 update_effect();                            /* extern */
extern s32 gEffectFrameTimes;

void func_802AD310(void *arg0) {
    f32 sp18[3];
    f32 temp_fs0;
    f32 temp_fv0;
    register u32 var_s0;
    unsigned var_s0_2;
    void *temp_v0;

    update_effect();
    temp_fv0 = (*(f32 *)((char *)(arg0) + 0x30)) - (*(f32 *)((char *)(&gEffectFrameTimes) + 4));
    (*(f32 *)((char *)(arg0) + 0x30)) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        (*(f32 *)((char *)(arg0) + 0x30)) = 0.0f;
    }
    var_s0 = 0;
    do {/*__repair_loop_weight*/do {
        var_s0 += 1;} while (0);
        spawn_scatter_particle(arg0 + 0x54, arg0 + 0x6C, 0.85f, 15.0f, (randomNext() % 2) + 3);
    } while (var_s0 < 3U);
    temp_v0 = (*(void **)((char *)(arg0) + 0xC));
    if (temp_v0 != NULL) {
        var_s0_2 = 0;
        if ((((*(f32 *)((char *)(temp_v0) + 0)) * (*(f32 *)((char *)(arg0) + 0x54))) + ((*(f32 *)((char *)(temp_v0) + 4)) * (*(f32 *)((char *)(arg0) + 0x58))) + ((*(f32 *)((char *)(temp_v0) + 8)) * (*(f32 *)((char *)(arg0) + 0x5C))) + (*(f32 *)((char *)(temp_v0) + 0xC))) > 0.0f) {
            temp_fs0 = *(f32 *)0x216664;
            (*(f32 *)((char *)(arg0) + 0x30)) = 0.0f;
            do {
                sp18[0] = randomOffset(temp_fs0);
                sp18[1] = randomOffset(temp_fs0);
                sp18[2] = randomOffset(temp_fs0);
                spawn_scatter_particle(arg0 + 0x54, sp18, 0.95f, 15.0f, (randomNext() % 2) + 3);
                var_s0_2 += 1;
            } while (var_s0_2 < 0x20U);
        }
    }
    if ((*(f32 *)((char *)(arg0) + 0x30)) <= 0.0f) {
        finish_expired_effect(arg0);
    }
}

