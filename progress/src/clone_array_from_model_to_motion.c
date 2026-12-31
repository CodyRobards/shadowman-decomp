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

s32 alloc_zeroed_block(s32, M2C_UNK, M2C_UNK);           /* extern */
M2C_UNK memcpy(s32, s32, s32);                      /* extern */

typedef struct ModelEntryArraySource {
    u8 pad00[0x28];
    s32 entries;    /* +0x28: array of 8-byte entries */
    u8 pad2C[0x0E];
    u16 entryCount; /* +0x3A */
} ModelEntryArraySource;

typedef struct MotionClonedArrayDest {
    u8 pad00[0x4C];
    s32 clonedEntries; /* +0x4C */
} MotionClonedArrayDest;

/**
 * Clones a counted array from a model-like source into a motion struct.
 * Allocates a zeroed block of entryCount (+0x3A) * 8 bytes (heap class 2),
 * stores it in the destination's +0x4C slot, then copies the source array
 * at +0x28 into it. Only called from init_camera, which passes the camera
 * model and &gCameraMotion just before start_motion/evaluate_animation_set.
 */
void clone_array_from_model_to_motion(ModelEntryArraySource *model, MotionClonedArrayDest *motion) {
    s32 clonedArray;

    clonedArray = alloc_zeroed_block(model->entryCount * 8, 2, 0);
    motion->clonedEntries = clonedArray;
    memcpy(clonedArray, model->entries, model->entryCount * 8);
}
