#include "common.h"

typedef struct { f32 x, y, z; } Vec_A95CC;
typedef struct {
    u8 pad0[0x2C];
    f32 unk2C;
    f32 unk30;
    u8 pad34[0x1C];
    u8 flags;
    u8 pad51[3];
    Vec_A95CC pos;
} Obj_A95CC;
typedef struct { u8 pad[0x6C]; s32 unk6C; } Sub_A95CC;
typedef struct { u8 pad[8]; Sub_A95CC *sub; } Msg_A95CC;
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
void *func_80299D50(s32, Vec_A95CC *, void *, f32, f32, s32);
void func_802A6508(Obj_A95CC *, s32);
void func_802A6588(Obj_A95CC *, Msg_A95CC *);
void func_802BA1E4(s32, Sub_A95CC *, Obj_A95CC *);
extern u8 D_80036B1C[];
extern u8 D_8007BD5C;

void func_802A95CC(Obj_A95CC *obj, s32 type, Msg_A95CC *msg) {
    u32 i;
    Vec_A95CC v;

    if (type == 2) {
        func_802A6588(obj, msg);
        if (D_8007BD5C != 1) {
            obj->unk30 = 0.0f;
        }
    } else {
        if (type == 1) {
            func_802BA1E4(msg->sub->unk6C, msg->sub, obj);
            if (D_8007BD5C != 1) {
                obj->unk30 = obj->unk2C = 0.0f;
            }
        } else {
            if (type == 0) {
                if (D_8007BD5C != 1) {
                    obj->unk30 = obj->unk2C = 0.0f;
                }
            }
        }
    }
    if (D_8007BD5C == 1) {
        f32 t = func_8022EC3C(3.0f);
        f32 k = 0.25f;
        t += 2.0f;
        func_80299D50(0x40, &obj->pos, D_80036B1C, t, func_8022EC3C(k) + k, 1);
    } else {
        f32 range = 75.0f;
        f32 s = 0.15f;
        f32 size = 2.0f;
        f32 base;
        func_80299D50(0x40, &obj->pos, D_80036B1C, 8.0f, func_8022EC3C(s) + s, 1);
        base = s;
        for (i = 0; i < 6; i++) {
            v = obj->pos;
            v.x += func_8022EBE8(range);
            v.y += func_8022EBE8(range);
            v.z += func_8022EBE8(range);
            s = func_8022EC3C(4.0f) + size;
            func_80299D50(0x40, &v, D_80036B1C, s, func_8022EC3C(0.45f) + base, 1);
        }
    }
    if (!(obj->flags & 4)) {
        func_802A6508(obj, 0x32);
        obj->flags |= 4;
    }
}
