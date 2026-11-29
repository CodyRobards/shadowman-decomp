s32 func_80221614(u8 *, s16, s16, s32, s32, s32, s32, s32);

void func_802213DC(u8 *arg0, u8 *arg1, u16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    u16 sp20;
  u16 key;
    s16 var_s0;
    s16 var_s2;
    s16 var_v0;
    u16 var_s1;
    u8 temp_v0;
    unsigned char temp;

    var_s1 = arg2;
    sp20 = arg2;
    var_s2 = arg3;
    var_s0 = 0;
    if (*arg1 != 0) {
        var_v0 = 0;
        key = sp20;
        do {
            temp_v0 = *(arg1 + var_v0);
            var_s0 += 1;
            if (temp_v0 == 0xA) {
                var_s1 = key;
                var_s2 += *arg0 & 0x7F;
            } else {
                temp = (unsigned char)(temp_v0 - 0x20);
                var_s1 += func_80221614(arg0, (s16)var_s1, var_s2, temp, arg4 & 0xFF, arg5 & 0xFF, arg6 & 0xFF, arg7 & 0xFF);
            }
            var_v0 = var_s0;
        } while (*(arg1 + var_s0) != 0);
    }
}
