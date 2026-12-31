/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

void apply_weapon_model(u8 weaponIndex);
extern Type3ObjectWeaponState *gType3Object;

/**
 * Selects the first saved weapon pair of the current type-3 object:
 * copies the saved primary/queued indices (+0x58/+0x5A) into the
 * current pair (+0x56/+0x57), then applies the current primary weapon
 * model. Mirror of apply_second_saved_weapon_model.
 */
void apply_first_saved_weapon_model(void) {
    gType3Object->currentWeaponIndex = gType3Object->savedWeaponIndex0;
    gType3Object->queuedWeaponIndex = gType3Object->savedQueuedWeaponIndex0;
    apply_weapon_model(gType3Object->currentWeaponIndex);
}
