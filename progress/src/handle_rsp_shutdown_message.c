extern u8 gPadState[];
s32 restore_vi_mode_and_black(void);
s32 send_message_to_masked_listeners(s32, s32);
s32 set_controller_motor_off(void *);
s32 pfs_init_pak(void *, void *, s32);

/**
 * RSP message-3 shutdown handler: restores the VI in black, notifies masked listeners, and if the pad
 * thread is running (+0x17D) initialises the controller pak at +0xAC and switches its motor off four
 * times. It then parks forever in an empty loop.
 */
void handle_rsp_shutdown_message(void) {
    u8 *padState;
    u8 *controllerPak;

    restore_vi_mode_and_black();
    send_message_to_masked_listeners(2, 3);
    padState = gPadState;
    if (padState[0x17D] != 0) {
        controllerPak = padState + 0xAC;
        pfs_init_pak(padState, controllerPak, 0);
        set_controller_motor_off(controllerPak);
        set_controller_motor_off(controllerPak);
        set_controller_motor_off(controllerPak);
        set_controller_motor_off(controllerPak);
    }
    for (;;) {}
}
