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

M2C_UNK free_texture_entries(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK unload_textures_for_owner(s32);                         /* extern */
M2C_UNK sweep_texture_slots(M2C_UNK);                     /* extern */
M2C_UNK load_camera_model();                            /* extern */
extern M2C_UNK D_25EB34;
extern s8 gCurrentViewChanged;
extern M2C_UNK D_8002D5B0;
extern M2C_UNK D_8002DBB0;
extern M2C_UNK *gCurrentView;
extern s32 gLoadedMenuObject;
extern s32 gCurrentMenuEntry;

void exit_menu_and_restore_view(void) {
    if (gCurrentMenuEntry == &D_8002DBB0) {
        load_camera_model();
    }
    gCurrentViewChanged = 1;
    gCurrentView = &D_25EB34;
    unload_textures_for_owner(gLoadedMenuObject);
    free_texture_entries(&D_8002D5B0, 0x3E);
    sweep_texture_slots(1);
}

