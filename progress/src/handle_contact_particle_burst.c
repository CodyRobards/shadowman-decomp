f32 func_8011B7E0(f32, f32);
s32 randomNext(void);
f32 randomOffset(f32);
f32 randomScaled(f32);
s32 get_model_frame_count(s32);
void spawn_typed_particle(void *, f32 *, f32, f32, f32, s32, f32, s32);
void spawn_falling_particle(void *, f32 *);
void play_effect_sound(void *, s32);
void run_contact_callback(void *, void *);
void record_contact_hit(s32, void *, void *);
typedef struct { f32 x, y, z; } F32x3;
extern F32x3 gParticleVelBase;

void handle_contact_particle_burst(u8 *arg0, s32 arg1, void **arg2) {
    f32 sp20[3];
    f32 fs;
    f32 fa;
    u32 i;
    f32 c0;
    f32 c1;
    f32 c2;
    f32 c3;
    f32 g;

    c0 = *(f32 *)0x216644;
    c1 = *(f32 *)0x216648;
    c2 = *(f32 *)0x21664C;
    for (i = 0; i < 32U; i++) {
        sp20[0] = randomOffset(c0);
        sp20[1] = randomOffset(c0);
        sp20[2] = randomOffset(c0);
        fs = randomScaled(c1) + c1;
        spawn_typed_particle(arg0 + 0x54, sp20, 0.98f, fs, c2, 4, (f32)((randomNext() % 7) + 1), 0);
    }
    c3 = *(f32 *)0x216650;
    g = *(f32 *)0x216654;
    for (i = 0; i < 5U; i++) {
        sp20[0] = *(f32 *)(arg0 + 0x6C) * (randomScaled(c3) + g);
        sp20[1] = *(f32 *)(arg0 + 0x70) * (randomScaled(c3) + g);
        sp20[2] = *(f32 *)(arg0 + 0x74) * (randomScaled(c3) + g);
        spawn_falling_particle(arg0 + 0x54, sp20);
    }
    if (arg1 == 3) {
        arg0[0x51] = 2;
        *(f32 *)(arg0 + 0x30) = 0.0f;
        return;
    }
    if (arg1 == 1) {
        u8 *t = arg2[2];
        record_contact_hit(*(s32 *)(t + 0x6C), t, arg0);
        arg0[0x51] = 2;
        *(f32 *)(arg0 + 0x30) = 0.0f;
        play_effect_sound(arg0, 2);
        return;
    } else if (arg1 == 2) {
        run_contact_callback(arg0, arg2);
        arg0[0x51] = arg1;
        *(f32 *)(arg0 + 0x30) = 0.0f;
        play_effect_sound(arg0, 2);
        return;
    } else if (arg1 == 0) {
        f32 *s0 = *(f32 **)((u8 *)arg2[0] + 0x1C);
        s0 += *(u16 *)((u8 *)arg2[1] + 8) * 4;
        *(f32 *)(arg0 + 0x84) = func_8011B7E0(__builtin_sqrtf(s0[0] * s0[0] + s0[2] * s0[2]), -s0[1]);
        *(f32 *)(arg0 + 0x88) = func_8011B7E0(-s0[0], -s0[2]);
        *(s32 *)(arg0 + 0x8C) = 0;
        arg0[0x50] |= 4;
        fa = (f32)(get_model_frame_count(0) - 2);
        *(f32 *)(arg0 + 0x2C) = fa;
        *(f32 *)(arg0 + 0x30) = fa;
        *(F32x3 *)(arg0 + 0x6C) = gParticleVelBase;
    } else {
        return;
    }
    play_effect_sound(arg0, 2);
}


