extern u8 gPadState[];
s32 restore_vi_mode_and_black(void);
s32 func_80105C44(s32, s32);
s32 func_801144F0(void *);
s32 pfs_init_pak(void *, void *, s32);

void func_80105D30(void) {
    u8 *base;
    u8 *s0;

    restore_vi_mode_and_black();
    func_80105C44(2, 3);
    base = gPadState;
    if (base[0x17D] != 0) {
        s0 = base + 0xAC;
        pfs_init_pak(base, s0, 0);
        func_801144F0(s0);
        func_801144F0(s0);
        func_801144F0(s0);
        func_801144F0(s0);
    }
    for (;;) {}
}
