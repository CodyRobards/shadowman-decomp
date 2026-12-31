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

s32 report_result();
extern s32 gSaveMenuList;

/**
 * Reports the save menu list as the result on the given save menu object: a one-call thunk to
 * report_result(saveMenu, gSaveMenuList), matching the default case in
 * wait_for_pak_reply_and_report_result. report_result stores the value at +0x30 of the owner and sets
 * flag bits 0x88 at +0x36.
 */
void report_save_menu_list_result(s32 saveMenu) {
    report_result(saveMenu, gSaveMenuList);
}

