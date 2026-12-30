typedef struct { f32 x, y, z; } VAED58;
typedef struct { u8 pad0[0x2C]; f32 unk2C; f32 unk30; u8 pad34[0x20]; VAED58 unk54; } OAED58;
typedef struct { u8 pad0[0x6C]; void *unk6C; } BAED58;
typedef struct { u8 pad0[0x1C]; f32 (*unk1C)[4]; } M0AED58;
typedef struct { u8 pad0[8]; u16 unk8; } M1AED58;
typedef struct { M0AED58 *unk0; M1AED58 *unk4; BAED58 *unk8; } AAED58;
f32 func_8011B7E0(f32, f32);
f32 randomOffset(f32);
f32 randomScaled(f32);
void build_euler_matrix(f32 *, void *);
void spawn_effect(s32, VAED58 *, void *, f32, f32, s32);
void spawn_oriented_particle(VAED58 *, void *, f32 *, void *, void *, void *, f32);
void play_sound_by_index(OAED58 *, s32);
void run_contact_callback(OAED58 *, AAED58 *);
void record_contact_hit(void *, BAED58 *, OAED58 *);
extern u8 gParticleVelBase[];
extern u8 D_80036DFC[];
extern u8 gEffectBounced;

void spawn_burst_on_effect_contact(OAED58 *arg0, s32 arg1, AAED58 *arg2) {
    f32 ang[3];
    VAED58 pos;
    f32 mtx[12];
    s32 i;
    f32 r;
    f32 t;
    f32 k;
    f32 c;

    if (arg1 == 2) {
        run_contact_callback(arg0, arg2);
        if (gEffectBounced != 1) {
            arg0->unk30 = 0.0f;
        }
    } else if (arg1 == 1) {
        record_contact_hit(arg2->unk8->unk6C, arg2->unk8, arg0);
        play_sound_by_index(arg0, 6);
        if (gEffectBounced != 1) {
            arg0->unk30 = arg0->unk2C = 0.0f;
        }
    } else if (arg1 == 0) {
        if (gEffectBounced != 1) {
            arg0->unk30 = arg0->unk2C = 0.0f;
        }
    }
    if (arg1 == 0) {
        f32 *n = arg2->unk0->unk1C[arg2->unk4->unk8];
        ang[0] = func_8011B7E0(__builtin_sqrtf(n[0] * n[0] + n[2] * n[2]), -n[1]);
        ang[1] = func_8011B7E0(-n[0], -n[2]);
        ang[2] = 0.0f;
        build_euler_matrix(ang, mtx);
        spawn_oriented_particle(&arg0->unk54, gParticleVelBase, ang, gParticleVelBase, gParticleVelBase, D_80036DFC, 16.0f);
    }
    i = 0;
    r = 75.0f;
    t = 0.15f;
    c = 2.0f;
    spawn_effect(0x29, &arg0->unk54, gParticleVelBase, 8.0f, randomScaled(t) + t, 1);
    k = t;
    do {
        pos = arg0->unk54;
        pos.x += randomOffset(r);
        pos.y += randomOffset(r);
        pos.z += randomOffset(r);
        t = randomScaled(4.0f) + c;
        spawn_effect(0x29, &pos, gParticleVelBase, t, randomScaled(0.45f) + k, 1);
        i++;
    } while (i < 6);
}
