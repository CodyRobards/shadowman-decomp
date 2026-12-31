/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 random_next();                                /* extern */
f32 random_offset(f32);                             /* extern */
f32 random_scaled(f32);                        /* extern */
M2C_UNK spawn_effect(M2C_UNK, f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK spawn_scatter_particle(f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK finish_expired_effect(void *);                      /* extern */
M2C_UNK update_effect();                            /* extern */
extern M2C_UNK gEffectFrameTimes;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x50, 0x54, 0x60, 0x64], gap at: 0x44. */
/**
 * Per-frame update for a burst effect owner, dispatched through the effect-class table: runs the
 * normal effect update, decays the owner's speed (+0x30) by the frame step (clamped at zero), then
 * emits eight particles jittered around the owner's position (+0x54) — mostly upward scatter
 * particles, sometimes a spawned effect of kind 0x2C. When the speed runs out it calls
 * finish_expired_effect to stop the sound and release the effect.
 */
void update_burst_effect_emitter(void *owner) {
    f32 direction[3];
    f32 emit_position[3];
    f32 spawned_effect_size;
    f32 position_jitter;
    f32 spawned_effect_base;
    f32 scatter_direction_scale;
    f32 speed_after_step;
    s32 roll_divided_by_10;
    s32 random_roll;
    u32 particles_spawned;

    update_effect();
    speed_after_step = M2C_FIELD(owner, f32 *, 0x30) - M2C_FIELD(&gEffectFrameTimes, f32 *, 4);
    do { do { do { M2C_FIELD(owner, f32 *, 0x30) = speed_after_step; } while (0); } while (0); } while (0);
    if (speed_after_step <= 0.0f) {
        do { do { do { M2C_FIELD(owner, f32 *, 0x30) = 0.0f; } while (0); } while (0); } while (0);
    }
    position_jitter = *(f32 *)0x21683C;
    scatter_direction_scale = *(f32 *)0x216840;
    spawned_effect_base = *(f32 *)0x216844;
    particles_spawned = 0;
    direction[2] = 0.0f;
    direction[0] = 0.0f;
    loop_goto_1:
    {
        do {
            emit_position[0] = M2C_FIELD(owner, f32 *, 0x54) + random_offset(position_jitter);
            emit_position[1] = M2C_FIELD(owner, f32 *, 0x58) + random_offset(position_jitter);
            emit_position[2] = M2C_FIELD(owner, f32 *, 0x5C) + random_offset(position_jitter);
        } while (0);
        random_roll = random_next();
        roll_divided_by_10 = random_roll / 10;
        if ((random_roll % 10) >= 4) {
            do {
                direction[1] = random_scaled(scatter_direction_scale) + scatter_direction_scale;
                spawn_scatter_particle(emit_position, direction, 0.9f, 10.0f, 2);
            } while (0);
            particles_spawned += 1;
        } else {
            particles_spawned += 1;
            do {
                direction[1] = random_scaled(*(f32 *)0x216848);
                spawned_effect_size = random_scaled(*(f32 *)0x21684C) + spawned_effect_base;
                spawn_effect(0x2C, emit_position, direction, spawned_effect_size, random_scaled(*(f32 *)0x216850) + spawned_effect_base, 1);
            } while (0);
        }
    }
    if (particles_spawned < 8U)
    {
        goto loop_goto_1;
    }
    if (M2C_FIELD(owner, f32 *, 0x30) <= 0.0f) {
        do { do { do { finish_expired_effect(owner); } while (0); } while (0); } while (0);
    }
}
