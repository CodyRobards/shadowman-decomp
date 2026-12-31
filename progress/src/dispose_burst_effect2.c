/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK mem_block_free(void *);                      /* extern */
M2C_UNK stop_sound(s32);                         /* extern */
extern void *gBurstEffect2;

/**
 * Disposes the camera particle-burst effect (gBurstEffect2, a ParticleEffectState): stops its looping
 * sound (the sound handle at +0x200C), frees the effect block with mem_block_free and clears the global.
 * Called by update_camera_texture when the burst is finished.
 */
void dispose_burst_effect2(void) {
    if (gBurstEffect2 != NULL) {
        stop_sound(M2C_FIELD(gBurstEffect2, s32 *, 0x200C));
        mem_block_free(gBurstEffect2);
        gBurstEffect2 = NULL;
    }
}

