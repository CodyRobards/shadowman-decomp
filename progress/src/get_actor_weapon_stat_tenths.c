typedef struct { u8 pad[0xC]; s8 stat; u8 rest[0x5F]; } WeaponInfoEntry;
extern WeaponInfoEntry gWeaponInfo[];
extern struct { u8 pad[0x40]; u8 weaponIndex; } *gActor;

/**
 * Returns the current actor's weapon stat (the signed byte at +0xC of its
 * gWeaponInfo entry, selected by the weapon index at gActor+0x40) in
 * tenths: the value is clamped to 99 when it reads as 100 or more (a
 * negative byte counts as large), then divided by 10, giving 0..9. The
 * attack code uses it to gate attacks and pick the attack cooldown.
 */
u16 get_actor_weapon_stat_tenths(void) {
    u16 weaponStat = gWeaponInfo[gActor->weaponIndex].stat;
    if (weaponStat >= 100) {
        weaponStat = 99;
    }
    weaponStat = weaponStat / 10;
    return weaponStat;
}
