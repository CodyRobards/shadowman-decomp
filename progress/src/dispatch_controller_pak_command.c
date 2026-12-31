s32 set_controller_motor_off();
s32 set_controller_motor_on();
s32 pfs_init_pak();
s32 func_80222244();
extern char gPadState[];
extern char gControllerPak[];

/* One controller-pak/motor command message (the value in msg[2] of the pak
 * message queue): command word at +0, and the pak channel in the byte at +4
 * (read only by the initialise case). */
typedef struct {
    s32 command;
    u8 channel;
} ControllerPakCommand;

/**
 * Handles one controller-pak command from the pak message queue:
 * 0 = initialise the pak (pfs_init_pak on the PFS object at gPadState+0xAC,
 *     for the channel in the message byte at +4),
 * 1 = rumble motor on, 2 = rumble motor off (the on/off helpers take the
 *     same gControllerPak PFS object; case 2 repeats the off call).
 * Any other command does nothing.
 */
void dispatch_controller_pak_command(ControllerPakCommand *pakCommand) {
    s32 commandId;
    commandId = pakCommand->command;
    switch ((u32)commandId) {
    default:
        return;
    case 0:
        pfs_init_pak(gPadState, gPadState + 0xAC, pakCommand->channel);
        return;
    case 1:
        set_controller_motor_on(gControllerPak, pakCommand);
        return;
    case 2:
        set_controller_motor_off(gControllerPak, pakCommand);
        set_controller_motor_off(gControllerPak);
        set_controller_motor_off(gControllerPak);
        return;
    }
}
