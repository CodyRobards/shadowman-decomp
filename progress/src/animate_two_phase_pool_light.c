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

/* Pool light with a two-phase (blinking) animation, cf. the sequenced
 * variant in animate_timed_pool_light: a scale at +0x18, a phase flag
 * at +0x40, a countdown at +0x42, and per-phase scale/duration pairs
 * at +0x48/+0x50 (phase 0) and +0x4C/+0x52 (phase 1). */
typedef struct {
    char pad00[0x18];
    f32 scale;
    char pad1C[0x24];
    s16 phase;
    u16 ticksRemaining;
    char pad44[4];
    f32 scalePhase0;
    f32 scalePhase1;
    u16 durationPhase0;
    u16 durationPhase1;
} TwoPhasePoolLight;

/* Low half of gFrameTicks (gFrameTicks + 2), kept as its own symbol. */
extern u16 D_80052776;

/**
 * Advances a two-phase pool light by one frame: counts ticksRemaining
 * down by the frame tick count and, once it expires (its sign bit is
 * set after the <<0x10 test), toggles the phase, switches the scale
 * to the other phase's value, and reloads the countdown with that
 * phase's duration. Called for each active light-pool entry.
 */
void animate_two_phase_pool_light(TwoPhasePoolLight *light) {
    u16 ticksRemaining;

    ticksRemaining = light->ticksRemaining - D_80052776;
    light->ticksRemaining = ticksRemaining;
    if ((ticksRemaining << 0x10) <= 0) {
        if (light->phase == 0) {
            light->phase = 1;
            light->scale = light->scalePhase0;
            light->ticksRemaining = light->ticksRemaining + light->durationPhase0;
            return;
        }
        light->phase = 0;
        light->scale = light->scalePhase1;
        light->ticksRemaining = light->ticksRemaining + light->durationPhase1;
    }
}
