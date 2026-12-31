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

extern void *gBody;

/**
 * Clear the current actor body's velocity triple at +0xC/+0x10/+0x14
 * (ShadowmanActorBody.velocity; the middle word is the fall step that
 * update_actor_ground_contact advances and zeroes on landing). The
 * words are cleared with integer zero stores, as the original does.
 */
void clear_body_velocity(void) {
    M2C_FIELD(gBody, s32 *, 0xC) = 0;
    M2C_FIELD(gBody, s32 *, 0x10) = 0;
    M2C_FIELD(gBody, s32 *, 0x14) = 0;
}
