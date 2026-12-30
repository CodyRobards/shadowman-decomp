typedef struct { char pad[0x40]; f32 range; char pad2[0x28]; } WeaponInfoEntry;
extern WeaponInfoEntry gWeaponInfo[];
extern char *gActor;
extern u8 set_actor_state_if_target_in_range(f32, u8);
extern u8 begin_attack_if_in_range(u8, f32);

/**
 * Try to start the current actor's ranged attack. Only if the actor's
 * flags at +0x48 have bit 3 set: first check the target is within this
 * weapon's range (gWeaponInfo[gActor[0x40]].range, via
 * set_actor_state_if_target_in_range with the attack type at +0x3B);
 * then begin_attack_if_in_range(attackState, delay) must also succeed.
 * On success the actor state byte at +0x3D is set to 0x28 and 1 is
 * returned; otherwise 0. Reached through a behaviour table (no direct
 * callers found).
 */
u8 try_actor_ranged_attack(u8 attackState, f32 delay) {
    u8 result;
    if (*(u32 *)(gActor + 0x48) & 8) {
        result = set_actor_state_if_target_in_range(gWeaponInfo[(u8)gActor[0x40]].range, gActor[0x3B]);
        if (result != 1) return 0;
        if (begin_attack_if_in_range(attackState, delay) != result) return 0;
        gActor[0x3D] = 0x28;
        return 1;
    }
    return 0;
}
