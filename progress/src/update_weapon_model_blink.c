typedef struct { s16 pad[4]; s16 levelType; u8 padA[0x34 - 0xA]; } LevelRecord;
typedef struct { u8 pad[6]; s16 maxAmmo; u8 pad8[0x6C - 8]; } WeaponTableEntry;
/* Player/actor fields this function touches (offsets into the actor):
 *   +0x40 current weapon-table index
 *   +0x48 weapon state flags (bits 0x8000, 0x10000, 0x20000 used here)
 *   +0x57 blink countdown timer, +0x58 blink cycles remaining
 *   +0x5A ammo count (refilled from the weapon entry's maxAmmo on equip) */
typedef struct {
    u8 pad0[0x40];
    u8 weaponIndex;
    u8 pad41[7];
    s32 weaponFlags;
    u8 pad4C[0xB];
    s8 blinkTimer;
    s8 blinkCycles;
    u8 pad59;
    s16 ammo;
} WeaponBlinkActor;
extern const LevelRecord gLevels[];
extern WeaponTableEntry gWeaponInfo[];
extern s32 gLevelId;
extern WeaponBlinkActor *gActor;
extern u8 D_80052777;
extern void apply_weapon_model(s32);

#define WEAPON_FLAG_8000  0x8000
#define WEAPON_FLAG_10000 0x10000
#define WEAPON_FLAG_20000 0x20000

static inline s32 clearWeaponFlag20000(s32 flags) {
    return flags & ~WEAPON_FLAG_20000;
}

/**
 * Updates the held weapon's model. In a type-1 level it shows firstWeaponIndex while ammo (actor+0x5A)
 * is below the current weapon's maxAmmo, setting flags 0x8000|0x20000, else secondWeaponIndex with
 * flags 0x8000/0x20000 cleared. Otherwise, when flag 0x10000 is set, it starts a 7-cycle blink
 * toggling flag 0x20000 and the model between the two indices, settling on firstWeaponIndex if flag
 * 0x8000 is set (else secondWeaponIndex) when the cycles run out.
 */
void update_weapon_model_blink(u8 firstWeaponIndex, u8 secondWeaponIndex) {
    if (gLevels[gLevelId].levelType == 1) {
        if (gActor->ammo < gWeaponInfo[gActor->weaponIndex].maxAmmo) {
            gActor->weaponFlags |= WEAPON_FLAG_20000 | WEAPON_FLAG_8000;
            apply_weapon_model(firstWeaponIndex);
        } else {
            gActor->weaponFlags = clearWeaponFlag20000(gActor->weaponFlags & ~WEAPON_FLAG_8000);
            apply_weapon_model(secondWeaponIndex);
        }
    } else if (gActor->weaponFlags & WEAPON_FLAG_10000) {
        gActor->blinkCycles = 7;
        gActor->blinkTimer = 1;
    }
    if (gActor->blinkTimer != 0) {
        gActor->blinkTimer -= D_80052777;
        if (gActor->blinkTimer <= 0) {
            gActor->blinkCycles--;
            if (gActor->blinkCycles == 0) {
                if (gActor->weaponFlags & WEAPON_FLAG_8000) {
                    gActor->weaponFlags |= WEAPON_FLAG_20000;
                    apply_weapon_model(firstWeaponIndex);
                } else {
                    gActor->weaponFlags &= ~WEAPON_FLAG_20000;
                    apply_weapon_model(secondWeaponIndex);
                }
                {
                    WeaponBlinkActor *actor = gActor;
                    actor->blinkCycles = 0;
                    actor->blinkTimer = 0;
                }
            } else {
                gActor->blinkTimer = gActor->blinkCycles;
                if (gActor->weaponFlags & WEAPON_FLAG_20000) {
                    gActor->weaponFlags &= ~WEAPON_FLAG_20000;
                    apply_weapon_model(secondWeaponIndex);
                } else {
                    gActor->weaponFlags |= WEAPON_FLAG_20000;
                    apply_weapon_model(firstWeaponIndex);
                }
            }
        }
    }
}
