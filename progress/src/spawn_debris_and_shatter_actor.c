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

M2C_UNK shatter_actor_into_fragments(void *);                      /* extern */
M2C_UNK spawn_object(void *, void *, M2C_UNK, M2C_UNK, s32, M2C_UNK *); /* extern */
s32 flag_is_set(M2C_UNK);                         /* extern */
M2C_UNK free_effect_emitter_if_expired(void *);                      /* extern */
extern M2C_UNK D_208608;

void spawn_debris_and_shatter_actor(void *actor) {
    void *obj;
    void *timer;
    void *emitter;

    if (flag_is_set(0xA7) != 0) {
        obj = M2C_FIELD(actor, void **, 8);
        timer = M2C_FIELD(obj, void **, 0x6C);
        spawn_object(obj + 0x24, obj + 0x18, 0x1BA, 0, 0, &D_208608);
        emitter = M2C_FIELD(timer, void **, 4);
        if (emitter != NULL) {
            M2C_FIELD(emitter, s32 *, 0x54) = 0;
            M2C_FIELD(M2C_FIELD(timer, void **, 4), s32 *, 0x50) = 0;
            free_effect_emitter_if_expired(M2C_FIELD(timer, void **, 4));
        }
        shatter_actor_into_fragments(actor);
    }
}
