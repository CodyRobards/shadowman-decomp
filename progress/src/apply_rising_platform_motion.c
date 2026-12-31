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

extern f32 gFrameDelta;
extern M2C_UNK gMotionImpulse;

/**
 * If a rising/falling platform is active (gActiveRisingPlatform, passed by update_water_impulse),
 * reads its motion type via the pointer at platform+8, field +0x6C: type 3 (rising) sets the Y
 * component of gMotionImpulse (at +4) to +gFrameDelta and type 4 (falling) sets it to -gFrameDelta, so
 * the camera/water impulse is pushed with the platform. Other types leave the impulse unchanged.
 */
void apply_rising_platform_motion(void *platform) {
    s32 motionType;

    if (platform != NULL) {
        motionType = *M2C_FIELD(M2C_FIELD(platform, void **, 8), s32 **, 0x6C);
        switch (motionType) {                          /* irregular */
        case 3:
            M2C_FIELD(&gMotionImpulse, f32 *, 4) = (f32) gFrameDelta;
            return;
        case 4:
            M2C_FIELD(&gMotionImpulse, f32 *, 4) = (f32) -gFrameDelta;
            break;
        }
    }
}

