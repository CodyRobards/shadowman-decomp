#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad00[0x38];
    u8 field38;
    u8 pad39[2];
    u8 mode;
    u8 pad3C[0x70 - 0x3C];
    Vec3 pos;
    u8 pad7C[0x84 - 0x7C];
    f32 angle;
    u8 pad88[8];
    u16 field90;
    u8 pad92[6];
    u16 field98;
    s16 field9A;
    s16 field9C;
    u8 pad9E[2];
    s16 fieldA0;
    u8 padA2[2];
    s16 fieldA4;
    s16 fieldA6;
    s16 fieldA8;
    s16 fieldAA;
    s16 fieldAC;
    u8 padAE[0xC8 - 0xAE];
    Vec3 home;
    f32 fieldD4;
} Player;
typedef struct {
    u8 pad0[0x10];
    f32 speed;
    u8 pad14[8];
    f32 angle;
    u8 pad20[4];
    Vec3 pos;
} Obj;

s32 func_80109318(s16, Vec3 *, s32);
s32 func_80113AD0(void);
void func_80270090(u8);
f32 func_802701A4(f32, f32, f32, f32, f32, f32, f32);
void func_80270E0C(f32);
void func_80270E5C(void);
u8 func_80272144(f32, u8);
void func_802745C4(s32, s32, s32, s32);
void func_802776D8(u8);
u8 func_8029001C(void);
void func_80290098(f32);
void func_80290320(void);
void func_8029045C(void);

extern Player *D_8007AFF8;
extern Obj *D_8006A4FC;
extern Obj D_80075568;

void func_8028FAC0(void)
{
    f32 angle;

    D_8006A4FC->speed = 0.0f;
    D_8007AFF8->fieldD4 -= 1.0f;
    if (D_8007AFF8->fieldD4 <= 0.0f) {
        if (D_8007AFF8->field38 == 1) {
            D_8007AFF8->fieldD4 = func_80113AD0() % 63 + 63;
        }
        if (D_8007AFF8->fieldD4 > 227.0f || D_8007AFF8->field38 == 1) {
            if (D_8007AFF8->fieldD4 > 227.0f) {
                func_80109318(0xB1, &D_8006A4FC->pos, 0);
            } else {
                func_80109318(func_80113AD0() % 3 + 0x8E, &D_8006A4FC->pos, 0);
            }
        }
    }
    if (D_8007AFF8->field98 != 0) {
        D_8007AFF8->field98--;
    }
    func_80270E5C();
    switch (D_8007AFF8->mode) {
    case 0:
        func_802745C4(-1, -1, -1, 0);
        break;
    case 1:
        if (D_8007AFF8->field38 == 1) {
            if (func_80272144(1000.0f, 1) != 0 && func_8029001C() == 0) {
                func_80270090(0x14);
            }
        } else {
            func_80270090(2);
        }
        break;
    case 0x14:
        D_8007AFF8->pos.x = D_80075568.pos.x;
        D_8007AFF8->pos.y = D_80075568.pos.y;
        D_8007AFF8->pos.z = D_80075568.pos.z;
        angle = D_8007AFF8->angle + 180.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        D_8006A4FC->angle = angle;
        func_802776D8(D_8007AFF8->mode);
        D_8007AFF8->fieldAC = 0x32;
        D_8007AFF8->fieldAA = 0xFA;
        D_8007AFF8->fieldA0 = 0xC8;
        D_8007AFF8->fieldD4 = func_80113AD0() & 0xF;
        func_80270090(2);
        break;
    case 2:
        if (D_8007AFF8->fieldAC != 0) {
            D_8007AFF8->fieldAC--;
            func_80270E0C((s8)D_8007AFF8->field9C);
        }
        if (D_8007AFF8->fieldA4 != 0) {
            D_8007AFF8->fieldA4--;
            D_8006A4FC->speed = 9.75f;
        } else {
            D_8006A4FC->speed = 0.0f;
            if (D_8007AFF8->fieldA6 != 0) {
                D_8007AFF8->fieldA8--;
                if (D_8007AFF8->fieldA8 < 0) {
                    D_8007AFF8->fieldA6--;
                    D_8006A4FC->speed = -9.75f;
                }
            }
        }
        if (D_8007AFF8->fieldA4 == 0 && D_8007AFF8->fieldA6 == 0) {
            D_8007AFF8->fieldA6 = D_8007AFF8->fieldA4 = (func_80113AD0() & 0xF) + 0xF;
            D_8007AFF8->fieldA8 = func_80113AD0() & 0x1E;
        }
        D_8007AFF8->fieldA0--;
        if (D_8007AFF8->fieldAA != 0) {
            D_8007AFF8->fieldAA--;
            if (D_8007AFF8->fieldAA <= 0) {
                D_8007AFF8->fieldAA = func_80113AD0() & 0x16;
                D_8007AFF8->fieldAC = func_80113AD0() & 0x16;
                if (func_80113AD0() % 100 > 50) {
                    D_8007AFF8->field9C = (func_80113AD0() & 7) + 7;
                } else {
                    D_8007AFF8->field9C = -((func_80113AD0() & 7) + 7);
                }
            }
        }
        if (func_802701A4(D_8007AFF8->home.x, D_8007AFF8->home.y, D_8007AFF8->home.z, D_8006A4FC->pos.x, D_8006A4FC->pos.y, D_8006A4FC->pos.z, 200.0f) != -1.0f || D_8007AFF8->fieldA0 <= 0) {
            D_8007AFF8->field38 = 0;
            if (D_8007AFF8->field90 == 0) {
                func_80290320();
            } else {
                func_8029045C();
            }
        }
        if (D_8007AFF8->field38 == 1) {
            func_80290098(25.0f);
        } else {
            func_80290098(17.0f);
        }
        D_8007AFF8->field9A = 0;
        break;
    }
}
