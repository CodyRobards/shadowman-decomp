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

extern char gWeaponInfo[];
extern void *gActor;

/**
 * Returns 1 when the current actor's distance value at +0x80 is at or beyond its equipped weapon's
 * range squared (weaponInfo entry weaponIndex*0x6C, range float at +0x14), else 0. The weighted
 * candidate pickers use it to choose far/short-range attack entries.
 */
s32 is_actor_beyond_weapon_range(void) {
    char *weaponInfoBase;
    f32 weaponRange;
    s32 beyondRange;

    weaponInfoBase = gWeaponInfo;
    weaponRange = M2C_FIELD(((M2C_FIELD(gActor, u8 *, 0x40) * 0x6C) + weaponInfoBase), f32 *, 0x14);
    beyondRange = 0;
    if (!(M2C_FIELD(gActor, f32 *, 0x80) < (weaponRange * weaponRange))) {
        beyondRange = 1;
    }
    return beyondRange;
}

