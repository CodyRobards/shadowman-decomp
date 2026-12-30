f32 randomOffset(f32);
f32 randomScaled(f32);
void *spawn_effect(s32, s32, s32, f32, f32, s32);
void finish_expired_effect(void *);
void update_effect(void);

typedef struct {
    f32 x, y, z;
} Vec_func_802AD6AC;

typedef struct {
    char pad0[0x14];
    f32 unk14;
} S_D_8007DB78_func_802AD6AC;

extern S_D_8007DB78_func_802AD6AC gEffectState;
extern f32 gEffectDelta;

typedef struct {
    char pad0[0x30];
    f32 m30;
    f32 m34;
    char pad38[0x19];
    s8 m51;
    char pad52[0x2];
    Vec_func_802AD6AC m54;
} Rec_func_802AD6AC_arg0;

void func_802AD6AC(Rec_func_802AD6AC_arg0 *arg0) {
    Vec_func_802AD6AC pos;
    Vec_func_802AD6AC vel;
    f32 range;
    f32 base;
    u32 i;

    if (arg0->m51 == 0) {
        update_effect();
        range = *(f32 *)0x216678;
        base = *(f32 *)0x21667C;
        vel.x = vel.z = 0.0f;
        for (i = 0; i < 3; i++) {
            pos = arg0->m54;
            pos.x += randomOffset(range);
            pos.z += randomOffset(range);
            vel.y = randomScaled(range);
            spawn_effect(0x2C, (s32)&pos, (s32)&vel, randomScaled(*(f32 *)0x216680) + base, randomScaled(*(f32 *)0x216684) + base, 1);
        }
    }
    if (arg0->m51 != 2) {
        arg0->m30 -= gEffectState.unk14;
        if (arg0->m30 <= 0.0f) {
            arg0->m30 = 0.0f;
        }
        arg0->m34 += gEffectState.unk14 * *(f32 *)0x216688;
        if (*(f32 *)0x21668C < arg0->m34) {
            arg0->m34 = 0.0f;
        }
    } else {
        arg0->m30 -= gEffectDelta * *(f32 *)0x216690;
    }
    if (arg0->m30 <= 0.0f) {
        if (arg0->m51 != 2) {
            arg0->m51 = 2;
        }
    }
    if (arg0->m30 <= 0.0f) {
        finish_expired_effect(arg0);
    }
}

