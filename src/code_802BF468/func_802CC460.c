#include "common_code_802BF468.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s32 bone[3]; } Bones;
typedef struct { u8 pad0[0xC]; Vec3f vel; u8 pad18[0xC]; Vec3f pos; } Player;
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
void func_8023E724(void *, s32, Vec3f *, Vec3f *);
void func_802978E4(Vec3f *, Vec3f *, s32);
extern s32 D_8005E6E8;
extern s32 D_80072BD4;
extern s32 D_80072BD8;
extern s32 D_80072C18;
extern f32 D_800754F0;
extern s32 D_80075518;
extern Player D_80075568;

void func_802CC460(u32 count) {
    Vec3f pos;
    Vec3f vel;
    Vec3f offset;
    Vec3f joint;
    s32 bones[3] = { D_80072BD4, D_80072BD8, D_80072C18 };
    u32 n = 3;
    u32 each = count / n;
    u32 i, j;

    for (i = 0; i < n; i++) {
        offset.x = offset.y = offset.z = 0.0f;
        func_8023E724(&D_80075518, bones[i], &offset, &joint);
        if (D_800754F0 + (D_80075568.pos.y - joint.y) - 93.0f > 0.0f) {
            for (j = 0; j < each; j++) {
                pos.x = joint.x + func_8022EBE8(0.64f);
                pos.y = joint.y + func_8022EBE8(0.64f);
                pos.z = joint.z + func_8022EBE8(0.64f);
                vel.x = D_80075568.vel.x * func_8022EC3C(1.0f);
                vel.y = D_80075568.vel.y * func_8022EC3C(1.0f);
                vel.z = D_80075568.vel.z * func_8022EC3C(1.0f);
                func_802978E4(&pos, &vel, D_8005E6E8);
            }
        }
    }
}
