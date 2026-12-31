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

s32 register_object_records_in_texture_table();
extern s32 D_8007DA70;

/**
 * Registers the level-entry script objects in the texture table: walks
 * the 20 object-list slots at D_8007DA70 (the slots start_level_entry
 * clears before loading the script asset) and, for each non-NULL list,
 * registers every 0xC-byte record in it. Runs at the end of
 * start_level_entry, after the script asset has been loaded.
 */
void register_level_entry_slot_objects_in_texture_table(void) {
    char *slotPtr;
    s32 objectList;
    s32 slotIndex;

    slotIndex = 0;
    slotPtr = &D_8007DA70;
    do {
        objectList = *(s32 *)slotPtr;
        slotIndex += 1;
        if (objectList != 0) {
            register_object_records_in_texture_table(objectList);
        }
        slotPtr += 4;
    } while (slotIndex < 0x14);
}
