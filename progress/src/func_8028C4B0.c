typedef struct {
    u8 pad0[0xC];
    s32 mC;
    u8 pad10[0x2B];
    u8 m3B;
    u8 pad3C[0x4];
    u8 m40;
    u8 pad41[0x3];
    s32 m44;
    u8 pad48[0x12];
    s16 m5A;
    u8 pad5C[0x28];
    f32 m84;
    u8 pad88[0x16];
    s16 m9E;
    u8 padA0[0x18];
    f32 mB8;
    u8 padBC[0x4];
    f32 mC0;
    f32 mC4;
} E8028C4B0;
typedef struct {
    u8 pad0[0xC];
    s16 mC;
    s16 mE;
    s16 m10;
} Sub64_8028C4B0;
typedef struct {
    u8 pad0[0x1C];
    f32 m1C;
    u8 pad20[0x44];
    Sub64_8028C4B0 *m64;
} G8028C4B0;
typedef struct {
    u8 pad0[4];
    u16 m4;
    u8 pad6[0x66];
} Rec212078_8028C4B0;

s32 playSound(s32, s32, s32, s32);
s32 randomNext(void);
s32 screen_fade_active(void);
s32 func_8023B094(G8028C4B0 *);
s32 flag_is_set(s32);
void apply_actor_damage(void);
void run_actor_move_step(void);
void set_actor_state(s32);
void func_8028C79C(void);
void func_80274A90(s32, void *, s32);
void play_actor_anim(s32, s32);
u8 set_state_if_anim_done(u8);
void func_802D2B40(s32);
extern Rec212078_8028C4B0 gWeaponInfo[];
extern s32 D_800458F0;
extern s32 gFrameTicks;
extern G8028C4B0 *gBody;
extern E8028C4B0 *gActor;
extern u8 D_8003632C[];

void func_8028C4B0(void) {
    s32 r;
    f32 a;
    f32 lim;

    s32 mc;
    E8028C4B0 *e = gActor;
    mc = e->mC;
    if (e->m44 & 0x10000000) {
        return;
    }
    if (D_800458F0 != 0 || mc == 0) {
        if (gActor->m3B != 0) {
            return;
        }
        if (screen_fade_active() != 0) {
            return;
        }
        gActor->m44 |= 0x10;
        return;
    }
    if (flag_is_set(0x83) == 0) {
        gActor->m44 |= 0x10;
        return;
    }
    gActor->mC4 -= (f32)gFrameTicks;
    if (gActor->mC4 < 0.0f) {
        r = randomNext();
        gActor->mC4 = r % 127 + 127;
        playSound(0x12, (s32)gBody + 0x24, 0, r / 127);
    }
    if (gActor->m9E == -1) {
        run_actor_move_step();
    }
    if ((s16)gWeaponInfo[gActor->m40].m4 / 2 >= gActor->m5A) {
        gActor->mC0 = 1.0f;
    }
    apply_actor_damage();
    gBody->m64->mC = 0;
    gBody->m64->mE = 0;
    gBody->m64->m10 = 0;
    func_8023B094(gBody);
    switch (gActor->m3B) {
    case 1:
        set_actor_state(2);
        break;
    case 2:
        func_8028C79C();
        break;
    case 12:
        func_80274A90(2, D_8003632C, 1);
        break;
    case 0:
        play_actor_anim(0, 100);
        if (set_state_if_anim_done(gActor->m3B) == 1) {
            func_802D2B40(15);
        }
        break;
    case 14:
        gActor->m44 &= ~0x2000;
        set_actor_state(2);
        break;
    }
    a = gActor->m84;
    a += 180.0f;
    gActor->mB8 = gBody->m1C;
    if (a < 0.0f) {
        a += 360.0f;
    }
    lim = 360.0f;
    if (lim < a) {
        a -= lim;
    }
    gBody->m1C = a;
    func_8023B094(gBody);
}

