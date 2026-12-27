#include "common.h"

f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
s32 func_8023F58C(void *, void *, void *);
s32 func_8023F818(void *, f32);
s32 func_8023FA1C(void *, void *, void *);
s32 func_8025D960(void *);
s32 func_80299D50(s32, s32, s32, f32, f32, s32);
s32 func_802A6448(void *);
s32 func_802A6508(void *, s32);
s32 func_802A6808();
typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 w, x, y, z; } Quat;
typedef struct { char pad0[0x24]; Vec3 v24; } D75568_t;
extern D75568_t D_80075568;
extern Vec3 D_80036B1C;
extern f32 D_8007DB8C;
typedef struct {
    char pad0[0x2C];
    f32 m2C;
    f32 m30;
    char pad34[0x1C];
    u8 m50;
    s8 m51;
    char pad52[2];
    Vec3 v54;
    char pad60[0xC];
    Vec3 v6C;
    char pad78[0xC];
    Vec3 v84;
    Vec3 v90;
} Rec;
void func_802B43A0(Rec *r) {
    Vec3 sp18;
    Vec3 sp28;
    Vec3 sp38;
    Vec3 sp48;
    Quat sp58;
    f32 k;
    u32 i;

    if (r->m51 == 0) {
        func_802A6808();
        r->v84.x += r->v90.x;
        r->v84.y += r->v90.y;
        r->v84.z += r->v90.z;
        if (r->m50 & 2) {
            sp38.x = D_80075568.v24.x - r->v54.x;
            sp38.y = D_80075568.v24.y - r->v54.y;
            sp38.z = D_80075568.v24.z - r->v54.z;
            sp48 = r->v6C;
            func_8025D960(&sp48);
            func_8023FA1C(&sp48, &sp38, &sp58);
            func_8023F818(&sp58, 0.9992f);
            func_8023F58C(&sp58, &sp48, &r->v6C);
            k = *(f32 *)(*(u8 **)0x217BD4 + 0x1C);
            r->v6C.x *= k;
            r->v6C.y *= k;
            r->v6C.z *= k;
        }
    } else if (r->m51 == 1) {
        sp28 = r->v54;
        sp28.x -= r->v6C.x * 2.0f;
        sp28.y -= r->v6C.y * 2.0f;
        sp28.z -= r->v6C.z * 2.0f;
        func_80299D50(0x46, (s32)&sp28, (s32)&D_80036B1C, 8.0f, func_8022EC3C(0.15f) + 0.15f, 1);
        for (i = 0; i < 3; i++) {
            sp18 = sp28;
            sp18.x += func_8022EBE8(75.0f);
            sp18.y += func_8022EBE8(75.0f);
            sp18.z += func_8022EBE8(75.0f);
            func_80299D50(0x46, (s32)&sp18, (s32)&D_80036B1C, func_8022EC3C(4.0f) + 2.0f, func_8022EC3C(0.45f) + 0.15f, 1);
        }
        r->m51++;
    }
    r->m30 -= D_8007DB8C;
    if (r->m30 <= 0.0f) {
        r->m30 = 0.0f;
    }
    if (r->m30 <= 0.0f) {
        if (r->m51 == 0) {
r->v84 = D_80036B1C;
r->m51++;
r->m2C = 20.0f;
r->m30 = 20.0f;
            func_802A6508(r, 0x2D);
        } else {
            func_802A6448(r);
        }
    }
}
