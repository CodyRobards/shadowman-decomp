void func_8023DF7C(void *, void *, s32, s32, s32, s32);
void func_8026B618(s32, s32);
extern s32 gInputPressed;
extern u8 gCamera[];
extern struct { u8 pad[0x44]; u8 *p; } D_80075518;

void func_802CE65C(void) {
    if (gInputPressed & 0x200) {
        func_8023DF7C(gCamera, &D_80075518, 0xFB, 0xA, 0x32, 1);
        *(f32 *)(D_80075518.p + 0x20C) = *(f32 *)0x218844;
    } else {
        func_8026B618(1, 0);
    }
}

