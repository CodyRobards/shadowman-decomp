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

extern Entity *gActor;
extern const EntityType gWeaponInfo[];
extern u8 D_8007DB80;

void set_actor_state(u8);
void func_80274468(void);
void start_actor_reaction(s32);
void func_80274A3C(Entity *);
void func_802753F0(void);
s32 func_802BA1A0(s32);

void apply_actor_damage(void) {
    f32 damage;
    s16 pct; s32 low;
    u32 flags;
    s32 threshold; f32 fthr;

    gActor->flags48 &= ~0x10000;
    if (gActor->effect == 0) {
        return;
    }
    if (gActor->kind == 0x26 && gActor->unk38 == 2 && (gActor->flags & 0x10000000)) {
        func_80274A3C(gActor);
    }
    if (!(gActor->flags & 0x10000)) {
        if (gActor->kind != 8 && gActor->kind != 0x33) {
            func_802753F0();
        }
        if (gActor->reaction == 0) {
            if (gActor->linked == NULL || (gActor->linked->effect &= 2) != 0) {
                start_actor_reaction(-1);
            }
        } else {
fthr = 100 - gWeaponInfo[gActor->kind].resistance; damage = gActor->effect * fthr * 0.01f; damage *= 0.8f;
            if (gActor->reaction == 0xE && !(gActor->flags & 0x2000)) {
                damage = gActor->health;
            }
            if (D_8007DB80 == 1) {
                damage = gActor->health;
            }
            gActor->health -= damage;
            gActor->flags48 |= 0x10000;
            if (gActor->flags48 & 0x800) {
                pct = (s16)gWeaponInfo[gActor->kind].health / 100;
                if (gActor->health <= pct * 20) {
                    gActor->flags48 &= ~0x800;
                }
            }
            if (gActor->kind == 0x21) {
                gActor->unk18 = -1;
                gActor->unk22 = -1;
                gActor->unk4F = 0;
            }
            if (gActor->health > 0) {
                if (!(gActor->flags & 0x4000)) {
                    gActor->flags &= ~1;
                    gActor->flags &= ~0x80000;
                    if (gWeaponInfo[gActor->kind].threshold <= damage) {
                        gActor->flags |= 0x80000;
                        gActor->flags48 &= ~0x4000;
                    } else { damage = 0.0f; }
                    if (!(gActor->flags & 0x80000) && gActor->reaction == 0x13) {
                        gActor->effect = 0;
                        return;
                    }
                    if (gActor->flags48 & 0x4000) {
                        gActor->effect = 0;
                        return;
                    }
                    gActor->unk54 = 0;
                    set_actor_state(0xC);
                }
            } else {
                if (func_802BA1A0(gActor->kind) == 1 && gActor->unk56 != 2) {
                    gActor->flags |= 0x2000;
                }
                if ((gActor->flags & 0x2000) && (gActor->unk56 != 3 || func_802BA1A0(gActor->kind) == 1)) {
                    gActor->flags48 &= ~0x4000;
                    gActor->flags &= ~1;
                    set_actor_state(0xE);
                } else {
                    gActor->unk54 = 0;
                    set_actor_state(0);
                    gActor->flags &= ~2;
                    func_80274468();
                }
                gActor->health = 0;
            }
        }
    }
    gActor->effect = 0;
}
