extern f32 D_8002D410[];
extern s32 D_8002D420;
extern char gActorSlots[];
extern f32 D_80074BC0;
extern char D_80075518[];
extern char gCamera[];
s32 func_8023DF7C();
s32 func_802C3274();
s32 func_802C43C0();
s32 func_802C6FA8();
s32 func_802CC190();

void func_802C6F5C(void) {
    char *q;
    char *s;
    if (!(D_8002D420 & 0x40)) {
        if (func_802C43C0() == 0) {
            func_8023DF7C(gCamera, D_80075518, 0xD, 0xA, 0, 2);
        } else {
            func_8023DF7C(gCamera, D_80075518, 0xE, 0xA, 0, 2);
        }
    }
    if (D_8002D420 & 4) {
        s = gCamera;
        *(f32 *)(s + 0x1C) = *(f32 *)(s + 0x1C) - D_80074BC0 * D_8002D410[0];
    } else if (D_8002D420 & 8) {
        s = gCamera;
        *(f32 *)(s + 0x1C) = *(f32 *)(s + 0x1C) + D_80074BC0 * D_8002D410[1];
    }
    q = gActorSlots;
    if (*(s32 *)(q + 0xC) != 0 || *(s32 *)(q + 0x1C) != 0) {
        func_8023DF7C(gCamera, D_80075518, 0x61, 0xA, 0x28, 2);
    }
    func_802C3274();
    func_802CC190();
}
