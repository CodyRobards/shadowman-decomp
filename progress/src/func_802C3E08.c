extern s32 gLevelId;
s32 func_8026E2F4(s32);
s32 func_802C3E08(void) {
    switch (gLevelId) {
    case 0xC:
        return func_8026E2F4(0x63);
    case 0xE:
        return func_8026E2F4(0x64);
    }
    return 1;
}

