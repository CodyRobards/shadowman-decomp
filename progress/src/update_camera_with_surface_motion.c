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

M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK maybe_spawn_camera_joint_particle(M2C_UNK);                     /* extern */
M2C_UNK start_camera_surface_motion();                            /* extern */
M2C_UNK update_camera_from_input(f32);                         /* extern */
extern s32 gInputHeld;
extern f32 gWaterSurfaceHeightFromCamera;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;
extern s32 gUnderwater;

/**
 * Per-frame camera step reached through a table: restarts idle motion 0x2A in slot 2 unless input bit
 * 0x80 is held, starts the surface motion when dry or near the surface, applies input scaled by the
 * ROM constant at 0x218754, and maybe spawns a joint particle.
 */
void update_camera_with_surface_motion(void) {
    if (!(gInputHeld & 0x80)) {
        start_motion(&gCamera, &gCameraMotion, 0x2A, 0xA, 0x118, 2);
    }
    if ((gUnderwater == 0) || (gWaterSurfaceHeightFromCamera < *(f32 *)0x218750)) {
        start_camera_surface_motion();
    }
    update_camera_from_input(*(f32 *)0x218754);
    maybe_spawn_camera_joint_particle(0xA);
}

