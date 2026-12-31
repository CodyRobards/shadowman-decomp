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

extern s32 gCameraShotVelocityScale;
extern void *gPendingCameraShotEntry;

/**
 * Queues an entry for the camera shot-velocity move: follows entry+8 to its owner and owner+0x68 to
 * the child object, and when that child exists and has flag 4 at +0x10, stores entry in
 * gPendingCameraShotEntry and sets gCameraShotVelocityScale to 1 for move_camera_along_shot_velocity
 * to consume.
 */
void queue_camera_shot_for_flagged_entry(void *entry) {
    void *childObject;

    childObject = M2C_FIELD(M2C_FIELD(entry, void **, 8), void **, 0x68);
    if ((childObject != NULL) && (*M2C_FIELD(childObject, s32 **, 0x10) & 4)) {
        gPendingCameraShotEntry = entry;
        gCameraShotVelocityScale = 1;
    }
}

