extern u8 gPadState[];
s32 restore_vi_mode_and_black(void);
s32 send_message_to_masked_listeners(s32, s32);
s32 set_controller_motor_off(void *);
s32 pfs_init_pak(void *, void *, s32);

void func_80105D30(void) {
    u8 *base;
    u8 *s0;

    restore_vi_mode_and_black();
    send_message_to_masked_listeners(2, 3);
    base = gPadState;
    if (base[0x17D] != 0) {
        s0 = base + 0xAC;
        pfs_init_pak(base, s0, 0);
        set_controller_motor_off(s0);
        set_controller_motor_off(s0);
        set_controller_motor_off(s0);
        set_controller_motor_off(s0);
    }
    for (;;) {}
}
