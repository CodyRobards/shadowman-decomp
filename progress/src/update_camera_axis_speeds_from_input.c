extern s32 gInputHeld;
extern f32 D_80030E44;
extern f32 D_80030E4C;
extern f32 D_800458A0;
extern f32 D_800458A4;

void update_camera_axis_speeds_from_input(void) {
    if (gInputHeld & 1) {
        D_80030E4C = D_800458A4;
    } else if (gInputHeld & 2) {
        D_80030E4C = -D_800458A4;
    }
    if (gInputHeld & 8) {
        D_80030E44 = D_800458A0 * *(f32 *)0x218538;
    } else if (gInputHeld & 4) {
        D_80030E44 = -D_800458A0 * *(f32 *)0x21853C;
    }
}

