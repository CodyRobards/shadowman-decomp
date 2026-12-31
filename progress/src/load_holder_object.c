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

s32 load_object_into_holder();
extern char gCameraArchive[];

/**
 * Loads the object named by this holder (archive pointer at +0x10, entry id at +0x14) via
 * load_object_into_holder. The alternate allocator is selected only for the camera archive's entry
 * 0x2C1; every other entry uses the normal allocator.
 */
void load_holder_object(void *holder) {
    s32 useAltAllocator;

    useAltAllocator = 0;
    if (M2C_FIELD(holder, s32 *, 0x10) == gCameraArchive) {
        useAltAllocator = M2C_FIELD(holder, s16 *, 0x14) == 0x2C1;
    }
    load_object_into_holder(holder, useAltAllocator);
}

