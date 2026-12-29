extern f32 gStickXNeg[];
extern s32 gInputHeld;
extern char gActorSlots[];
extern f32 gFrameDelta;
extern char D_80075518[];
extern char gCamera[];
s32 func_8023DF7C();
s32 update_camera_ground_contact();
s32 func_802C43C0();
s32 func_802C6FA8();
s32 func_802CC190();

void func_802C6F5C(void) {
    char *q;
    char *s;
    if (!(gInputHeld & 0x40)) {
        if (func_802C43C0() == 0) {
            func_8023DF7C(gCamera, D_80075518, 0xD, 0xA, 0, 2);
        } else {
            func_8023DF7C(gCamera, D_80075518, 0xE, 0xA, 0, 2);
        }
    }
    if (gInputHeld & 4) {
        s = gCamera;
        *(f32 *)(s + 0x1C) = *(f32 *)(s + 0x1C) - gFrameDelta * gStickXNeg[0];
    } else if (gInputHeld & 8) {
        s = gCamera;
        *(f32 *)(s + 0x1C) = *(f32 *)(s + 0x1C) + gFrameDelta * gStickXNeg[1];
    }
    q = gActorSlots;
    if (*(s32 *)(q + 0xC) != 0 || *(s32 *)(q + 0x1C) != 0) {
        func_8023DF7C(gCamera, D_80075518, 0x61, 0xA, 0x28, 2);
    }
    update_camera_ground_contact();
    func_802CC190();
}
