s8 func_80104F44(s32);

s8 *func_80226E84(s8 *arg0, s32 arg1, s32 arg2) {
    u32 temp_v0_2;
    s32 var_s1;
    s32 ten;
    s32 ff;
    s32 mone;
    s8 *var_s0;
    s8 *var_s2;
    s8 temp_v0;

    var_s1 = arg1 - 1;
    var_s2 = arg0;
    if (arg1 != 0) {
        ten = 10;
        ff = 0xFF;
        mone = -1;
        var_s0 = arg0 + mone;
        for (;;)
{
        u8 temp;
        temp_v0 = func_80104F44(arg2);
        *var_s2 = temp_v0;
        /*__repair_loop_weight*/do { var_s0 += 1; } while (0);
        temp = (u8) temp_v0;
        temp_v0_2 = temp;
        do { var_s2 += 1; } while (0);
        do { do { do { if (temp_v0_2 == ten) {
            *var_s0 = 0;
            goto block_7;
        } } while (0); } while (0); } while (0);
        do { do { do { var_s1 -= 1; } while (0); } while (0); } while (0);
        do { if (temp_v0_2 == ff) {
            *var_s0 = 0;
            return NULL;
        } } while (0);
        if (var_s1 == mone) {
            goto block_7;
        }
        continue;
break;
}
    }
block_7:
    *var_s2 = 0;
    return var_s2;
}
