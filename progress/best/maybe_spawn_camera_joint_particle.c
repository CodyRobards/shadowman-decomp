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

u32 random_next(void); /* matched callee */
s8 * set_mem(s8 *, s8, s32); /* matched callee */
void * spawn_ambient_particle(s32, s32, f32); /* matched callee */
void transform_motion_point(void *, s32, void *, void *); /* matched callee */
extern M2C_UNK D_2186F8;
extern M2C_UNK gCameraMotion;
extern s32 gCameraMotionJointIndex;
extern f32 gCameraPosY;
extern f32 gWaterLevel;
extern f32 gWaterSurfaceHeightFromCamera;

void maybe_spawn_camera_joint_particle(s32 arg0) {
    s32 sp24;
    s32 sp10[3];
    s8 sp20;

    if ((random_next() % arg0) == 0) {
        sp10[0] = M2C_FIELD(&D_2186F8, s32 *, 0);
        sp10[1] = M2C_FIELD(&D_2186F8, s32 *, 4);
        sp10[2] = M2C_FIELD(&D_2186F8, s32 *, 8);
        set_mem(&sp20, 0, 0xC);
        transform_motion_point(&gCameraMotion, gCameraMotionJointIndex, &sp20, &sp20);
        if (((gWaterSurfaceHeightFromCamera + (gCameraPosY - sp24)) - *(f32 *)0x218704) > 0.0f) {
            spawn_ambient_particle((s32) &sp20, (s32) sp10, gWaterLevel);
        }
    }
}
