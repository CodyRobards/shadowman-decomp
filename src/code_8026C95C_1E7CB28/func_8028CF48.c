#include "common.h"

void func_8023A0DC(f32, f32, f32, f32 *, void *);
double fabs(double);
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0xC]; f32 vx, vy, vz; u8 pad30[4]; u8 mtx[0x24]; } O28CF48;
typedef struct { u8 pad0[0x74]; f32 unk74; u8 pad78[0x26]; s16 unk9E; u8 padA0[0x10]; f32 unkB0; f32 unkB4; } P28CF48;
void func_8023B094(O28CF48 *);
extern O28CF48 *D_8006A4FC;
extern P28CF48 *D_8007AFF8;
extern s32 D_80052770[];

void func_8028CF48(void)
{
    f32 dir[3];
    f32 x, y, z;
    f32 sx, sy, sz;
    f32 side;
    f32 speed;
    f32 i;
    f32 k;

    x = D_8006A4FC->x;
    y = D_8006A4FC->y;
    z = D_8006A4FC->z;
    func_8023B094(D_8006A4FC);
    side = 0.0f;
    speed = D_8007AFF8->unkB0;
    {
        f32 t = D_8007AFF8->unkB4;
        if (!(fabs(D_8006A4FC->vy - D_8007AFF8->unk74) < 100.0)) {
            side = t;
            if (D_8007AFF8->unk74 < D_8006A4FC->vy) {
                side = -side;
            }
        }
    }
    if (D_8007AFF8->unk9E == 4) {
        speed = D_8007AFF8->unkB0 * 0.1f;
    }
    func_8023A0DC(0.0f, side, speed, dir, D_8006A4FC->mtx);
    sx = 0.0f; sy = 0.0f; sz = 0.0f;
    k = 0.93f;
    x += dir[0]; y += dir[1]; z += dir[2];
    for (i = 0.0f; i < D_80052770[1]; i += 1.0f) { x += dir[0]; x *= k; sx += x; y += dir[1]; z += dir[2]; z *= k; y *= k; sy += y; sz += z; }
    D_8006A4FC->x = x;
    D_8006A4FC->y = y;
    D_8006A4FC->z = z;
    D_8006A4FC->vx += sx;
    D_8006A4FC->vy += sy;
    D_8006A4FC->vz += sz;
}
