extern s32 D_80074BB0;
extern s16 D_80075F80;
extern s32 D_8005EA14;
void *func_80233CD8();
void func_8026E4E8();

void func_8026E82C(f32 *arg0, s32 arg1) {
    s32 pos[3];
    s32 state;
    s32 n;
    s32 i;
    u8 *e;
    void *t;

    pos[0] = (s32) arg0[0];
    pos[1] = (s32) arg0[1];
    pos[2] = (s32) arg0[2];
    state = D_80074BB0;
    n = D_80075F80;

    if (state == 2) {
        state = 0x12;
    } else if (state < 3) {
        if (state == 1) {
            state = 0x11;
        }
    } else if (state == 3) {
        state = 0x13;
    } else if (state == 0x10) {
        state = 0;
    }

    for (i = 1; i < n; i++) {
        e = (u8 *) &D_80075F80 + 10 * i;
        if (e[6] != state) {
            continue;
        }
        t = func_80233CD8(D_8005EA14, e[8]);
        if (pos[0] == *(s16 *) e + (s32) *(f32 *) ((u8 *) t + 0x24) &&
            pos[1] == *(s16 *) (e + 2) + (s32) *(f32 *) ((u8 *) t + 0x28) &&
            pos[2] == *(s16 *) (e + 4) + (s32) *(f32 *) ((u8 *) t + 0x2C)) {
            e[7] = arg1;
            return;
        }
    }
    func_8026E4E8(arg0, arg1);
}
