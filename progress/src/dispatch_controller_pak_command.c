s32 set_controller_motor_off();
s32 set_controller_motor_on();
s32 pfs_init_pak();
s32 func_80222244();
extern char gPadState[];
extern char D_80058FB4[];
void dispatch_controller_pak_command(void *arg0) {
    s32 temp_v1;
    temp_v1 = *(s32 *)arg0;
    switch ((u32)temp_v1) {
    default:
        return;
    case 0:
        pfs_init_pak(gPadState, gPadState + 0xAC, *((u8 *)arg0 + 4));
        return;
    case 1:
        set_controller_motor_on(D_80058FB4, arg0);
        return;
    case 2:
        set_controller_motor_off(D_80058FB4, arg0);
        set_controller_motor_off(D_80058FB4);
        set_controller_motor_off(D_80058FB4);
        return;
    }
}
