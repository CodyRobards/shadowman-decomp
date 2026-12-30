extern s32 gLiftDropStepsOther;
s32 flag_is_set(s32);
s32 func_802D383C(void) {
    if (gLiftDropStepsOther != 5) {
        return 0;
    }
    return flag_is_set(0x42) == 0;
}

