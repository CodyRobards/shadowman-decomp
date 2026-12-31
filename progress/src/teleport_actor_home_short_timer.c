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

s32 randomNext();                                /* extern */
M2C_UNK commit_actor_attack(u8);                          /* extern */
extern void *gBody;
extern void *gActor;

void teleport_actor_home_short_timer(void) {
    void **__base_D_8007AFF8;
    __base_D_8007AFF8 = &gActor;
    M2C_FIELD((*__base_D_8007AFF8), s16 *, 0x90) = 0;
    M2C_FIELD((*__base_D_8007AFF8), f32 *, 0x70) = (f32) M2C_FIELD((*__base_D_8007AFF8), f32 *, 0xB0);
    M2C_FIELD((*__base_D_8007AFF8), f32 *, 0x74) = (f32) M2C_FIELD((*__base_D_8007AFF8), f32 *, 0xB4);
    M2C_FIELD((*__base_D_8007AFF8), f32 *, 0x78) = (f32) M2C_FIELD((*__base_D_8007AFF8), f32 *, 0xB8);
    M2C_FIELD((*__base_D_8007AFF8), s16 *, 0xA0) = (s16) ((randomNext() & 0xF) + 7);
    commit_actor_attack(M2C_FIELD((*__base_D_8007AFF8), u8 *, 0x3B));
    M2C_FIELD(gBody, f32 *, 0x1C) = (f32) M2C_FIELD((*__base_D_8007AFF8), u16 *, 0x2C);
}

