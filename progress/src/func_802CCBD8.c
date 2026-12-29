extern void update_water_impulse();
extern f32 gFrameDelta;
extern struct { f32 pad[6]; f32 x; } gCamera;

void func_802CCBD8(void) {
    if (gCamera.x < *(f32 *)0x218758) {
        do {
            gCamera.x += *(f32 *)0x21875C;
        } while (gCamera.x < *(f32 *)0x218758);
    }
    gCamera.x = gCamera.x - gCamera.x * (gFrameDelta * *(f32 *)0x218760);
    update_water_impulse();
}

