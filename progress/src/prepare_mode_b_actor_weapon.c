typedef struct {
    u8 pad0[0xC];
    s32 field0C;
    s16 *weaponValuePtr;
    u8 pad14[0xE];
    s16 weaponValue;
    u8 pad24[0x14];
    u8 mode;
    u8 pad39[0xB];
    u32 flags44;
    u8 pad48[0x62];
    s16 fieldAA;
} WeaponPrepActor;

extern WeaponPrepActor *gActor;

/**
 * Mode-0xB weapon preparation for the current actor, called from
 * start_actor_weapon_attack after the attack animation is forced.
 * Only runs when the actor mode byte at +0x38 is 0xB. If there is no
 * weapon-value pointer (+0x10) it clears the word at +0xC and the mode
 * and returns. Otherwise it sets flag 0x10000 in flags44 (+0x44), reads
 * the pointed-to s16: the -1 sentinel sets fieldAA (+0xAA) to 1 and
 * returns, while any other value is stored at +0x22 and flags44 is
 * updated (clear 0x40000000, set 0x40, clear 0x8, clear 0x20000).
 */
void prepare_mode_b_actor_weapon(void) {
    WeaponPrepActor *actor = gActor;
    s32 weaponValue;

    if (actor->mode == 0xB) {
        if (actor->weaponValuePtr == NULL) {
            actor->field0C = 0;
            actor->mode = 0;
            return;
        }
        actor->flags44 |= 0x10000;
        weaponValue = *actor->weaponValuePtr;
        if (weaponValue == -1) {
            actor->fieldAA = 1;
            return;
        }
        actor->weaponValue = weaponValue;
        actor->flags44 = (actor->flags44 & 0xBFFFFFFF) | 0x40;
        actor->flags44 &= ~8;
        actor->flags44 &= 0xFFFDFFFF;
    }
}
