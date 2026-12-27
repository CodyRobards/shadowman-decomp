#include "common.h"

typedef struct { f32 x, y, z; } Vec3_D6A0;
typedef struct {
    u8 pad0[0x14];
    s8 unk14;
    u8 pad15[0x17];
    u16 unk2C;
    u8 pad2E[0xD];
    u8 state;
    u8 pad3C[8];
    s32 flags;
    u8 pad48[0x14];
    s8 turn;
    u8 pad5D[0xF];
    f32 dist;
    Vec3_D6A0 target;
    u8 pad7C[8];
    f32 unk84;
    u8 pad88[0xA];
    u16 unk92;
    u8 pad94[2];
    u16 unk96;
    u8 pad98[4];
    s16 unk9C;
    s16 unk9E;
    s16 timer;
    u8 padA2[0xE];
    Vec3_D6A0 home;
    u8 padBC[4];
    f32 yaw;
    f32 unkC4;
    f32 unkC8;
    f32 unkCC;
    f32 unkD0;
} Brain_D6A0;
typedef struct { u8 pad0[0x1C]; f32 yaw; u8 pad20[4]; Vec3_D6A0 pos; } Actor_D6A0;

extern Brain_D6A0 *D_8007AFF8;
extern Actor_D6A0 *D_8006A4FC;
extern Actor_D6A0 D_80075568;
extern u16 D_80052776;
extern f32 D_8007B250;
extern f32 D_8007B254;
extern s16 D_80036410[];

s32 func_80109318(s16, Vec3_D6A0 *, s32);
s32 func_80113AD0(void);
void func_8023B094(Actor_D6A0 *);
s32 func_8026F8FC(void);
void func_80270090(u8);
void func_80270E0C(f32);
f32 func_802712B0(f32, f32);
s32 func_80271F88(s32, s32);
s32 func_8027206C(s32, s32);
s32 func_80272100(s32);
f32 func_80272214(f32);
f32 func_80272260(void);
void func_80274A90(s32, s16 *, s32);
void func_802776D8(s32);
s32 func_8028DD98(s32, f32);
void func_8028E114(s32);
void func_8028E3E8(f32, f32, f32, f32);
void func_8026F6BC(u8);
f32 func_802701A4(f32, f32, f32, f32, f32, f32, f32);
void func_80270E5C(void);
s32 func_802745C4(s32, s32, s32, s32);
void func_8028DEC0(void);
void func_8028DFC0(void);

#define WRAP(a) if (a < 0.0f) { a += 360.0f; } if (a > 360.0f) { a -= 360.0f; }

void func_8028D6A0(void)
{
    f32 dist;
    f32 turn;
    f32 a;

    func_80270E5C();
    if (D_8007AFF8->flags & 0x10000000) {
        return;
    }
    D_8007AFF8->flags &= ~0x40;
    if (!(u8)func_8026F8FC()) {
        return;
    }
    D_8007AFF8->timer -= D_80052776;
    if (D_8007AFF8->timer < 0) {
        D_8007AFF8->timer = func_80113AD0() % 127 + 127;
        func_80109318(0x34, &D_8006A4FC->pos, 0);
    }
    D_8006A4FC->yaw = D_8007AFF8->yaw;
    func_8023B094(D_8006A4FC);
    dist = D_8007AFF8->dist;
    if (D_8007AFF8->state >= 2 && D_8007AFF8->state != 21) {
        D_8007B250 = func_80272214(4000.0f);
        if ((u8)func_8028DD98(D_8007AFF8->state, dist) == 1 && D_8007AFF8->unk14 <= 0) {
            D_8007AFF8->unk14 = 0x1E;
            func_80270090(6);
        }
        if (D_8007AFF8->unk92 == 1 || D_8007AFF8->unk92 == 2) {
            a = func_80272260();
            WRAP(a)
            if (a > 170.0f && a < 190.0f) {
                D_8007AFF8->turn *= 0.75f;
            }
            func_80270E0C(D_8007AFF8->turn);
        } else {
            D_8007AFF8->unkD0 = 5.0f;
            if (D_8007AFF8->turn != 0) {
                turn = fabs(D_8007AFF8->turn);
                if (turn < func_802712B0(D_8006A4FC->yaw, D_8007AFF8->unk2C)) {
                    func_80270E0C(D_8007AFF8->turn);
                    if (D_8007AFF8->unk96 == 1) {
                        D_8007AFF8->unkD0 = 10.0f;
                    } else {
                        D_8007AFF8->unkD0 = 0.0f;
                    }
                }
            }
        }
        func_8028E3E8(D_8007AFF8->unkC8, D_8007AFF8->unkCC, D_8007AFF8->unkD0, 0.9f);
        D_8007AFF8->yaw = D_8006A4FC->yaw;
    }
    switch (D_8007AFF8->state) {
    case 0:
        func_802745C4(6, 7, 6, 0x4B);
        return;
    case 1:
        D_8007AFF8->flags |= 0x10000;
        D_8007AFF8->flags &= ~0x08000000;
        func_80272100(21);
        return;
    case 2:
        func_80271F88(12, 0x4B);
        func_8028E114(21);
        break;
    case 21:
        func_8026F6BC(0x25);
        func_80270090(20);
        break;
    case 20:
        D_8007AFF8->unkC4 = 15.0f;
        func_8028DFC0();
        D_8007AFF8->unk92 = 0;
        D_8007AFF8->unkD0 = 5.0f;
        D_8007AFF8->target.x = D_8007AFF8->home.x;
        D_8007AFF8->target.y = D_8007AFF8->home.y;
        D_8007AFF8->target.z = D_8007AFF8->home.z;
        D_8007B254 = func_802701A4(D_8007AFF8->home.x, D_8007AFF8->home.y, D_8007AFF8->home.z, D_8006A4FC->pos.x, D_8006A4FC->pos.y, D_8006A4FC->pos.z, 300.0f);
        if (D_8007B254 != -1.0f) {
            D_8007AFF8->unkD0 = 0.0f;
            D_8007AFF8->target.x = D_80075568.pos.x;
            D_8007AFF8->target.y = D_80075568.pos.y;
            D_8007AFF8->target.z = D_80075568.pos.z;
            D_8007AFF8->unk92 = 2;
        }
        if (D_8007AFF8->unk92 != 0) {
            if (D_8007B250 != -1.0f) {
                D_8007AFF8->unk92 = 1;
                D_8007AFF8->unkD0 = 0.0f;
                D_8007AFF8->target.x = D_80075568.pos.x;
                D_8007AFF8->target.y = D_80075568.pos.y;
                D_8007AFF8->target.z = D_80075568.pos.z;
                D_8007AFF8->unk9C = 4;
            }
            if (D_8007B254 == -1.0f || D_8007B250 == -1.0f) {
                D_8007AFF8->unkD0 = 5.0f;
                D_8007AFF8->unk92 = 0;
                D_8007AFF8->target.x = D_8007AFF8->home.x;
                D_8007AFF8->target.y = D_8007AFF8->home.y;
                D_8007AFF8->target.z = D_8007AFF8->home.z;
            }
        }
        if (D_8007AFF8->unk92 != 0) {
            D_8007AFF8->unk9E = 0;
            D_8007AFF8->turn = 0;
            a = func_80272260();
            WRAP(a)
            if (a < 160.0f || a > 200.0f) {
                D_8007AFF8->flags &= ~0x40;
                func_802776D8(D_8007AFF8->state);
            }
        } else {
            D_8007AFF8->turn = 0;
            D_8007AFF8->unk9E = 1;
            D_8007AFF8->flags &= ~0x40;
            func_802776D8(D_8007AFF8->state);
        }
        D_8007AFF8->flags &= ~0x10000;
        D_8007AFF8->flags |= 0x08000000;
        func_80270090(2);
        break;
    case 12:
        func_80274A90(2, D_80036410, 2);
        func_8028DEC0();
        break;
    case 6:
        func_8027206C(10, 0x64);
        func_80270090(10);
        break;
    case 10:
        if ((u8)func_80272100(2) == 1) {
            func_8027206C(12, 0x4B);
        }
        break;
    }
    a = D_8007AFF8->unk84;
    a += 180.0f;
    WRAP(a)
    D_8006A4FC->yaw = a;
    func_8023B094(D_8006A4FC);
}
