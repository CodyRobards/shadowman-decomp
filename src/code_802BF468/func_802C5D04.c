#include "common_local_source_42949675337.h"

typedef struct { f32 x, y, z; } SwingVec;
typedef struct {
    u8 pad0[0xC];
    SwingVec velocity;
    u8 pad18[4];
    f32 angle;
    u8 pad20[4];
    SwingVec position;
    u8 pad30[4];
    f32 matrix[3][3];
} SwingActor;
typedef struct {
    u8 pad0[0x78];
    s32 active;
    u8 pad7C[0x14];
    u8 *target;
} SwingState;

extern SwingVec D_218414, D_8007BE68;
extern SwingActor D_80075568;
extern u8 D_80075518[];
extern f32 D_8007559C[3][3];
extern SwingState D_8006A510;
extern s32 D_8002D420;

void func_8023DF7C(void *, void *, s32, s32, s32, s32);
void func_802BAAF8(SwingVec *, SwingVec *, f32);
void func_802C5290(void);
void func_802C651C(void);
f32 func_802C880C(void *);
f32 fabsf(f32);

static inline void swingRotate(SwingVec *out, SwingVec *in, f32 m[3][3]) {
    out->x = in->x * m[0][0] + in->y * m[0][1] + in->z * m[0][2];
    out->y = in->x * m[1][0] + in->y * m[1][1] + in->z * m[1][2];
    out->z = in->x * m[2][0] + in->y * m[2][1] + in->z * m[2][2];
}

static inline void swingOffset(SwingVec *out, SwingActor *actor) {
    out->x += actor->position.x;
    out->y += actor->position.y;
    out->z += actor->position.z;
}

void func_802C5D04(void) {
    SwingVec v;
    SwingVec start;
    SwingVec end;
    SwingVec axis;
    f32 angle_1;
    f32 angle_2;
    f32 wrap_1;
    f32 wrap_2;
    f32 height;
    u8 *target_1;
    u8 *target_2;
    u8 *target_3;
    u8 *target_4;

    axis = D_218414;
    D_80075568.velocity.x = 0.0f;
    D_80075568.velocity.y = 0.0f;
    D_80075568.velocity.z = 0.0f;
    if (D_8002D420 & 1) {
        height = 85.99999f;
        v.x = 0.0f;
        v.y = height;
        v.z = 50.0f;
        swingRotate(&start, &v, D_80075568.matrix);
        swingOffset(&start, &D_80075568);
        v = D_80075568.position;
        v.y += height;
        func_802BAAF8(&v, &start, 1.0f);
        target_1 = D_8006A510.target;
        if (target_1 && D_8006A510.active && (target_1[1] & 8)) {
            func_8023DF7C(&D_80075568, D_80075518, 0x34, 0xA, 0x1E, 2);
        }
    } else {
        if (D_8002D420 & 4) {
            v.x = -64.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            swingRotate(&start, &v, D_80075568.matrix);
            swingOffset(&start, &D_80075568);
            v.y = 0.0f;
            v.z = 80.0f;
            swingRotate(&end, &v, D_80075568.matrix);
            swingOffset(&end, &D_80075568);
            func_802BAAF8(&start, &end, 1.0f);
            target_2 = D_8006A510.target;
            if (target_2 && D_8006A510.active && (target_2[1] & 8)) {
                angle_1 = fabsf(func_802C880C(target_2) - D_80075568.angle);
                wrap_1 = 360.0f;
                if (wrap_1 < angle_1) {
                    angle_1 -= wrap_1;
                }
                if (angle_1 < 10.0f || 350.0f < angle_1) {
                    swingRotate(&D_8007BE68, &axis, D_80075568.matrix);
                    func_8023DF7C(&D_80075568, D_80075518, 0x9F, 0xA, 0x1E, 2);
                }
            }
        }
        if (D_8002D420 & 8) {
v.x = 64.0f;v.y = 0.0f;v.z = 0.0f;swingRotate(&start, &v, D_80075568.matrix);swingOffset(&start, &D_80075568);v.x = 64.0f;v.y = 0.0f;v.z = 80.0f;swingRotate(&end, &v, D_80075568.matrix);swingOffset(&end, &D_80075568);
            func_802BAAF8(&start, &end, 1.0f);
            target_3 = D_8006A510.target;
            if (target_3 && D_8006A510.active && (target_3[1] & 8)) {
                angle_2 = fabsf(func_802C880C(target_3) - D_80075568.angle);
                wrap_2 = 360.0f;
                if (wrap_2 < angle_2) {
                    angle_2 -= wrap_2;
                }
                if (angle_2 < 10.0f || 350.0f < angle_2) {
                    swingRotate(&D_8007BE68, &axis, D_80075568.matrix);
                    func_8023DF7C(&D_80075568, D_80075518, 0xA0, 0xA, 0x1E, 2);
                }
            }
        }
        if (D_8002D420 & 2) {
            func_8023DF7C(&D_80075568, D_80075518, 0xA1, 0xA, 0x1E, 2);
        }
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 50.0f;
        swingRotate(&start, &v, D_80075568.matrix);
        swingOffset(&start, &D_80075568);
        v = D_80075568.position;
        func_802BAAF8(&v, &start, 1.0f);
        target_4 = D_8006A510.target;
        if (!target_4 || !D_8006A510.active) {
            D_80075568.velocity.x = 0.0f;
            D_80075568.velocity.y = 0.0f;
            D_80075568.velocity.z = 0.0f;
            func_8023DF7C(&D_80075568, D_80075518, 0x12, 0xA, 0x28, 2);
        } else {
            D_80075568.angle = func_802C880C(target_4);
        }
        func_802C651C();
        func_802C5290();
    }
}
