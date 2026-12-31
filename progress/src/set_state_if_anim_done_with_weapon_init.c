/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 set_state_if_anim_done();
extern char gWeaponInfo[];
extern void *gActor;

typedef struct { unsigned char pad[68]; int value; } __repair_field_44;
/**
 * Actor behaviour state-entry helper: on first entry (actor flags at +0x44 bit 0x2000 clear) it copies
 * the current weapon's u16 at gWeaponInfo + weaponIndex*0x6C +6 (weapon byte at gActor+0x40) into the
 * actor field at +0x5A, then sets that flag bit and writes 10 to the actor byte at +0x54. It then
 * returns set_state_if_anim_done(stateId & 0xFF) masked to a byte, so callers move to the new state
 * only once the current animation finishes.
 */
s32 set_state_if_anim_done_with_weapon_init(s32 stateId) {
    char *__base_D_212078;
    if (!((((__repair_field_44 *)gActor)->value) & 0x2000)) {
        __base_D_212078 = gWeaponInfo;
        (*(u16 *)((char *)(gActor) + 0x5A)) = (u16) (*(u16 *)((char *)((((*(u8 *)((char *)(gActor) + 0x40)) * 0x6C) + __base_D_212078)) + 6));
    }
    (((__repair_field_44 *)gActor)->value) |= 0x2000;
    (*(s8 *)((char *)(gActor) + 0x54)) = 0xA;
    return set_state_if_anim_done(stateId & 0xFF) & 0xFF;
}

