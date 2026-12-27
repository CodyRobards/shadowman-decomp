#include "common.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad00[0xC];
    s32 unkC;
    s32 unk10;
    u8 pad14[2];
    s16 node;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[2];
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x17];
    u8 unk3B;
    u8 unk3C;
    u8 pad3D[3];
    u8 kind;
    u8 pad41[3];
    s32 unk44;
    s32 unk48;
    u8 pad4C[3];
    s8 unk4F;
    u8 pad50[0x1C];
    f32 unk6C;
    Vec dest;
} Brain;
typedef struct { u8 pad[0x24]; Vec pos; } Actor;
typedef struct { s32 kind; Vec pos; u8 pad[0x24]; } Node;
typedef struct { u8 pad[0x30]; f32 height; u8 pad34[0x38]; } KindInfo;
typedef struct { u8 pad[0x18]; s16 unk18; u8 pad1A[0x1A]; } WeaponInfo;

extern Brain *D_8007AFF8;
extern Actor *D_8006A4FC;
extern Actor D_80075568;
extern Node *D_80036944;
extern s32 *D_8003694C;
extern s32 D_800311FC;
extern s32 D_80074BB0;
extern KindInfo D_212078[];
extern WeaponInfo D_209890[];
extern s16 D_8007B0A2;
extern f32 D_8007B0A4;
extern f32 D_8007B00C;
extern f32 D_8007B010;

s32 func_80113AD0(void);
void func_80273FB8(void);
void func_80270090(u8);
s16 func_80274C6C(s16, s16);
s16 func_80292344(s16);
s32 func_8029224C(void);
void func_802776D8(s32);
void func_8026F800(u8);
void func_8026FCC4(Vec, Vec, f32);
u16 func_80276148(void);
f32 func_80272260(void);
f32 func_80272214(f32);
s32 func_8026EFD4(void);

static inline void setDest(s16 node) {
    s32 index = node;
    func_8029224C();
    D_8007AFF8->dest.x = D_80036944[index].pos.x;
    D_8007AFF8->dest.y = D_80036944[index].pos.y;
    D_8007AFF8->dest.z = D_80036944[index].pos.z;
}

void func_802705B8(s32 arg0) {
    Vec from;
    Vec to;
    s16 node;
    s16 next;
    s16 near;
    s32 link;
    s16 state;
    f32 angle;
    s32 mode = D_8007AFF8->unk3C;

    if (D_8007AFF8->unk20 != -1) {
        D_8007AFF8->unk18 = D_8007AFF8->unk22 = D_8007AFF8->unk20;
    }
    if (D_8007AFF8->unk22 == -1) {
        if (D_8007AFF8->unk4F != 0) {
            D_8007AFF8->unk22 = D_8007AFF8->unk18;
        }
    }
    if (D_8007AFF8->unk22 != -1) {
        if (mode != 3) {
            func_80270090(0xB);
            return;
        }
        if (D_8007AFF8->unk22 == -2) {
            D_8007AFF8->unk18 = D_8007B0A2;
        }
        node = D_8007AFF8->node;
        if (D_8007AFF8->unk18 == D_8007B0A2 && D_800311FC == D_8007AFF8->unk18) {
            link = D_8003694C[node];
            if (link == -1) {
                if (D_8007AFF8->kind == 0x24 && func_80113AD0() % 100 < 50 && (D_8007AFF8->unk48 & 0x1000)) {
                    D_8007AFF8->unk3C = 2;
                    D_8007AFF8->unk22 = link;
                    func_80273FB8();
                    return;
                }
                D_8007AFF8->unk44 &= ~0x8000;
                D_8007AFF8->unk4F = 0;
                D_8007AFF8->unk3C = 2;
                func_80270090(0x10);
                return;
            }
        }
        next = func_80274C6C(D_8007AFF8->node, D_8007AFF8->unk18);
        D_8007AFF8->unk1E = node;
        if (next == -1) return;
        if (next == node && D_8007AFF8->unkC == 0 && D_8007AFF8->unk4F == 0) {
            D_8007AFF8->unk22 = -1;
            func_80273FB8();
            return;
        }
        if (D_8007AFF8->unk4F != 0) {
            if (--D_8007AFF8->unk4F <= 0) {
                D_8007AFF8->unk22 = -1;
            }
        }
        node = next;
        D_8007AFF8->unk1A = node;
        setDest(node);
        D_8007AFF8->unk3C = 3;
        D_8007AFF8->unk44 |= 0x40;
        func_802776D8(5);
        return;
    }
    D_8007AFF8->unk22 = -1;
    D_8007AFF8->unk44 &= ~0x40000000;
    if (D_8007AFF8->unkC != 0) {
        if (D_8007AFF8->unk10 == 0) {
            D_8007AFF8->unk10 = D_8007AFF8->unkC;
        }
        D_8007AFF8->unk44 |= 0x40;
        func_8026F800(D_8007AFF8->unk3B);
        return;
    }
    D_8007AFF8->dest.x = D_80075568.pos.x;
    D_8007AFF8->dest.y = D_80075568.pos.y;
    D_8007AFF8->dest.z = D_80075568.pos.z;
    to.x = D_80075568.pos.x;
    to.y = D_80075568.pos.y + -70.0f;
    to.z = D_80075568.pos.z;
    from.x = D_8006A4FC->pos.x;
    from.y = D_8006A4FC->pos.y + D_212078[D_8007AFF8->kind].height + 60.000004f;
    if (D_8007AFF8->kind == 0x1F) {
        to.y += 100.0f;
    }
    from.z = D_8006A4FC->pos.z;
    D_8007B0A4 = D_8007AFF8->unk6C;
    if (D_8007B0A4 == -1.0f) {
        func_8026FCC4(from, to, 1.0f);
        return;
    }
    D_8007AFF8->unk6C = -1.0f;
    D_8007AFF8->unk44 &= ~0x400;
    if (D_8007AFF8->unk48 & 0x1000) {
        D_8007B0A4 = 1.0f;
    }
    if (D_8007B0A4 == 0.0f) {
        D_8007AFF8->unk44 |= 0x40000000;
    }
    if (func_80276148() == 0) {
        func_80273FB8();
        return;
    }
    if (D_8007AFF8->unk44 & 0x1000000) {
        state = mode;
        if (state != 3) {
            func_80270090(0xB);
            return;
        }
        near = func_80292344(D_8007AFF8->node);
        setDest(near);
        D_8007AFF8->unk18 = D_8007AFF8->unk1A = near;
        D_8007AFF8->unk3C = 3;
        D_8007AFF8->unk44 |= 0x40;
        func_802776D8(5);
        return;
    }
    if (D_209890[D_80074BB0].unk18 == 0) {
        if (D_8007B0A4 > 0.0f) {
            D_8007AFF8->unk44 &= ~0x40000000;
            func_80273FB8();
            return;
        }
        D_8007B0A4 = 0.0f;
    }
    if (D_8007B0A4 > 0.0f) {
        D_8007AFF8->unk44 &= ~0x40000000;
        if (func_80276148() != 9 && func_80276148() >= 7 && !(D_8007AFF8->unk48 & 0x800) && D_8007AFF8->unk4F == 0 &&
            (func_80113AD0() & 0x7F) > 60) {
            D_8007AFF8->unk4F = (func_80113AD0() & 3) + 2;
            D_8007AFF8->unk18 = D_8007AFF8->unk22 = D_8007B0A2;
        }
        if (func_80276148() != 9) {
            if (D_8007AFF8->unkC != 0) {
                D_8007AFF8->unk10 = D_8007AFF8->unkC;
                return;
            }
            func_80273FB8();
            return;
        }
        D_8007AFF8->unk18 = D_8007AFF8->unk22 = D_8007B0A2;
        return;
    }
    D_8007AFF8->unk44 &= ~0x40;
    D_8007AFF8->unk3C = 4;
    if (func_80276148() == 1) {
        angle = func_80272260();
        if (func_80272214(1000.0f) == -1.0f || angle < D_8007B00C || angle > D_8007B010) {
            func_80273FB8();
            return;
        }
    }
    if (func_80276148() == 2) {
        angle = func_80272260();
        if (func_80272214(1500.0f) == -1.0f || angle < D_8007B00C || angle > D_8007B010) {
            func_80273FB8();
            return;
        }
    }
    if (func_80276148() == 3) {
        if (func_80272214(1500.0f) == -1.0f) {
            func_80273FB8();
            return;
        }
    }
    if (func_80276148() == 4) {
        if (func_80272214(3000.0f) == -1.0f) {
            func_80273FB8();
            return;
        }
    }
    D_8007AFF8->unk4F = 0;
    func_802776D8((u8)arg0);
    func_8026EFD4();
}
