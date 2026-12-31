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

M2C_UNK mark_object_finished(s32);                         /* extern */
M2C_UNK start_screen_fade(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_802DAE88();                            /* extern */
extern M2C_UNK D_2286E8;
extern M2C_UNK *gPreviousView;
extern s32 D_8007DC08;

void finish_object_and_start_exit_fade(s32 arg0) {
    func_802DAE88();
    D_8007DC08 = 3;
    start_screen_fade(4, 0x3C, 0, 0, 0);
    mark_object_finished(arg0);
    gPreviousView = &D_2286E8;
}

