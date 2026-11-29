extern s8 D_8004EE30;
extern s32 D_8007E680;
u32 func_80115298();
s32 func_80115340();
s32 func_80115528();
s32 func_80115764();
s32 func_801157D0();
s32 __osSiRawStartDma();
s32 func_80116D80();
u32 func_802DCE50();

u32 func_80115120(s32 arg0, s32 arg1, s32 arg2_in, s32 arg3, s32 arg4) {
  s32 arg2;
    u8 frame[40];
    s32 var_s2 = 2;
    u32 var_s0;
    u32 var_v0 = 0;
    u32 n;
    s32 *src;
    s32 *dst;
    s32 i;
  arg2 = arg2_in;
  arg2_in = 0;

    if ((arg4 == 1) || ((n = arg2 & 0xFFFF) >= 7U) || (n == 0)) {
        func_80115764();
        D_8004EE30 = 3;
        func_80115340(arg1, arg2 & 0xFFFF, arg3);
        __osSiRawStartDma(1, &D_8007E680);
        func_80116D80(arg0, 0, 1);
loop_4:
        __osSiRawStartDma(0, &D_8007E680);
        func_80116D80(arg0, 0, 1);
        src = &D_8007E680;
        do { for (i = 0; i < arg1; i++) {
            src++;
        } } while (0);
        dst = (s32 *)frame;
        {
            s32 *end = src + 8;
            do {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = src[3];
                /*__repair_update_run*/do { src += 4;
                dst += 4; } while (0);
            } while (src != end);
        }
        var_s0 = (u32)(frame[2] & 0xC0) >> 4;
        do { if (var_s0 != 0) {
            var_s0 = 1;
        } else if ((func_80115528(arg3) & 0xFF) != frame[38]) {
            var_s0 = func_802DCE50(arg0, arg1);
            if (var_s0 == 0) {
                var_s0 = 4;
            }
        } } while (0);
        if (var_s0 == 4 && (var_s2 -= 1) >= 0) {
            goto loop_4;
        }
        func_801157D0();
        return var_s0;
    }
    return var_v0;
}
