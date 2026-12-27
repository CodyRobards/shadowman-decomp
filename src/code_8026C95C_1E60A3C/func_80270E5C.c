#include "common.h"

typedef struct Entity Entity;
struct Entity {
    u8 unk00[0x18];
    s16 unk18;
    u8 unk1A[2];
    u16 effect;
    u8 unk1E[4];
    s16 unk22;
    u8 unk24[0x14];
    u8 unk38;
    u8 unk39[2];
    u8 reaction;
    u8 unk3C[4];
    u8 kind;
    u8 unk41[3];
    u32 flags;
    u32 flags48;
    u8 unk4C[3];
    s8 unk4F;
    u8 unk50[4];
    s8 unk54;
    u8 unk55;
    s8 unk56;
    u8 unk57[3];
    s16 health;
    u8 unk5C[0xB0];
    Entity *linked;
};

typedef struct {
    u8 unk00[4];
    u16 health;
    u8 unk06[2];
    s16 threshold;
    u8 unk0A[0x1B];
    u8 resistance;
    u8 unk26[0x46];
} EntityType;

extern Entity *D_8007AFF8;
extern const EntityType D_212078[];
extern u8 D_8007DB80;

void func_80270090(u8);
void func_80274468(void);
void func_80274574(s32);
void func_80274A3C(Entity *);
void func_802753F0(void);
s32 func_802BA1A0(s32);

void func_80270E5C(void) {
    f32 damage;
    s16 pct; s32 low;
    u32 flags;
    s32 threshold; f32 fthr;

    D_8007AFF8->flags48 &= ~0x10000;
    if (D_8007AFF8->effect == 0) {
        return;
    }
    if (D_8007AFF8->kind == 0x26 && D_8007AFF8->unk38 == 2 && (D_8007AFF8->flags & 0x10000000)) {
        func_80274A3C(D_8007AFF8);
    }
    if (!(D_8007AFF8->flags & 0x10000)) {
        if (D_8007AFF8->kind != 8 && D_8007AFF8->kind != 0x33) {
            func_802753F0();
        }
        if (D_8007AFF8->reaction == 0) {
            if (D_8007AFF8->linked == NULL || (D_8007AFF8->linked->effect &= 2) != 0) {
                func_80274574(-1);
            }
        } else {
fthr = 100 - D_212078[D_8007AFF8->kind].resistance; damage = D_8007AFF8->effect * fthr * 0.01f; damage *= 0.8f;
            if (D_8007AFF8->reaction == 0xE && !(D_8007AFF8->flags & 0x2000)) {
                damage = D_8007AFF8->health;
            }
            if (D_8007DB80 == 1) {
                damage = D_8007AFF8->health;
            }
            D_8007AFF8->health -= damage;
            D_8007AFF8->flags48 |= 0x10000;
            if (D_8007AFF8->flags48 & 0x800) {
                pct = (s16)D_212078[D_8007AFF8->kind].health / 100;
                if (D_8007AFF8->health <= pct * 20) {
                    D_8007AFF8->flags48 &= ~0x800;
                }
            }
            if (D_8007AFF8->kind == 0x21) {
                D_8007AFF8->unk18 = -1;
                D_8007AFF8->unk22 = -1;
                D_8007AFF8->unk4F = 0;
            }
            if (D_8007AFF8->health > 0) {
                if (!(D_8007AFF8->flags & 0x4000)) {
                    D_8007AFF8->flags &= ~1;
                    D_8007AFF8->flags &= ~0x80000;
                    if (D_212078[D_8007AFF8->kind].threshold <= damage) {
                        D_8007AFF8->flags |= 0x80000;
                        D_8007AFF8->flags48 &= ~0x4000;
                    } else { damage = 0.0f; }
                    if (!(D_8007AFF8->flags & 0x80000) && D_8007AFF8->reaction == 0x13) {
                        D_8007AFF8->effect = 0;
                        return;
                    }
                    if (D_8007AFF8->flags48 & 0x4000) {
                        D_8007AFF8->effect = 0;
                        return;
                    }
                    D_8007AFF8->unk54 = 0;
                    func_80270090(0xC);
                }
            } else {
                if (func_802BA1A0(D_8007AFF8->kind) == 1 && D_8007AFF8->unk56 != 2) {
                    D_8007AFF8->flags |= 0x2000;
                }
                if ((D_8007AFF8->flags & 0x2000) && (D_8007AFF8->unk56 != 3 || func_802BA1A0(D_8007AFF8->kind) == 1)) {
                    D_8007AFF8->flags48 &= ~0x4000;
                    D_8007AFF8->flags &= ~1;
                    func_80270090(0xE);
                } else {
                    D_8007AFF8->unk54 = 0;
                    func_80270090(0);
                    D_8007AFF8->flags &= ~2;
                    func_80274468();
                }
                D_8007AFF8->health = 0;
            }
        }
    }
    D_8007AFF8->effect = 0;
}
