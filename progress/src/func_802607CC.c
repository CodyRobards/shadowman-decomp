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

M2C_UNK playSound(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK retire_actor(void *);                      /* extern */
M2C_UNK call_effect_channel_handler(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK register_actor_spawn(s32, M2C_UNK);                /* extern */
s32 find_object_spawn_arg(s32);                             /* extern */
extern u16 gCameraMotionMode;
extern M2C_UNK gCameraPos;

void func_802607CC(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 8);
    if (!(gCameraMotionMode & 4) && (find_object_spawn_arg(temp_s0) == -1)) {
        playSound(0xEC, &gCameraPos, 0);
        retire_actor(arg0);
        call_effect_channel_handler(8, 1);
        do { register_actor_spawn(temp_s0, 0); } while (0);
    }
}

