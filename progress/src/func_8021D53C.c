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

M2C_UNK init_rsp_task_buffer_queue();                            /* extern */
M2C_UNK init_frame_buffers();                            /* extern */
M2C_UNK init_pad_thread();                            /* extern */
M2C_UNK func_802224D0();                            /* extern */
M2C_UNK func_8022B80C();                            /* extern */
M2C_UNK func_80230DC0();                            /* extern */
M2C_UNK register_text_sources_from_asset(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK D_2D810C;
extern M2C_UNK gLevelArchive;
extern M2C_UNK *gCurrentView;

void func_8021D53C(void) {
    gCurrentView = &D_2D810C;
    register_text_sources_from_asset(&gLevelArchive, 0xB4);
    init_pad_thread();
    func_8022B80C();
    func_802224D0();
    init_rsp_task_buffer_queue();
    init_frame_buffers();
    func_80230DC0();
}

