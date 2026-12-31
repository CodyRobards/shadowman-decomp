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

M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
s32 is_camera_motion_gate_word_zero();                                /* extern */
extern s32 D_800458F0;
extern M2C_UNK gCameraMotion;
extern M2C_UNK gCamera;
extern s32 gUnderwater;

/**
 * Called every frame from the big camera update. When the word at 0x80075B18 is zero and the
 * D_800458F0 flag is clear, it starts camera motion slot 2 (id 0x67 underwater, else 0x4F) unless flag
 * bit2 at gCameraMotion+0x1C is set, and restarts slots 0 and 1 with motion -1 while their ids are not
 * -1. In the start_motion calls, (u8 *)&gCameraMotion + 0x50 is &gCamera and (u8 *)&gCamera - 0x50 is
 * &gCameraMotion, the two globals being 0x50 bytes apart.
 */
void update_camera_motion_slots(void) {
char *__repair_addr;

    M2C_UNK motionId;

    if (((is_camera_motion_gate_word_zero() & 0xFF) == 1) && (D_800458F0 == 0)) {
__repair_addr = (char *)(((M2C_UNK *) ((u8 *) &gCamera - 0x50)));

        if (!(M2C_FIELD(__repair_addr, u16 *, 0x1C) & 4)) {
            if (gUnderwater != 0) {
                motionId = 0x67;
                start_motion(((M2C_UNK *) ((u8 *) &gCameraMotion + 0x50)), ((M2C_UNK *) ((u8 *) &gCamera - 0x50)), motionId, 0xA, 0x78, 2);
            } else {
                motionId = 0x4F;
                start_motion(((M2C_UNK *) ((u8 *) &gCameraMotion + 0x50)), ((M2C_UNK *) ((u8 *) &gCamera - 0x50)), motionId, 0xA, 0x4B, 2);
            }
        }
        if (M2C_FIELD(&gCameraMotion, s16 *, 0) != -1) {
            start_motion(&gCamera, &gCameraMotion, -1, 0xA, 0x4B, 0);
        }
        if (M2C_FIELD(&gCameraMotion, s16 *, 2) != -1) {
            start_motion(&gCamera, &gCameraMotion, -1, 0xA, 0x4B, 1);
        }
    }
}

