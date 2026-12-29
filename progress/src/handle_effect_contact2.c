#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

typedef struct { s32 a, b, c; } Words3;
typedef struct { u8 pad[0x80]; f32 unk80; f32 unk84; f32 unk88; } S_D_8006A510;

f32 randomOffset(f32);
f32 randomScaled(f32);
M2C_UNK spawn_effect(M2C_UNK, f32 *, M2C_UNK *, f32, f32, s32);
M2C_UNK spawn_scaled_particle(f32 *, M2C_UNK *, f32, f32);
M2C_UNK play_effect_sound(void *, M2C_UNK);
M2C_UNK run_contact_callback(void *, void *);
M2C_UNK play_contact_sound(void *);
s32 lookup_effect_kind(u8);
M2C_UNK record_contact_hit(void *, void *, void *);
extern M2C_UNK D_80036B1C;
extern M2C_UNK D_80036DE4;
extern S_D_8006A510 gSweepState;
extern M2C_UNK gEffectContactPos;

void handle_effect_contact2(void *arg0, s32 arg1, void *arg2) {
    f32 sp18[3];
    f32 sp28[3];
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs0g;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fs2;
    void *temp_a1;
    void *temp_s0;

    if (arg1 == 1) {
        temp_a1 = M2C_FIELD(arg2, M2C_UNK **, 8);
        temp_s0 = M2C_FIELD(temp_a1, M2C_UNK **, 0x6C);
        record_contact_hit(temp_s0, temp_a1, arg0);
        *(Words3 *)sp28 = *(Words3 *)&gEffectContactPos;
        if (lookup_effect_kind(M2C_FIELD(temp_s0, u8 *, 0x40)) != 2) {
            temp_fs0 = *(f32 *)0x2168BC;
            sp28[0] += randomOffset(temp_fs0);
            sp28[1] += randomOffset(temp_fs0);
            sp28[2] += randomOffset(temp_fs0);
            temp_fs0f = randomScaled(*(f32 *)0x2168C0) + *(f32 *)0x2168C4;
            temp_fs0 = *(f32 *)0x2168C8;
            spawn_scaled_particle(sp28, &D_80036B1C, temp_fs0f, randomScaled(temp_fs0) + temp_fs0);
        } else {
            temp_fs0 = *(f32 *)0x2168CC;
            sp28[0] += randomOffset(temp_fs0);
            sp28[1] += randomOffset(temp_fs0);
            sp28[2] += randomOffset(temp_fs0);
            temp_fs0 = randomScaled(*(f32 *)0x2168D0) + *(f32 *)0x2168D4;
            spawn_effect(0x2D, sp28, &D_80036B1C, temp_fs0, randomScaled(*(f32 *)0x2168D8) + *(f32 *)0x2168DC, 1);
        }
        play_effect_sound(arg0, 5);
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        return;
    }
    if (arg1 == 2) {
        temp_fs0 = *(f32 *)0x2168E0;
        run_contact_callback(arg0, arg2);
        sp18[0] = gSweepState.unk80 + randomOffset(temp_fs0);
        sp18[1] = gSweepState.unk84 + randomOffset(temp_fs0);
        sp18[2] = gSweepState.unk88 + randomOffset(temp_fs0);
        temp_fs2 = *(f32 *)0x2168E4;
        temp_fs0 = randomScaled(temp_fs2);
        temp_fs1 = *(f32 *)0x2168E8;
        temp_fs1f = *(f32 *)0x2168EC;
        temp_fs0 = temp_fs0 + temp_fs1f;
        temp_fs0g = randomScaled(temp_fs1);
        temp_fs0f = *(f32 *)0x2168F0;
        spawn_effect(3, sp18, &D_80036DE4, temp_fs0, temp_fs0g + temp_fs0f, 1);
        temp_fs0 = randomScaled(temp_fs2) + temp_fs1f;
        spawn_effect(0x34, sp18, &D_80036DE4, temp_fs0, randomScaled(temp_fs1) + temp_fs0f, 3);
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        return;
    }
    if (arg1 == 0) {
        temp_fs0 = *(f32 *)0x2168F4;
        sp18[0] = gSweepState.unk80 + randomOffset(temp_fs0);
        sp18[1] = gSweepState.unk84 + randomOffset(temp_fs0);
        sp18[2] = gSweepState.unk88 + randomOffset(temp_fs0);
        temp_fs2 = *(f32 *)0x2168F8;
        temp_fs0 = randomScaled(temp_fs2);
        temp_fs1 = *(f32 *)0x2168FC;
        temp_fs1f = *(f32 *)0x216900;
        temp_fs0 = temp_fs0 + temp_fs1f;
        temp_fs0g = randomScaled(temp_fs1);
        temp_fs0f = *(f32 *)0x216904;
        spawn_effect(3, sp18, &D_80036DE4, temp_fs0, temp_fs0g + temp_fs0f, 1);
        temp_fs0 = randomScaled(temp_fs2) + temp_fs1f;
        spawn_effect(0x34, sp18, &D_80036DE4, temp_fs0, randomScaled(temp_fs1) + temp_fs0f, 3);
        if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
            play_contact_sound(arg0);
            M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, u8 *, 0x50) | 4);
        }
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
    }
}
