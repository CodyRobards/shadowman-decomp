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

M2C_UNK set_current_actor();                            /* extern */
M2C_UNK restore_current_actor(void);             /* extern */
M2C_UNK force_play_actor_anim(M2C_UNK, M2C_UNK);            /* extern */
extern void *gActor;

void func_802797F4(void) {
    set_current_actor();
    force_play_actor_anim(4, 0);
    M2C_FIELD(gActor, s32 *, 0x44) = (s32) (M2C_FIELD(gActor, s32 *, 0x44) | 0x20088);
    M2C_FIELD(gActor, s32 *, 0x48) = (s32) (M2C_FIELD(gActor, s32 *, 0x48) | 0x10);
    restore_current_actor();
}

