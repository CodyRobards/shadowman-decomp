extern void *gActor;
extern char gWeaponInfo[];
f32 get_actor_range_or_sentinel();
f32 get_actor_yaw_difference();
s32 commit_actor_attack();

/**
 * Tries to commit an actor attack when the target is in range and roughly faced: it requires the actor
 * word at +0x20 to be -1, the mode byte at +0x3C to be 4, the squared-distance check get_actor_range_or_sentinel to
 * fall between the first two tuning values, and the yaw difference to lie between the ROM bounds at
 * 0x214148 and 0x21414C. On success it sets actor flag 0x40, commits the given attack state, copies
 * the weapon's attack-delay byte into actor+0x54 and returns 1; otherwise it returns 0.
 */
s32 commit_attack_if_in_facing_range(f32 minRange, f32 maxRange, s32 attackState) {
    f32 sentinelValue;
    f32 yawDifference;
    u8 *weaponInfo;
    u8 *weaponTable;

    if (*(s16 *)((char *)gActor + 0x20) == -1) {
        if (*(u8 *)((char *)gActor + 0x3C) == 4) {
            sentinelValue = *(f32 *)0x214144;
            if ((get_actor_range_or_sentinel(gActor) == sentinelValue) && (((f32 (*)(f32))get_actor_range_or_sentinel)(maxRange) != sentinelValue)) {
                yawDifference = get_actor_yaw_difference();
                if ((*(f32 *)0x214148 < yawDifference) && (yawDifference < *(f32 *)0x21414C)) {
                    *(s32 *)((char *)gActor + 0x44) |= 0x40;
                    commit_actor_attack(attackState & 0xFF);
                    weaponTable = (u8 *)gWeaponInfo;
                    weaponInfo = weaponTable + *(u8 *)((char *)gActor + 0x40) * 0x6C;
                    *(u8 *)((char *)gActor + 0x54) = weaponInfo[0x44];
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}
