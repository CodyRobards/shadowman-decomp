typedef struct { char pad[0xB]; s8 stat; char pad2[0x60]; } WeaponInfoEntry;
extern WeaponInfoEntry D_00212078[];
extern char *gActor;

/**
 * Returns the current actor's other weapon stat (the signed byte at +0xB
 * of its weapon-info entry at D_00212078/gWeaponInfo, selected by the
 * weapon index byte at gActor+0x40; cf. get_actor_weapon_stat_tenths,
 * which reads the byte at +0xC) in tenths: the value is clamped to 99
 * when it reads as 100 or more (a negative byte counts as large), then
 * divided by 10, giving 0..9. The attack code uses it to gate attacks.
 */
u16 get_actor_weapon_stat_decile(void) {
    u16 weaponStat = D_00212078[*(u8 *)(gActor + 0x40)].stat;
    if (weaponStat >= 100) {
        weaponStat = 99;
    }
    weaponStat = weaponStat / 10;
    return weaponStat;
}
