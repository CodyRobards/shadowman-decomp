/* One entry (0x6C bytes) of the weapon-info table gWeaponInfo. Only the
 * shake range at +0x10 is read here: apply_weapon_camera_shake forwards it
 * to get_actor_range_or_sentinel, which lets the shake happen only for a
 * target within that range (the entry's shake strength byte is at +0x24,
 * read by apply_weapon_camera_shake itself). */
typedef struct {
    u8 pad00[0x10];
    f32 shakeRange;
    u8 pad14[0x6C - 0x14];
} WeaponInfoEntry;

extern WeaponInfoEntry gWeaponInfo[];
/* The current actor (ShadowmanActorNode in context.h); its weaponIndex
 * byte at +0x40 selects the weapon-info entry. */
extern ShadowmanActorNode *gActor;

s32 apply_weapon_camera_shake(f32 shakeRange);

/**
 * Applies the current weapon's camera shake: loads the shake-range float
 * (+0x10) of the weapon-info entry for the actor's current weapon
 * (gActor->weaponIndex, 0x6C-byte stride) and hands it to
 * apply_weapon_camera_shake, which adds the shake (scaled by the entry's
 * strength byte at +0x24) when the target is in range. Reached through a
 * function table rather than called directly; several identical copies of
 * this thunk appear in this and other overlays (this is the one between
 * update_actor_aim and process_actor_damage_reaction).
 */
void shake_camera_for_current_weapon_3(void) {
    WeaponInfoEntry *weaponInfo = gWeaponInfo;

    apply_weapon_camera_shake(weaponInfo[gActor->weaponIndex].shakeRange);
}
