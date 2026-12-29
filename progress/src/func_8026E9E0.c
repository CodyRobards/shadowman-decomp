extern s32 flag_is_set(s32);
extern s8 D_800311A0[];
extern s32 gLevelId;

s32 func_8026E9E0(void) {
    if (D_800311A0[gLevelId * 3 + 1] == 1 && gLevelId == 0 && flag_is_set(0xA) != 0) {
        return 1;
    }
    return 0;
}

