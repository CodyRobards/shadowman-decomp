#include "common.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 m[3][3]; Vec t; } Mtx43;
typedef struct { u8 r, g, b, a; } Color;
typedef struct {
    s32 phase[256];
    s32 speed[256];
    Vec velocity[256];
    Vec rotation[256];
    Vec origin;
    s32 field200C;
    s32 age;
    s32 count;
} EffectState;
typedef struct { u8 pad00[0x24]; Vec pos; } Instance;
extern void *D_8002C1B0;
extern Color D_8007B340;
extern Instance D_80075568;
void *func_80296738(s32);
void func_80234B70(Vec *);
void func_80239AEC(Vec *, Mtx43 *);
void func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, void *);

void func_80294F10(EffectState *state, Vec *positions, s32 limit, s32 count)
{
    Vec offset;
    Vec delta;
    Vec point;
    Vec velocity;
    Mtx43 matrix;
    s32 i, k;

    D_8002C1B0 = func_80296738(0x17);
    if (D_8002C1B0 == 0) return;
    if (state->age < limit) {
        for (k = 0; k < 4; k++) {
            delta.x = (state->origin.x - positions[k].x) * 0.001953125f;
            delta.y = (state->origin.y - positions[k].y) * 0.001953125f;
            delta.z = (state->origin.z - positions[k].z) * 0.001953125f;
            offset = delta;
            func_80234B70(&offset);
            offset.x *= state->age;
            offset.y *= state->age;
            offset.z *= state->age;
            for (i = count - 1; i >= 0; i--) {
                point = positions[k];
                point.x += delta.x * state->phase[i] - offset.x;
                point.y += delta.y * state->phase[i] - offset.y;
                point.z += delta.z * state->phase[i] - offset.z;
                state->phase[i] = (state->phase[i] + state->speed[i]) & 0x1FF;
                if (D_8002C1B0 != 0)
                    func_8021E990(point.x, point.y, point.z, 32.0f, 32.0f, 1.0f, D_8007B340.r, D_8007B340.g, D_8007B340.b, D_8007B340.a, D_8002C1B0);
            }
        }
    } else if (state->count > 192) {
        s32 size = (state->count - 192) / 2;
        for (k = 0; k < 4; k++) {
            delta.x = (state->origin.x - positions[k].x) * 0.001953125f;
            delta.y = (state->origin.y - positions[k].y) * 0.001953125f;
            delta.z = (state->origin.z - positions[k].z) * 0.001953125f;
            offset = delta;
            func_80234B70(&offset);
            offset.x *= state->age;
            offset.y *= state->age;
            offset.z *= state->age;
            for (i = count - 1; i >= 0; i--) {
                point.x = positions[k].x + delta.x * state->phase[i] - offset.x;
                point.y = positions[k].y + delta.y * state->phase[i] - offset.y;
                point.z = positions[k].z + delta.z * state->phase[i] - offset.z;
                state->phase[i] = (state->phase[i] + state->speed[i]) & 0x1FF;
                if (D_8002C1B0 != 0)
                    func_8021E990(point.x, point.y, point.z, size, size, 1.0f, D_8007B340.r, D_8007B340.g, D_8007B340.b, D_8007B340.a, D_8002C1B0);
            }
        }
    }
    for (i = 0; i < state->count; i++) {
        func_80239AEC(&state->rotation[i], &matrix);
        state->rotation[i].x += 2.0f;
        state->rotation[i].y += 8.0f;
        state->rotation[i].z += 4.0f;
        velocity = state->velocity[i];
        velocity.x *= state->age;
        velocity.y *= state->age;
        velocity.z *= state->age;
        point.x = velocity.x * matrix.m[0][0] + velocity.y * matrix.m[0][1] + velocity.z * matrix.m[0][2];
        point.y = velocity.x * matrix.m[1][0] + velocity.y * matrix.m[1][1] + velocity.z * matrix.m[1][2];
        point.z = velocity.x * matrix.m[2][0] + velocity.y * matrix.m[2][1] + velocity.z * matrix.m[2][2];
        point.x += D_80075568.pos.x;
        point.y += D_80075568.pos.y + 48.0f;
        point.z += D_80075568.pos.z;
        if (D_8002C1B0 != 0)
            func_8021E990(point.x, point.y, point.z, 32.0f, 32.0f, 1.0f, D_8007B340.r, D_8007B340.g, D_8007B340.b, D_8007B340.a, D_8002C1B0);
    }
}
