#include "common_code_80255E40.h"

typedef struct {
    f32 x, y, z;
} Vec64180;

typedef struct {
    Vec64180 current;
    Vec64180 desired;
    Vec64180 angles;
    Vec64180 output;
} Camera64180;

typedef struct {
    u8 pad00[0x24];
    Vec64180 target;
    u8 pad30[0x10];
} CameraTarget64180;

typedef struct { u8 pad00[0x24]; Vec64180 target; f32 unk30; f32 matrix[3][3]; } Player64180;
extern Player64180 D_80075568;
extern CameraTarget64180 *D_80075558;
extern struct {
    f32 unused;
    f32 matrix[3][3];
} D_80075598;
extern s32 D_80052774;
extern f32 D_80030C70;
extern s32 D_80072C1C, D_80074E60, D_800751A8;
f32 func_801132A0(f32);
f32 func_80113BE0(f32);
void func_80236A18(f32 *, f32 *, f32 *);

static inline void transform64180(Vec64180 *out, const Vec64180 *in, f32 m[3][3]) {
    out->x = in->x * m[0][0] + in->y * m[0][1] + in->z * m[0][2];
    out->y = in->x * m[1][0] + in->y * m[1][1] + in->z * m[1][2];
    out->z = in->x * m[2][0] + in->y * m[2][1] + in->z * m[2][2];
}

static inline Player64180 *player64180(void) { return &D_80075568; }
void func_80264180(Camera64180 *camera) {
    Vec64180 desired;
    Vec64180 target;
    Vec64180 weights;
    f32 amplitude;
    f32 phase;
    f32 y;
    s32 i;

    switch (D_800751A8) {
    case 0:
        amplitude = func_801132A0((f32)(D_80074E60 + 30) * 0.008726647f) * 75.0f + 125.0f;
        desired.x = player64180()->target.x + amplitude * func_80113BE0((f32)(D_80074E60 + 180) * 0.017453294f);
        y = player64180()->target.y;
        if (D_80074E60 < 300) {
            y += (f32)(300 - D_80074E60);
        }
        desired.y = y;
        desired.z = player64180()->target.z + amplitude * func_801132A0((f32)(D_80074E60 + 180) * 0.017453294f);
        {
CameraTarget64180 *t = D_80075558;
        target.x = t[D_80072C1C].target.x;
        target.y = t[D_80072C1C].target.y;
        target.z = t[D_80072C1C].target.z;
        }
        break;
    case 1:
        amplitude = func_801132A0((f32)(D_80074E60 + 30) * 0.008726647f) * 75.0f + 175.0f;
        phase = func_80113BE0((f32)D_80074E60 * 0.017453294f) * 360.0f;
        desired.x = player64180()->target.x + amplitude * func_80113BE0(phase * 0.017453294f);
        y = player64180()->target.y;
        if (D_80074E60 < 200) {
            y += (f32)(50 - D_80074E60 / 4);
        }
        desired.y = y;
        desired.z = player64180()->target.z + amplitude * func_801132A0(phase * 0.017453294f);
        {
CameraTarget64180 *t = D_80075558;
        target.x = t[D_80072C1C].target.x;
        target.y = t[D_80072C1C].target.y;
        target.z = t[D_80072C1C].target.z;
        }
        break;
    case 2:
        amplitude = (f32)D_80074E60 * 0.4f;
        weights.x = weights.z = amplitude + 80.0f;
        weights.y = 20.0f - amplitude;
        transform64180(&desired, &weights, D_80075568.matrix);
        desired.x += D_80075568.target.x;
        desired.y += D_80075568.target.y;
        desired.z += D_80075568.target.z;
        target.x = D_80075568.target.x;
        target.y = D_80075568.target.y + 40.0f;
        target.z = D_80075568.target.z;
        break;
    }
    camera->desired = desired;
    if (D_80074E60 == 0) {
        camera->current = camera->desired;
    } else {
        for (i = 0; i < (D_80052774 > 0 ? D_80052774 : 1); i++) {
            camera->current.x += (camera->desired.x - camera->current.x) / D_80030C70;
            camera->current.y += (camera->desired.y - camera->current.y) / D_80030C70;
            camera->current.z += (camera->desired.z - camera->current.z) / D_80030C70;
        }
    }
    func_80236A18(&camera->current.x, &target.x, &camera->angles.x);
    camera->angles.x = -camera->angles.x;
    camera->angles.y = -camera->angles.y;
    camera->output = camera->angles;
    D_80074E60 += D_80052774;
}
