typedef struct WeaponSpawnDefEntry {
    s32 id;
    s32 mode;
} WeaponSpawnDefEntry;

typedef struct WeaponSpawnDef {
    u8 pad00[8];
    WeaponSpawnDefEntry *entries;
    u8 pad0C[0x14];
} WeaponSpawnDef;

extern WeaponSpawnDef gWeaponSpawnDefs[];

/**
 * Returns the mode field of the first spawn entry of the weapon spawn
 * definition at spawnDefIndex in gWeaponSpawnDefs (0x20-byte entries).
 * manage_actor_sound_node feeds the result to lookup_actor_table_value
 * as a values index; record_contact_hit stores it in a hit effect.
 */
s32 lookup_weapon_spawn_def_value(s32 spawnDefIndex) {
    return gWeaponSpawnDefs[spawnDefIndex].entries[0].mode;
}
