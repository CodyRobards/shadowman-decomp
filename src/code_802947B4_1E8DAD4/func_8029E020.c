#include "common.h"

typedef struct {
    f32 x, y, z;
} SpiritVec;

typedef struct {
    u8 pad[0x2C];
    s8 *effect;
} SpiritAttachment;

typedef struct {
    SpiritVec pos;
    f32 frame;
    u8 pad10[0x14];
    SpiritVec angles;
    u8 pad30[0x14];
    SpiritAttachment *attachment;
    u8 pad48[4];
    f32 scale, duration, remaining;
    u8 pad58[0x1B];
    s8 active;
} SpiritObject;

typedef struct {
    u8 pad[0x24];
    SpiritVec pos;
} SpiritPlayer;

typedef struct {
    u8 pad[0x14];
    f32 dt;
    u8 pad18[8];
    u8 disabled;
} SpiritTime;

typedef struct {
    u8 pad[0x18];
    SpiritVec angles, pos;
    f32 scale;
    u8 pad34[0x30];
    s32 anim;
    s32 extra0, extra1;
    u8 alpha;
    u8 pad71[0xF];
    u8 *display;
    u8 pad84[0xC];
} SpiritDraw;

typedef struct {
    u8 r, g, b, a;
} SpiritColor;

typedef struct {
    u32 words[0x781];
} SpiritMesh;

typedef struct {
    u32 pad[2];
    SpiritMesh source;
    SpiritMesh copy;
} SpiritMeshes;

extern SpiritPlayer D_80075568;
extern SpiritTime D_8007DB78;
extern SpiritColor D_8007BB00[4];
extern SpiritMeshes *D_8007BB24;
extern u16 D_80075534[];
extern u8 *D_8002C1B0;
extern s32 D_8002C704;

void func_80109A1C(s8 *);
void func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, u8 *);
void func_8025DCDC(u8, u8, u8, u8);
void func_8025DD7C(void *, s32, s32, s32);
u8 func_80260888(void *);
u8 *func_80296738(s32);
s32 func_802968C0(s32, s32);
s32 func_80296A04(s32);
void func_8029DB24(void *);
void func_802A6548(void *, s32);

void func_8029E020(SpiritObject *obj) {
    SpiritVec delta;
    SpiritDraw draw;
    SpiritAttachment *attachment = obj->attachment;
    s32 mode;
    u8 alpha;

    delta.x = obj->pos.x - D_80075568.pos.x;
    delta.y = obj->pos.y - D_80075568.pos.y;
    delta.z = obj->pos.z - D_80075568.pos.z;
    if (obj->active == 0) {
        obj->angles.y += D_8007DB78.dt * 2.5f;
        if (!(D_80075534[0] & 4) &&
            delta.x * delta.x + delta.y * delta.y + delta.z * delta.z < 6400.0f) {
            if (attachment != NULL && attachment->effect != NULL) {
                func_80109A1C(attachment->effect);
            }
            if (func_80260888(obj) == 1) {
                func_802A6548(obj, 0x30);
            } else {
                func_802A6548(obj, 0x2F);
            }
            obj->active = 1;
            obj->remaining = obj->duration = 200.0f;
            D_8007BB24->copy = D_8007BB24->source;
        }
    } else {
        obj->pos.x -= delta.x * 0.25f;
        obj->pos.y -= delta.y * 0.25f;
        obj->pos.z -= delta.z * 0.25f;
        obj->angles.y += D_8007DB78.dt * 8.5f;
        obj->remaining -= D_8007DB78.dt;
        if (obj->remaining <= 0.0f) {
            obj->remaining = 0.0f;
        }
    }
    obj->frame += D_8007DB78.dt;
    if (func_80296A04(0xC) < (s32)obj->frame) {
        obj->frame = 0.0f;
    }
    if (D_8007DB78.disabled != 0 && obj->active == 0) {
        return;
    }
    func_8029DB24(obj);
    if (obj->active != 0) {
        mode = 6;
        alpha = (u32)(obj->remaining / obj->duration * 255.0f);
    } else {
        mode = 4;
        alpha = 255;
    }
    D_8002C1B0 = func_80296738(0x16);
    if (D_8002C1B0 != NULL) {
        D_8007BB00[0].a = D_8007BB00[1].a = D_8007BB00[2].a = D_8007BB00[3].a = (u32)(obj->remaining / obj->duration * 255.0f);
        if (D_8002C1B0 != NULL) {
            func_8021E990(obj->pos.x, obj->pos.y, obj->pos.z, obj->scale, obj->scale, 1.0f,
                          D_8007BB00[0].r, D_8007BB00[0].g, D_8007BB00[0].b, D_8007BB00[0].a, D_8002C1B0);
        }
    }
    draw.display = func_80296738(D_8002C704);
    if (draw.display != NULL) {
        draw.pos = obj->pos;
        draw.angles = obj->angles;
        draw.anim = func_802968C0(0xC, 0);
        draw.extra0 = draw.extra1 = 0;
        draw.scale = obj->scale * 0.005882353f;
        draw.alpha = 255;
        func_8025DCDC(alpha, 0xFF, 0xFF, 0xFF);
        func_8025DD7C(&draw, 4, mode, 0);
    }
}
