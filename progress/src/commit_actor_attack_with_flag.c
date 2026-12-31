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

M2C_UNK commit_actor_attack(s32);                         /* extern */
extern void *gActor;

void commit_actor_attack_with_flag(s32 attackState) {
    /* Set actor flag 0x40 (+0x44) so commit_actor_attack uses the
       weapon's alternate yaw tolerance for the turn step, then
       commit the attack in the given state. */
    *(s32 *)((s8 *)gActor + 0x44) |= 0x40;
    commit_actor_attack(attackState & 0xFF);
}
