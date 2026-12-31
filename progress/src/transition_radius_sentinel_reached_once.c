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

M2C_UNK set_flag(M2C_UNK);                     /* extern */
s32 flag_is_set(M2C_UNK);                         /* extern */
extern f32 gTransitionRadiusSq;

/**
 * One-shot check that the area-transition radius (gTransitionRadiusSq) has returned to its sentinel
 * value, the ROM float at 0x21A090. The first time it matches, it sets progress flag 0x8B and returns
 * 1; afterwards (and whenever the radius differs) it returns 0. No direct callers were found, so it is
 * reached through a table or pointer.
 */
s32 transition_radius_sentinel_reached_once(void) {

    if (flag_is_set(0x8B) == 0) {
        if (gTransitionRadiusSq == *(f32 *)0x21A090) {
            set_flag(0x8B);
            return 1;
        }
    }
    return 0;
}

