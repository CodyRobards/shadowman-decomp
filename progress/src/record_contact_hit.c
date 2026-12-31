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
s8 lookup_weapon_spawn_def_value();
extern f32 D_216B9C[];

/**
 * Records a contact hit on the contacted entity's effect. The contacting
 * effect (third argument, as passed by the contact handlers) points at the
 * target object at +8; if there is none, nothing happens. It picks a float
 * value: for effect kind 2 (s16 at effect+0x52) the entry valueAt28-1 of
 * the D_216B9C table (0.0f when that index is >= 10), otherwise the float at
 * +0x10 of the 0x50-stride table entry indexed by effect+0x44 in the table
 * at target+8. The value is converted to s32 and its upper 16 bits are added
 * to the u16 at hitEffect+0x1C; the byte at effect+0x53 is copied to
 * hitEffect+0x55, and a weapon-spawn-def lookup by the effect kind
 * (lookup_weapon_spawn_def_value) is stored as an s8 at hitEffect+0x56. The second argument
 * (the target, per callers) is not used by this function.
 */
void record_contact_hit(void *hitEffect, s32 contactedTargetUnused, void *effect) {
    s32 damageAsInt;
    void *target;
    f32 damageValue;
    s32 tableIndex;
    s32 effectValue28AsInt;

    target = *(void **)((u8 *)effect + 8);
    if (target != NULL) {
        if (*(s16 *)((u8 *)effect + 0x52) == 2) {
            effectValue28AsInt = (s32) *(f32 *)((u8 *)effect + 0x28);
            tableIndex = effectValue28AsInt - 1;
            if (tableIndex >= 0xA) {
                damageValue = 0.0f;
            } else if (effectValue28AsInt > 0) {
                damageValue = D_216B9C[tableIndex];
            } else {
                goto block_6;
            }
        } else {
block_6:
            damageValue = *(f32 *)(*(s32 *)((u8 *)target + 8) + *(s32 *)((u8 *)effect + 0x44) * 0x50 + 0x10);
        }
        damageAsInt = (s32) damageValue;
        *(u16 *)((u8 *)hitEffect + 0x1C) = (u16)(*(u16 *)((u8 *)hitEffect + 0x1C) + ((u16 *)&damageAsInt)[1]);
        *(u8 *)((u8 *)hitEffect + 0x55) = *(u8 *)((u8 *)effect + 0x53);
        *(s8 *)((u8 *)hitEffect + 0x56) = lookup_weapon_spawn_def_value(*(s16 *)((u8 *)effect + 0x52), target);
    }
}
