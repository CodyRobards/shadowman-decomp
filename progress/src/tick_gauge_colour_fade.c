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
/* +4 is the per-frame substep count also named gFrameTicks; like
 * tick_script_commands, it is kept as a struct member access (not the
 * alias symbol) to preserve the matching register allocation. */
typedef struct { s32 pad0; s32 frameTicks; } FrameTicksHolder;
extern s16 gGauge1Green;
extern u16 gGauge1Blue;
extern s16 gGauge2Red;
extern s16 gGauge2Green;
extern s16 gGauge2Blue;
extern s16 gGauge3Red;
extern s16 gGauge3Green;
extern s16 gGauge3Blue;
extern FrameTicksHolder gFrameCounters;
extern f32 gSpritePulseTimer;
extern f32 gSpritePulseScale;

/**
 * Per-frame fade of the HUD gauge colours and the sprite pulse.
 *
 * Counts gSpritePulseTimer down by the frame tick count (clamped at 0)
 * and republishes gSpritePulseScale as the timer times the ROM float at
 * 0x20E1E0, which sprite queueing adds to the screen scale. Each RGB555
 * gauge component is stepped down by 3*frameTicks toward its resting
 * floor (gauge 1 green/blue to 0, copying green into blue; gauge 2 to
 * 0x3A/0/0x52; gauge 3 to 0xC8/0x77/2), undoing the bright flash colour
 * set when a gauge value changes.
 */
void tick_gauge_colour_fade(void) {
    f32 remainingPulse;
    s16 newGauge1Green;
    s16 newGauge2Red;
    s16 newGauge2Green;
    s16 newGauge2Blue;
    s16 newGauge3Red;
    s16 newGauge3Green;
    s16 newGauge3Blue;

    if (gSpritePulseTimer != 0.0f) {
        remainingPulse = gSpritePulseTimer - (f32)gFrameCounters.frameTicks;
        gSpritePulseTimer = remainingPulse;
        if (remainingPulse < 0.0f) {
            gSpritePulseTimer = 0.0f;
        }
        gSpritePulseScale = gSpritePulseTimer * *(f32 *)0x20E1E0;
    } else {
        gSpritePulseScale = 0.0f;
    }
    if (gGauge1Green > 0) {
        newGauge1Green = gGauge1Green - gFrameCounters.frameTicks * 3;
        gGauge1Green = newGauge1Green;
        if (newGauge1Green < 0) {
            gGauge1Green = 0;
        }
        gGauge1Blue = gGauge1Green;
    }
    if (gGauge2Red >= 0x3B) {
        newGauge2Red = gGauge2Red - gFrameCounters.frameTicks * 3;
        gGauge2Red = newGauge2Red;
        if (newGauge2Red < 0x3A) {
            gGauge2Red = 0x3A;
        }
    }
    if (gGauge2Green > 0) {
        newGauge2Green = gGauge2Green - gFrameCounters.frameTicks * 3;
        gGauge2Green = newGauge2Green;
        if (newGauge2Green < 0) {
            gGauge2Green = 0;
        }
    }
    if (gGauge2Blue >= 0x53) {
        newGauge2Blue = gGauge2Blue - gFrameCounters.frameTicks * 3;
        gGauge2Blue = newGauge2Blue;
        if (newGauge2Blue < 0x52) {
            gGauge2Blue = 0x52;
        }
    }
    if (gGauge3Red >= 0xC9) {
        newGauge3Red = gGauge3Red - gFrameCounters.frameTicks * 3;
        gGauge3Red = newGauge3Red;
        if (newGauge3Red < 0xC8) {
            gGauge3Red = 0xC8;
        }
    }
    if (gGauge3Green >= 0x78) {
        newGauge3Green = gGauge3Green - gFrameCounters.frameTicks * 3;
        gGauge3Green = newGauge3Green;
        if (newGauge3Green < 0x77) {
            gGauge3Green = 0x77;
        }
    }
    if (gGauge3Blue >= 3) {
        newGauge3Blue = gGauge3Blue - gFrameCounters.frameTicks * 3;
        gGauge3Blue = newGauge3Blue;
        if (newGauge3Blue < 2) {
            gGauge3Blue = 2;
        }
    }
}
