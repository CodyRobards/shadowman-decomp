extern s32 gInputHeld, D_80075518, gCamera;
s32 func_8023DF7C(s32 *, s32 *, s32, s32, s32, s32);
s32 func_802C392C();
void func_802C3BC0(void) {
    func_802C392C();
    if (gInputHeld & 0x20) {
        if (gInputHeld & 4) {
            func_8023DF7C(&gCamera, &D_80075518, 0x32, 10, 25, 2);
        } else if (gInputHeld & 8) {
            func_8023DF7C(&gCamera, &D_80075518, 0x33, 10, 25, 2);
        }
    } else if (gInputHeld & 4) {
        func_8023DF7C(&gCamera, &D_80075518, 6, 10, 75, 2);
    } else if (gInputHeld & 8) {
        func_8023DF7C(&gCamera, &D_80075518, 7, 10, 75, 2);
    }
    if (gInputHeld & 0x800000) {
        func_8023DF7C(&gCamera, &D_80075518, 0x32, 10, 25, 2);
    } else if (gInputHeld & 0x1000000) {
        func_8023DF7C(&gCamera, &D_80075518, 0x33, 10, 25, 2);
    }
}
