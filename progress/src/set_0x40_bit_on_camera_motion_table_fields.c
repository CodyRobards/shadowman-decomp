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

void set_0x40_bit_on_camera_motion_table_fields(void) {
    s8 *temp;
    temp = (s8 *)(&gCameraMotionTable);
    (*(u16 *)(temp + (0x378))) = (u16) ((*(u16 *)(temp + (0x378))) | 0x40);
    (*(u16 *)((s8 *)(&gCameraMotionTable) + (0x7A0))) = (u16) ((*(u16 *)((s8 *)(&gCameraMotionTable) + (0x7A0))) | 0x40);
}

