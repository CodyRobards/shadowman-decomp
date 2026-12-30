extern s32 gLiftDropSteps9;
s32 flag_is_set(s32);
s32 func_802D37E4(void) {
    if (gLiftDropSteps9 != 5) {
        return 0;
    }
    return flag_is_set(0x40) == 0;
}

