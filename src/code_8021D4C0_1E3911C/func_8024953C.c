#include "common.h"

typedef struct { u8 pad0[0x12]; u16 radius; } Info;
typedef struct { f32 x, y, z; u8 padC[0x58]; Info *info; } Actor;
extern Actor *D_8006A4FC;
extern void *memset(void *, int, unsigned int);
f32 func_8022EC3C(f32);
f32 func_8022EBE8(f32);
void *func_80299D50(s32, void *, void *, f32, f32, s32);
void func_8024953C(void) {
    f32 vel[3];
    f32 pos[3];
    s32 i;

    func_8011BA20(vel, 0, 0xC);
        func_80299D50(3, D_8006A4FC, vel, func_8022EC3C(16.0f) + 4.0f, func_8022EC3C(0.125f) + 0.1f, 1);
    for (i = 0; i < 8; i++) {
        pos[0] = D_8006A4FC->x + func_8022EBE8(D_8006A4FC->info->radius);
        pos[1] = D_8006A4FC->y + func_8022EBE8(D_8006A4FC->info->radius);
        pos[2] = D_8006A4FC->z + func_8022EBE8(D_8006A4FC->info->radius);
        func_80299D50(15, pos, vel, func_8022EC3C(4.0f) + 3.0f, func_8022EC3C(0.2f) + 0.2f, 1);
    }
}
