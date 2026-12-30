s32 flag_is_set(s32);
extern s32 gLiftDropStepsOther;

void func_80242FD8(void) {
    gLiftDropStepsOther = 0;
    if (flag_is_set(0x99)) {
        gLiftDropStepsOther = 5;
    } else if (flag_is_set(0x98)) {
        gLiftDropStepsOther = 4;
    } else if (flag_is_set(0x97)) {
        gLiftDropStepsOther = 3;
    } else if (flag_is_set(0x96)) {
        gLiftDropStepsOther = 2;
    } else if (flag_is_set(0x95)) {
        gLiftDropStepsOther = 1;
    }
}

