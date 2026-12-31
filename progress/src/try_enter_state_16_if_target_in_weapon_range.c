s32 set_actor_state_if_target_in_range(f32, s32);

/* One 0x6C-byte weapon entry in gWeaponInfo; only the attack range used here. */
typedef struct {
    u8 pad00[0x10];
    f32 range;
    u8 pad14[0x6C - 0x14];
} State16WeaponInfo;

extern State16WeaponInfo gWeaponInfo[];
extern ShadowmanActorNode *gActor;

/**
 * If the current actor's target is within the current weapon's range
 * (the range field of the gWeaponInfo entry selected by the actor's
 * weapon index), enter actor state 0x16 and return 1; otherwise
 * return 0 without changing state.
 */
s32 try_enter_state_16_if_target_in_weapon_range(void) {
    s32 enteredState;

    enteredState = set_actor_state_if_target_in_range(gWeaponInfo[gActor->weaponIndex].range, 0x16);
    return (enteredState & 0xFF) != 0;
}
