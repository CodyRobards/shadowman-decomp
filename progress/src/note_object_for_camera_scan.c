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

extern s32 gFlaggedObjectFound;

/* Actor node the camera-scan callback tests (the attackType/flags44
 * slots of ShadowmanActorNode): attack type byte at +0x3B, flags word
 * at +0x44. */
typedef struct {
    u8 pad00[0x3B];
    u8 attackType;
    u8 pad3C[8];
    s32 flags44;
} CameraScanActor;

/* Object handed to the camera-scan callback: its actor node is at +0x6C. */
typedef struct {
    u8 pad00[0x6C];
    CameraScanActor *actor;
} CameraScanLinkedObject;

/**
 * Camera-scan callback (passed to for_each_object by
 * camera_object_scan_is_clear): if no flagged object has been found yet
 * and this object's actor has attackType >= 2 with flags44 bit 1 set,
 * set gFlaggedObjectFound so the caller knows the camera must avoid
 * this object. The list object argument is unused.
 */
void note_object_for_camera_scan(void *unusedObject, CameraScanLinkedObject *linkedObject) {
    CameraScanActor *actor;

    if (gFlaggedObjectFound == 0) {
        actor = linkedObject->actor;
        if ((actor->attackType >= 2U) && (actor->flags44 & 2)) {
            gFlaggedObjectFound = 1;
        }
    }
}
