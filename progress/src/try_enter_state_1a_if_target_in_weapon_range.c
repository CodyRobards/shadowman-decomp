/* adapted from similar verified C in try_enter_state_16_if_target_in_weapon_range in Shadowman (matched), with its names changed by decompdecomp */
/* adapted from matched code */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 set_actor_state_if_target_in_range(f32, s32);
extern u8 gWeaponInfo[];
extern void *gActor;
/**
 * Looks up the range for the current actor's weapon (weapon index byte at actor+0x40, stride 0x6C in
 * gWeaponInfo, range float at +0x10) and enters actor state 0x1A if the target is within that range;
 * returns whether the state was entered. Behaviour callback invoked through a table.
 */
s32 try_enter_state_1a_if_target_in_weapon_range(void) {
    u8 *weaponTableBase;
    s32 enteredState;
    weaponTableBase = gWeaponInfo;
    enteredState = set_actor_state_if_target_in_range(M2C_FIELD(((M2C_FIELD(gActor, u8 *, 0x40) * 0x6C) + weaponTableBase), f32 *, 0x10), 26);
    return (enteredState & 0xFF) != 0;
}
