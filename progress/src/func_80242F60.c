s32 flag_is_set(s32);
extern s32 gLiftDropSteps9;

void func_80242F60(void) {
    gLiftDropSteps9 = 0;
    if (flag_is_set(0x94)) {
        gLiftDropSteps9 = 5;
    } else if (flag_is_set(0x93)) {
        gLiftDropSteps9 = 4;
    } else if (flag_is_set(0x92)) {
        gLiftDropSteps9 = 3;
    } else if (flag_is_set(0x91)) {
        gLiftDropSteps9 = 2;
    } else if (flag_is_set(0x90)) {
        gLiftDropSteps9 = 1;
    }
}

