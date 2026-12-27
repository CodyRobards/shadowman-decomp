#include "common_code_802BF468.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad00[8]; s16 kind; u8 pad0A[0x2A]; } SceneEntry;
typedef struct { s32 unk00, kind; u8 pad08[0xC]; } MapEntry;
typedef struct { u16 unk00, unk02; s16 index; } SceneIndex;
typedef struct { u8 pad00[0x12]; s16 m12; } Model;
typedef struct {
    s16 m0, m2, m4;
    u8 pad06[0x18];
    s16 m1E, m20, m22;
    u8 pad24[0xC];
    void *m30, *m34;
    u8 pad38[6];
    s16 count;
    void *m40, *m44;
    u16 *m48;
} Anim;
typedef struct {
    u8 pad00[0xC];
    Vec rot;
    u8 pad18[0xC];
    Vec pos;
    f32 m30;
    u8 m34[0x30];
    Model *model;
    s32 m68;
    Anim *anim;
    u8 pad70;
    s8 room;
    u8 pad72[6];
    u16 m78;
    u8 pad7A[4];
    u16 m7E;
    s32 m80;
} Instance;
typedef struct { Instance *a; Anim *b; } Pair;
typedef struct { u8 pad00[8]; Instance *m8; Anim *mC; u8 pad10[0xC]; Instance *m1C; Anim *m20; } Block45930;
typedef struct { u8 pad00[4]; s32 value; s32 m8; } SubSlot;
typedef struct { u8 pad00[0x16]; s16 m16; SubSlot slots[5]; u8 pad54[4]; } Slot;
typedef struct { s16 pad00[2]; s16 m4, m6, m8, mA; } Block75F58;
typedef struct { s32 f00, f04, f08, f0C, f10, f14, f18, f1C; } Block2DBD0;
typedef struct { s32 x, y, z; } IVec;
typedef struct { u8 pad00; u8 m1; u8 pad02[0x21]; u8 m23; u8 pad24[0x68]; u8 m8C; u8 m8D; } Save;
extern SceneEntry D_209890[];
extern MapEntry D_21A15C[];
extern Block2DBD0 D_8002DBD0;
extern s32 D_800305B8;
extern struct { u8 pad00[0x14]; s32 flags; } D_80030E40;
extern u8 D_800374B4[], D_8003A4F4[], D_8004AE48[];
extern s32 D_80044E80, D_80044E8C;
extern s16 D_80044EA0[];
extern Slot D_80044EB0[];
extern struct { s16 m0; } D_8004541C;
extern void *D_80045438;
extern f32 D_80045440;
extern s32 D_8004563C;
extern SceneIndex D_80045640[];
extern u8 D_8004566C[];
extern Block45930 D_80045930;
extern s32 D_8005EA14, D_8006196C;
extern s32 D_80072BC0, D_80072BC4, D_80072BC8, D_80072BCC, D_80072BD0, D_80072BD4, D_80072BD8, D_80072BDC, D_80072BE0, D_80072BE4, D_80072BE8;
extern s32 D_80072BF0, D_80072BF4, D_80072BF8, D_80072C00, D_80072C04, D_80072C08, D_80072C0C, D_80072C10, D_80072C14, D_80072C18, D_80072C1C;
extern s32 D_80074BB0, D_800752D0;
typedef struct { u8 pad00[8]; Instance *m8; } Node;
extern Node *D_80075510;
extern Anim D_80075518;
extern void *D_80075560;
extern Instance D_80075568;
extern s32 D_800755F8;
extern Block75F58 D_80075F58;
extern u8 D_8007BD98;
extern Vec D_8007BDA8, D_8007BDB8;
extern IVec D_8007BDE8, D_8007BE68, D_8007BEB8;
extern s32 D_8007BDF4;
extern u8 D_8007BDF8;
extern s32 D_8007BE2C, D_8007BE7C;
extern struct { s32 x, y; } D_8007BE98;
extern Save D_8007DB78;
extern u8 D_8007DB79, D_8007DC04, D_8007DC05;

void *func_801043F8(s32, s32, s32);
s32 func_8021DD0C(void *, s16);
void func_8023B094(Instance *);
void func_8023CEE0(Instance *, Anim *);
void func_8023DCBC(void *);
void func_8023DF7C(Instance *, Anim *, s32, s32, s32, s32);
void func_8023EC64(Model *, Anim *);
u8 func_8025FEA0(s32);
void func_80267600(void);
void func_8026E26C(s32);
void func_802BDFA8(f32, f32, f32);
void func_802BE0A8(f32, f32, f32);
void func_802BF468(s32);
void func_802BF8EC(void);
void func_802BFC3C(void);
void func_802CC1F0(void);
void func_802D0B28(s32, s32, s32);

void func_802BFE08(void)
{
    s32 i, j;
    s16 index;
    Slot *slot;

    D_8007BD98 = D_209890[D_80074BB0].kind;
    if (D_80074BB0 == 8 && D_21A15C[D_800305B8].kind == 0x10) {
        D_80075568.pos.x = 21586.0f;
        D_80075568.pos.y = 2763.0f;
        D_80075568.pos.z = -2300.0f;
    }
    if (D_209890[D_80074BB0].kind == 0) D_8004563C = 1;
    else D_8004563C = 0;
    D_80045930.m8 = &D_80075568;
    D_80045930.mC = &D_80075518;
    D_80045930.m1C = &D_80075568;
    D_80045930.m20 = &D_80075518;
    func_8023DCBC(D_800374B4);
    D_800752D0 = 0;
    D_80075568.anim = &D_80075518;
    D_80075518.m30 = D_8003A4F4;
    D_80075518.m34 = D_800374B4;
    D_80075518.m0 = D_80075518.m2 = D_80075518.m4 = -1;
    D_80075518.m1E = D_80075518.m20 = D_80075518.m22 = -1;
    func_8023DF7C(&D_80075568, &D_80075518, 1, 0xA, 0, 2);
    D_800755F8 = 0;
    if (D_209890[D_80074BB0].kind == 0) {
        D_8007BDF8 = 0;
        index = D_80045640[D_8004563C].index;
        D_80030E40.flags = 0;
    } else {
        D_8007BDF8 = 1;
        func_802BF8EC();
        if (D_80045640[D_8004563C].index != -1) index = D_80045640[D_8004563C].index;
        else index = D_80044EA0[D_8007DB79];
        D_80030E40.flags = D_8004566C[D_8007DB79];
        if (D_80030E40.flags & 1) func_8026E26C(0x40);
        if (D_80030E40.flags & 2) func_8026E26C(0x41);
        if (D_80030E40.flags & 4) func_8026E26C(0x42);
        if (D_80030E40.flags & 8) func_8026E26C(0x43);
    }
    D_80045438 = D_80075568.m34;
    D_80075568.m68 = 0;
    D_80075568.m30 = 1.0f;
    if (D_80074BB0 == 0x10 && (func_8025FEA0(0x10) + func_8025FEA0(0x11) + func_8025FEA0(0x1C) == 3 || D_8007DC04 == 4)) {
        if (D_8004563C < 2) {
            index = 5;
            D_8007BDF8 = 0;
            D_8007BD98 = 0;
        }
    }
    D_80075568.model = func_801043F8(0x8D40, 2, 0);
    D_80075560 = func_801043F8(0xA28, 2, 0);
    D_80075568.m80 = func_8021DD0C(D_8004AE48, index);
    func_802BFC3C();
    if (D_209890[D_80074BB0].kind == 1 && D_8007DC05 != 0) func_802BF468(0);
    D_80075518.count = *D_80075518.m48;
    D_80075518.m40 = func_801043F8(D_80075518.count * 0x40, 2, 0);
    D_80075518.m44 = func_801043F8(D_80075518.count * 0x30, 2, 0);
    D_80072BE4 = 3;
    D_80072BE0 = 2;
    D_80072BDC = 1;
    D_80072C14 = 0xA;
    D_80072BF8 = 0xB;
    D_80072C08 = 0xC;
    D_80072BCC = 0xD;
    D_80072C0C = 6;
    D_80072BF4 = 7;
    D_80072C00 = 8;
    D_80072BC8 = 9;
    D_80072C1C = 4;
    D_80072C18 = 5;
    D_80072BD8 = 0;
    D_80072BF0 = 0x12;
    D_80072C10 = 0x13;
    D_80072BD4 = 0x14;
    D_80072BC4 = 0x15;
    D_80072BE8 = 0xE;
    D_80072C04 = 0xF;
    D_80072BD0 = 0x10;
    D_80072BC0 = 0x11;
    func_8023EC64(D_80075568.model, &D_80075518);
    D_80075568.m7E |= 0xC;
    func_8023B094(&D_80075568);
    D_80075518.m0 = -1;
    D_80075518.m2 = -1;
    func_8023DF7C(&D_80075568, &D_80075518, 0, 0xA, 0, 2);
    func_8023CEE0(&D_80075568, &D_80075518);
    func_802D0B28(D_8005EA14, D_80075568.room, 1);
    func_802BDFA8(D_80075568.pos.x, D_80075568.pos.y, D_80075568.pos.z);
    func_802BE0A8(D_80075568.pos.x, D_80075568.pos.y, D_80075568.pos.z);
    if (D_8007DB78.m23 == 0) {
        func_80267600();
        func_802CC1F0();
    }
    if (D_80074BB0 == 0x14 || D_8007DB78.m8D == 0) {
        D_80075F58.m4 = -1;
        D_80075F58.m6 = -1;
        D_80075F58.m8 = -1;
        D_80075F58.mA = -1;
    }
    D_8007BE2C = 0;
    D_8007BE98.x = D_8007BE98.y = 0;
    D_8007BDE8.x = D_8007BDE8.y = 0;
    D_8007BDE8.z = 0;
    D_80075568.rot.x = 0.0f;
    D_80075568.rot.y = 0.0f;
    D_80075568.rot.z = 0.0f;
    D_8007BDA8 = D_80075568.rot;
    D_8007BDB8 = D_80075568.pos;
    D_8002DBD0.f18 = 0;
    D_8002DBD0.f08 = 0;
    D_8002DBD0.f00 = 0;
    D_8002DBD0.f10 = 0;
    D_8002DBD0.f0C = 0;
    D_8002DBD0.f1C = 0;
    D_8002DBD0.f04 = -1;
    D_8002DBD0.f14 = -1;
    D_80044E80 = 0;
    D_8006196C = 0;
    D_80075568.model->m12 = 0x82;
    D_8004541C.m0 = 0;
    for (i = 0; i < 15; i++) {
        slot = &D_80044EB0[i];
        for (j = 0; j < 5; j++) {
            slot->slots[j].value = -1;
            slot->m16 = 0;
        }
    }
    if (D_80045440 != -1.0f) D_80044E8C = 1;
    else D_80044E8C = 0;
    D_8007BE68.x = 0;
    D_8007BE68.y = 0;
    D_8007BE68.z = 0;
    D_8007BEB8.x = 0;
    D_8007BEB8.y = 0;
    D_8007BEB8.z = 0;
    D_8007BE7C = 0;
    D_8007BDF4 = 0;
    D_80075568.m78 = (D_80075568.m78 & 0xFFF8) | 2;
    D_80075510->m8 = &D_80075568;
    if (D_209890[D_80074BB0].kind == 2) D_80075568.room = -1;
}
