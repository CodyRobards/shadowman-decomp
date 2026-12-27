#include "common.h"

typedef struct { u8 pad0[4]; s16 id; } Anim;
typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[0x20];
    u8 unk38;
    u8 pad39[2];
    u8 state;
    u8 unk3C;
    u8 pad3D[3];
    u8 kind;
    u8 pad41[3];
    u32 flags;
    u32 flags48;
    u8 pad4C[8];
    s8 timer;
    u8 pad55[5];
    s16 health;
    u8 pad5C[0x10];
    f32 dist;
    f32 unk70;
    f32 unk74;
    f32 unk78;
    u8 pad7C[0x14];
    u16 unk90;
    u16 unk92;
    u16 unk94;
    u8 pad96[0x76];
    Anim *anim;
} Entity;
typedef struct { u8 pad00[0x10]; s32 unk10; u8 pad14[0x58]; } EntityType;
typedef struct { u8 pad0[0x24]; f32 x; f32 y; f32 z; u8 pad30[4]; s32 rot; } Body;
extern s32 D_800458F0;
extern Body *D_8006A4FC;
extern Entity *D_8007AFF8;
extern u8 D_8007DC04;
extern s16 D_8007B0A2;
extern u8 D_80052777;
extern f32 D_80075568[];
extern const EntityType D_212078[];
extern u8 D_80034650[];
void func_80273BCC(void); void func_80273E28(void); void func_80270E5C(void);
u8 func_8026F8FC(void); u8 func_80272100(s32); void func_8027206C(s32, s32); void func_80272260(Entity *);
void func_80275B84(s32, f32); void func_8023A0DC(f32, f32, f32, f32 *, void *); void func_802745C4(s32, s32, s32, s32);
void func_80271F88(s32, s32); void func_80270090(s32); u8 func_802725CC(s32); u8 func_80272354(s32, s32);
void func_80270430(s32); void func_802705B8(s32); void func_80277528(s32); void func_80275B40(s32, s32, s32, s32);
void func_80277400(s32); void func_802776D8(s32); void func_802747B0(void *, s32); void func_80275274(s32, s32, s32);
u8 func_8026F480(s32, s32); void func_80271F04(s32, s32, s32); void func_80274204(s32); void func_80271370(void);
void func_8026F288(s32, f32); u8 func_8028633C(f32);

void func_80285D10(void) {
    f32 dist;
    f32 v[3];

    if (D_800458F0 != 0 && D_8007DC04 != 5) {
        func_80273BCC();
        func_80273E28();
        if (D_8006A4FC->z < -9800.0f) {
            D_8006A4FC->z = -6900.0f;
        }
        return;
    }
    func_80273BCC();
    func_80270E5C();
    if (!func_8026F8FC()) {
        return;
    }
    if (D_8007AFF8->unk38 == 0xFF) {
        if (func_80272100(D_8007AFF8->state) == 1) {
            func_8027206C(13, 100);
        }
        return;
    }
    func_80272260(D_8007AFF8);
    dist = D_8007AFF8->dist;
    func_80275B84(17, dist);
    switch (D_8007AFF8->state) {
    case 0:
        if (func_80272100(D_8007AFF8->state) == 1) {
            func_8023A0DC(0.0f, 0.0f, 200.0f, v, &D_8006A4FC->rot);
            D_8006A4FC->x += v[0];
            D_8006A4FC->y -= 100.0f;
            D_8006A4FC->z += v[2];
        }
        func_802745C4(-1, -1, 10, 75);
        return;
    case 1:
        func_80271F88(13, 100);
        func_80270090(18);
        return;
    case 2:
        D_8007AFF8->flags &= ~0x8000;
        func_80271F88(9, 75);
        if (func_802725CC(6) != 1 && func_80272354(7, D_212078[D_8007AFF8->kind].unk10) != 1) {
            func_80270430(4);
        }
        break;
    case 16:
        if (!(D_8007AFF8->flags & 0x8000)) {
            func_8027206C(13, 100);
            D_8007AFF8->flags |= 0x8000;
        }
        func_80272100(2);
        break;
    case 4:
        func_802705B8(5);
        break;
    case 11:
        func_80277528(5);
        return;
    case 5:
        func_80275B40(9, 9, 9, 75);
        func_80277400(2);
        if (D_8007AFF8->state == 2) {
            D_8007AFF8->unk94 = 0;
            if (D_8007AFF8->unk16 == D_8007B0A2) {
                D_8007AFF8->unk70 = D_80075568[9];
                D_8007AFF8->unk74 = D_80075568[10];
                D_8007AFF8->unk78 = D_80075568[11];
                D_8007AFF8->flags |= 0x40;
                func_802776D8(22);
                return;
            }
        }
        if (D_8007AFF8->unk94 == 1 || D_8007AFF8->unk3C == 3) {
            return;
        }
        break;
    case 7:
        func_802747B0(D_80034650, 3);
        break;
    case 22:
        func_80277400(23);
        break;
    case 23:
        func_80271F88(5, 0);
        func_80272100(4);
        break;
    case 18:
        func_80275274(17, 75, 21);
        break;
    case 21:
        if (D_8007AFF8->flags & 0x20000) {
            D_8007AFF8->flags &= ~0x20000;
            D_8007AFF8->timer = 75;
        }
        func_80271F88(9, 75);
        D_8007AFF8->timer -= D_80052777;
        if (D_8007AFF8->timer < 0) {
            D_8007AFF8->unk92 = 1;
            func_80270090(2);
        }
        break;
    case 9:
        D_8007AFF8->flags48 &= ~0x1000;
        D_8007AFF8->unk90 = func_8026F480(9, D_212078[D_8007AFF8->kind].unk10);
        D_8007AFF8->flags48 |= 0x1000;
        if (func_80272100(7) == 1 && D_8007AFF8->unk90 == 1) {
            D_8007AFF8->timer = 10;
            func_80270090(2);
        }
        break;
    case 12:
        func_80270090(2);
        break;
    case 14:
        if (D_8007AFF8->anim->id == 18) {
            D_8007AFF8->health = 1;
            D_8007AFF8->flags &= ~0x2000;
        }
        func_80271F04(14, 18, 10);
        func_80272100(13);
        break;
    case 13:
        func_80271F88(16, 75);
        func_80274204(2);
        break;
    case 3:
        func_80271370();
        return;
    case 15:
        func_80271F88(9, 0);
        D_8007AFF8->timer = 40;
        func_80277400(2);
        return;
    case 6:
        func_80277400(10);
        return;
    case 10:
        func_8026F288(2, dist);
        func_80271F88(11, 100);
        func_80272100(2);
        if (D_8007AFF8->state != 2) {
            return;
        }
        func_8027206C(9, 75);
        break;
    }
    if (D_8007AFF8->unk92 != 1 || func_8028633C(dist) != 1) {
        func_80273E28();
    }
}
