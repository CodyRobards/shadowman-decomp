#include "common_code_80255E40.h"

s32 func_80113AD0();
s32 func_8024727C();
s32 func_8025DCDC();
s32 func_8025DD44();
s32 func_8026B72C();
s32 func_8026B75C();
s32 func_80296738();

typedef struct { u8 type; s32 id; s32 frame; u8 opaque; u8 fixed; u8 alpha; u8 bank; u8 spin; } Part;
typedef struct { u8 count; Part *parts; } Entry;
typedef struct { s32 unk0; Entry *entries; u8 pad8[0x30]; } Set;
typedef struct { u8 pad0[0x28]; u8 *color; u8 pad2C[0xE]; u16 count; u16 flags; } Model;
typedef struct {
    u8 pad0[0x18];
    f32 rx, ry, rz;
    u8 pad24[0xC];
    f32 scale;
    u8 pad34[0x30];
    Model *model;
    u8 pad68[8];
    u8 alpha;
    u8 pad71[0xF];
    s32 tex;
} Obj;
typedef struct { u8 pad0[8]; Obj *obj; u8 padC[8]; s16 slot; } Arg;
typedef struct {
    u8 pad0[0x30];
    s32 set[4];
    f32 entry[3];
    f32 scale[2];
    f32 alpha[2];
    s32 scalePart[2];
    s32 alphaPart[2];
} State;
typedef struct { s32 pad[2]; s32 tex; s32 padC; } TexRec;
extern Set *D_200E6C[];
extern TexRec D_8002C63C[];
extern State D_8007DB78;
Model *func_802968C0(s32, f32);

void func_8026B17C(Arg *arg0) {
    s32 slot = arg0->slot;
    Set *set;
    Entry *entry;
    Part *part;
    Obj *obj;
    u32 i;
    s32 j;
    u8 *color;

    if (D_8007DB78.set[slot] == -1) {
        return;
    }
    set = &D_200E6C[D_8007DB78.set[slot]][func_8026B72C(slot)];
    if (set == NULL) {
        return;
    }
    entry = &set->entries[(u32) D_8007DB78.entry[slot]];
    if (entry == NULL) {
        return;
    }
    for (i = 0; i < entry->count; i++) {
        part = &entry->parts[i];
        obj = arg0->obj;
        obj->tex = func_80296738(D_8002C63C[part->id].tex);
        obj->model = func_802968C0(part->id, part->frame);
        if (obj->tex == 0 || obj->model == NULL) {
            return;
        }
        if (D_8007DB78.scalePart[slot] == -1) {
            obj->scale = D_8007DB78.scale[slot];
        } else if (D_8007DB78.scalePart[slot] >= 0 && i == D_8007DB78.scalePart[slot]) {
            obj->scale = D_8007DB78.scale[slot];
        } else {
            obj->scale = 1.0f;
        }
        if (D_8007DB78.alphaPart[slot] == -1) {
            obj->alpha = (u32) D_8007DB78.alpha[slot];
        } else if (D_8007DB78.alphaPart[slot] >= 0 && i == D_8007DB78.alphaPart[slot]) {
            obj->alpha = (u32) D_8007DB78.alpha[slot];
        } else {
            obj->alpha = 0xFF;
        }
        if (part->fixed == 1) {
            obj->alpha = part->alpha;
        }
        if (part->opaque == 1) {
            func_8025DCDC(0xFF, 0xFF, 0xFF, 0xFF);
            func_8025DD44(obj->model);
            obj->model->flags &= ~8;
        } else {
            obj->model->flags |= 8;
        }
        if (obj->alpha != 0xFF) {
            Model *model = obj->model;
            color = model->color;
            for (j = 0; j < model->count; j++) {
                color[7] = obj->alpha;
            }
        }
        if (slot == 1) {
            obj->rx = 180.0f;
            obj->ry = 0.0f;
            obj->rz = 0.0f;
        } else {
            obj->rx = 0.0f;
            obj->ry = 180.0f;
            obj->rz = 0.0f;
        }
        if (part->spin & 1) {
            obj->rx = func_80113AD0() % 360;
        }
        if (part->spin & 2) {
            obj->ry = func_80113AD0() % 360;
        }
        if (part->spin & 4) {
            obj->rz = func_80113AD0() % 360;
        }
        func_8026B75C(slot, obj, i);
        if (part->type == 3) {
            obj->tex += part->bank * 0x10;
        }
        func_8024727C(obj, arg0->slot);
    }
}
