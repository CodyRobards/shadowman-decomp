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

extern f32 gCameraShakeAmplitude;
extern s32 gCameraShakePhase;

/**
 * Start a camera shake with the given amplitude: store it to
 * gCameraShakeAmplitude (at D_80045B50+4) and reset the shake phase to
 * zero. dispatch_camera_update then advances the phase each frame,
 * adding sin(phase) * amplitude to the camera shake angle while the
 * amplitude decays. Called with 25.0f when update_falling_object's
 * object slams into the ground. The phase is cleared with an integer
 * zero store, as in the original.
 */
void start_camera_shake(f32 amplitude) {
    gCameraShakeAmplitude = amplitude;
    gCameraShakePhase = 0;
}
