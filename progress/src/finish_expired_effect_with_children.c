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

s32 free_effect_emitter_if_expired();
s32 force_expire_effect();

/**
 * When the effect's timer field at +0x54 has reached zero, expires every effect in the list at +0x44
 * (each entry's +0x50/+0x54 fields are zeroed so it is freed), then frees the effect itself through
 * free_effect_emitter_if_expired.
 */
void finish_expired_effect_with_children(void *effect) {
    s32 listedEffect;
    u32 index;
    void *effectList;

    if (M2C_FIELD(effect, f32 *, 0x54) == 0.0f) {
        effectList = M2C_FIELD(effect, void **, 0x44);
        if (effectList != NULL) {
            index = 0;
            if (M2C_FIELD(effectList, u32 *, 0) != 0) {
                do {
                    listedEffect = *(s32 *)((index * 4) + M2C_FIELD(effectList, s32 *, 4));
                    if (listedEffect != 0) {
                        force_expire_effect(listedEffect, effect);
                    }
                    index += 1;
                } while (index < (u32) M2C_FIELD(effectList, u32 *, 0));
            }
        }
        free_effect_emitter_if_expired(effect);
    }
}

