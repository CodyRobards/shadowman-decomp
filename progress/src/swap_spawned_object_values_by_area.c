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

extern void *gSpawnedType144Object;
extern s8 gAreaId;

/**
 * Level-10 fixup called from setup_level_scene and process_pending_level_transition: walks
 * gSpawnedType144Object (the type-0x144 spawned object) through +8 to the state at +0x6C, then
 * depending on gAreaId stores 14 through the state's +8 pointer and 15 through its +0xC pointer with 0
 * at +4 (area 3 or negative), or 15/14 with 1 at +4 otherwise.
 */
void swap_spawned_object_values_by_area(void) {
    void *objectState;

    objectState = M2C_FIELD(M2C_FIELD(gSpawnedType144Object, void **, 8), void **, 0x6C);
    if ((gAreaId == 3) || (gAreaId < 0)) {
        *M2C_FIELD(objectState, s32 **, 8) = 0xE;
        *M2C_FIELD(objectState, s32 **, 0xC) = 0xF;
        M2C_FIELD(objectState, s32 *, 4) = 0;
        return;
    }
    *M2C_FIELD(objectState, s32 **, 8) = 0xF;
    *M2C_FIELD(objectState, s32 **, 0xC) = 0xE;
    M2C_FIELD(objectState, s32 *, 4) = 1;
}

