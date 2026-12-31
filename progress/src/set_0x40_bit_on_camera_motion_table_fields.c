/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;



#define M2C_CARRY 0

#endif

extern M2C_UNK gCameraMotionTable;

/**
 * Sets bit 0x40 in the u16 fields at offsets 0x378 and 0x7A0 of gCameraMotionTable (the same field in
 * two successive entries). Called indirectly (no direct callers found); the exact meaning of that flag
 * bit in the table entries is not established from the loaded code.
 */
void set_0x40_bit_on_camera_motion_table_fields(void) {
    s8 *table;
    table = (s8 *)(&gCameraMotionTable);
    (*(u16 *)(table + (0x378))) = (u16) ((*(u16 *)(table + (0x378))) | 0x40);
    (*(u16 *)((s8 *)(&gCameraMotionTable) + (0x7A0))) = (u16) ((*(u16 *)((s8 *)(&gCameraMotionTable) + (0x7A0))) | 0x40);
}

