s32 func_801046A0(s32, s32, s32, s32);
s32 func_801048A4(s32, s32);
u32 func_80104A14(s32);
s32 func_8010526C(s32, s32, u32);
extern s32 D_8004ADD8;
extern s32 D_8004ADE4;

void func_80104758(s32 arg0, s32 arg1) {
    s32 s1;
    s32 s3;
    u32 v0;
    u32 n;

    s1 = arg0;
    s3 = arg1;
    for (;;) {
        v0 = func_80104A14(s1);
        if (v0 == 0x52415721) {
            n = func_80104A14(s1 + 4);
            loop_goto_1:
            if (!(n & 3))
            {
            func_8010526C(s1 + 8, s3, n);
            s1 = s1 + 8 + n;
            if (v0 != 0x454E4421) {
                continue;
            }
            return;
        }
            else {
                n++;
                goto loop_goto_1;
            }}
        switch (v0) {
        case 0x454E4421:
            return;
        case 0x524E4301:
        case 0x524E5801:
            s1 = func_801046A0(s1, D_8004ADD8, s3, D_8004ADE4);
            s3 += 0x4000;
            break;
        case 0x46494C4C:
            func_801048A4(s1, s3);
            s1 += 8;
            s3 += 0x4000;
            break;
        default:
            return;
        }
    }
}
