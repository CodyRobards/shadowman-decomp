typedef struct { s32 a; s16 b; } St802C2CC0;
extern u32 gInputHeld;
extern f32 gStickYPos;
extern St802C2CC0 D_80075518;
extern u8 gCamera[];
void func_8023DF7C();

void func_802C2CC0(void) {
    if (gInputHeld & 1) {
        if ((gInputHeld & 0x24) == 0x24 || (gInputHeld & 0x800000)) {
            func_8023DF7C(gCamera, &D_80075518, 0xA6, 0xA, 0xA, 2);
        } else if ((gInputHeld & 0x28) == 0x28 || (gInputHeld & 0x1000000)) {
            func_8023DF7C(gCamera, &D_80075518, 0xA7, 0xA, 0xA, 2);
        } else if (gStickYPos < *(f32 *)0x2183A0) {
            func_8023DF7C(gCamera, &D_80075518, 8, 0xA, 0x4B, 2);
        } else if (D_80075518.b == 0) {
            func_8023DF7C(gCamera, &D_80075518, 2, 0xA, 0, 2);
        } else if (D_80075518.b == 1) {
            func_8023DF7C(gCamera, &D_80075518, 3, 0xA, 0, 2);
        } else {
            func_8023DF7C(gCamera, &D_80075518, 4, 0xA, 0x4B, 2);
        }
    }
    if ((gInputHeld & 2) && (gInputHeld & 0x24) != 0x24 && (gInputHeld & 0x28) != 0x28) {
        func_8023DF7C(gCamera, &D_80075518, 9, 0xA, 0x28, 2);
    }
}

