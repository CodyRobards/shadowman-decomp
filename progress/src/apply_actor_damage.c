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

/* Per-kind weapon data: the kind's health, the damage it takes to stagger it and
 * how much of an incoming hit it resists. */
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
void handle_anim_state_2_and_start_sound(void);
void start_actor_reaction(s32);
void set_actor_active_flags(Entity *);
void reset_actor_attack_state(void);
s32 lookup_effect_kind(s32);

/**
 * Applies the hit the actor is currently holding (gActor->effect) to its health.
 * The damage is scaled by the resistance of the actor's kind and taken off its health;
 * a surviving actor is knocked into flinch state 0xC (unless its reaction handling
 * declines), a dead one goes to death state 0xE or, failing that, is cleaned up with
 * state 0. With no reaction type at all nothing is subtracted - the reaction is simply
 * started (and a linked partner flagged). gActor->effect is always cleared on the way
 * out, and an immune actor (flags & 0x10000) is left alone.
 */
void apply_actor_damage(void) {
    f32 damage;
    s16 healthPct;
    f32 resistScale;

    gActor->flags48 &= ~0x10000;
    if (gActor->effect == 0) {
        return;
    }
    if (gActor->kind == 0x26 && gActor->unk38 == 2 && (gActor->flags & 0x10000000)) {
        set_actor_active_flags(gActor);
    }
    if (!(gActor->flags & 0x10000)) {
        if (gActor->kind != 8 && gActor->kind != 0x33) {
            reset_actor_attack_state();
        }
        if (gActor->reaction == 0) {
            /* Nothing to subtract: just get the reaction going. */
            if (gActor->linked == NULL || (gActor->linked->effect &= 2) != 0) {
                start_actor_reaction(-1);
            }
        } else {
            resistScale = 100 - gWeaponInfo[gActor->kind].resistance;
            damage = gActor->effect * resistScale * 0.01f;
            damage *= 0.8f;
            if (gActor->reaction == 0xE && !(gActor->flags & 0x2000)) {
                damage = gActor->health;
            }
            if (D_8007DB80 == 1) {
                /* This global makes every hit lethal. */
                damage = gActor->health;
            }
            gActor->health -= damage;
            gActor->flags48 |= 0x10000;
            if (gActor->flags48 & 0x800) {
                healthPct = (s16)gWeaponInfo[gActor->kind].health / 100;
                if (gActor->health <= healthPct * 20) {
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
                if (lookup_effect_kind(gActor->kind) == 1 && gActor->unk56 != 2) {
                    gActor->flags |= 0x2000;
                }
                if ((gActor->flags & 0x2000) && (gActor->unk56 != 3 || lookup_effect_kind(gActor->kind) == 1)) {
                    gActor->flags48 &= ~0x4000;
                    gActor->flags &= ~1;
                    set_actor_state(0xE);
                } else {
                    gActor->unk54 = 0;
                    set_actor_state(0);
                    gActor->flags &= ~2;
                    handle_anim_state_2_and_start_sound();
                }
                gActor->health = 0;
            }
        }
    }
    gActor->effect = 0;
}
