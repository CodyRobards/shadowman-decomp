/* adapted from similar verified C in func_80280F60 in Shadowman (matched), with its names changed by decompdecomp */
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
s32 func_80285510(void) {
    u8 *__base_D_212078;
    s32 result;
    __base_D_212078 = gWeaponInfo;
    result = set_actor_state_if_target_in_range(M2C_FIELD(((M2C_FIELD(gActor, u8 *, 0x40) * 0x6C) + __base_D_212078), f32 *, 0x10), 26);
    return (result & 0xFF) != 0;
}
