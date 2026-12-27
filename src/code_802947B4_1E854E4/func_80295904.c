#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec95904;

typedef struct {
    u8 pad0000[0x800];
    Vec95904 points[256];
    Vec95904 angles[256];
    u8 pad2000[0xC];
    void *sound;
    s32 scale;
    s32 start;
    s32 phase;
} ParticleState95904;

typedef struct {
    u8 pad[0x24];
    Vec95904 origin;
} ParticleOrigin95904;

extern ParticleState95904 *D_80036960;
extern ParticleOrigin95904 D_80075568;
extern u8 D_8007B360[4];
extern u8 D_800369F8[], D_80036A58[];
extern s32 D_80052770[], D_80074BB0, D_8002C1B0;

void *func_80109918(s32, s32, u16);
void func_80109A1C(void *);
u32 func_80113AD0(void);
void func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
void func_80239AEC(f32 *, f32 *);
void func_802947B4(void);
void func_80294F10(ParticleState95904 *, u8 *, s32, s32);
s32 func_80296738(s32);


static inline void mul(Vec95904 *out, Vec95904 *in, f32 *m) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    out->x = x * m[0] + y * m[1] + z * m[2];
    out->y = x * m[3] + y * m[4] + z * m[5];
    out->z = x * m[6] + y * m[7] + z * m[8];
}

void func_80295904(void) {
    s32 i;
    Vec95904 point;
    f32 m[12];

    if (D_80036960 == NULL) {
        return;
    }
    if ((D_8002C1B0 = func_80296738(0x17)) == 0) {
        return;
    }

    switch (D_80036960->phase) {
    case 0:
        if (D_80036960->sound == NULL) {
            D_80036960->sound = func_80109918((s32)&D_80075568.origin, 0x7F, 0x1AE);
        }
        if (D_80074BB0 == 0xE) {
            func_80294F10(D_80036960, D_80036A58, 0xA0, 0x100);
        } else {
            func_80294F10(D_80036960, D_800369F8, 0xA0, 0x100);
        }
        if (D_80036960->scale < 0xA0) {
            D_80036960->scale += D_80052770[1];
        } else {
            func_80109A1C(D_80036960->sound);
            D_80036960->sound = func_80109918((s32)&D_80075568.origin, 0x7F, 0x1AD);
            D_80036960->phase++;
        }
        break;
    case 1:
        if (D_80074BB0 == 0xE) {
            func_80294F10(D_80036960, D_80036A58, 0xA0, 0x100);
        } else {
            func_80294F10(D_80036960, D_800369F8, 0xA0, 0x100);
        }

        i = D_80036960->start;
        if (i < 0x100) {
            do {
                D_80036960->points[i].x -= D_80036960->points[i].x / (f32)((s32)func_80113AD0() % 32 + 48);
                D_80036960->points[i].y -= D_80036960->points[i].y / (f32)((s32)func_80113AD0() % 32 + 48);
                D_80036960->points[i].z -= D_80036960->points[i].z / (f32)((s32)func_80113AD0() % 32 + 48);
                point = D_80036960->points[i];
                func_80239AEC(&D_80036960->angles[i].x, m);
                D_80036960->angles[i].x += 4.0f;
                D_80036960->angles[i].y += 16.0f;
                D_80036960->angles[i].z += 8.0f;
                point.x *= (f32)D_80036960->scale;
                point.y *= (f32)D_80036960->scale;
                point.z *= (f32)D_80036960->scale;
                mul(&point, &point, m);
                point.x += D_80075568.origin.x;
                point.y += D_80075568.origin.y + 48.0f;
                point.z += D_80075568.origin.z;
                if (D_8002C1B0 != 0) {
                    func_8021E990(point.x, point.y, point.z, 8.0f, 8.0f, 1.0f,
                                  D_8007B360[0], D_8007B360[1], D_8007B360[2], D_8007B360[3],
                                  D_8002C1B0);
                }
                i++;
            } while (i < 0x100);
        }
        if (D_80036960->start > 0) {
            D_80036960->start -= 2;
        }
        break;
    default:
        return;
    }
    func_802947B4();
}
