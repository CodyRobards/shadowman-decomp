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

s32 carve_range_at_ram_megabyte_boundary(s32, s32, M2C_UNK *);             /* extern */
M2C_UNK set_video_mode(M2C_UNK);                     /* extern */
extern M2C_UNK D_2020D8;
extern M2C_UNK D_2020E8;
extern u32 gRamSize;
extern M2C_UNK gViewportConfig;
extern s32 gCurrentVideoMode;

/**
 * Reserves the two display-buffer ranges from the heap at startup: a double-size range and a
 * single-size range (sized up when more than 4 MiB of RAM is present), stored in gViewportConfig. It
 * then resets the resolution index to -1, sets the current video mode to 2, and calls
 * set_video_mode(0) so the mode change (2 to 0) forces the new VI mode to be applied.
 */
void setup_framebuffers_and_video_mode(void) {
    s32 firstRangeStart;
    s32 displayRangeUnitSize;

    displayRangeUnitSize = 0x25800;
    if ((u32) gRamSize > 0x400000U) {
        displayRangeUnitSize = 0x54600;
    }
    firstRangeStart = carve_range_at_ram_megabyte_boundary(displayRangeUnitSize * 2, 0, &D_2020D8);
    M2C_FIELD(&gViewportConfig, s32 *, 0) = firstRangeStart;
    M2C_FIELD(&gViewportConfig, s32 *, 4) = carve_range_at_ram_megabyte_boundary(displayRangeUnitSize, firstRangeStart, &D_2020E8);
    gCurrentVideoMode = 2;
    M2C_FIELD(&gViewportConfig, s16 *, 8) = -1;
    set_video_mode(0);
}

