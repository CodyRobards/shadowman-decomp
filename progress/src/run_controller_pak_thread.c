extern char gPadState[];
extern char D_80058F34[];
s32 start_controller_status_dma();
s32 unpack_controller_status_data();
s32 start_controller_pad_read_dma();
s32 unpack_controller_pad_data();
s32 init_controller_pif();
s32 set_controller_motor_off();
s32 pfs_init_pak();
s32 receive_message();
s32 send_message();
s32 set_os_event_message();
u32 dispatch_pfs_file_command();
u32 dispatch_controller_pak_command();
s32 osCreateMesgQueue();

/**
 * Controller/PIF service thread. Sets up the SI message queue (event 5),
 * probes the controllers, unpacks the first pad read, initialises the
 * controller pak and turns the motors off. It then loops on the pak
 * message queue at controllerData+0x114: 1 = read pads, 2 = read
 * controller status, 3 = PFS file operation, 4 = pak/motor command,
 * replying the result to the queue stored in msg[1] when present.
 * The sub-objects inside gPadState are at +0x1C (controller status),
 * +0x2C (pad data), +0xAC (pak) and +0x114 (pak message queue).
 */
void run_controller_pak_thread(void) {
    s32 *msg;
    s32 *controllerData;
    s32 *pakMesgQueue;
    s32 replyQueue;
    u32 replyValue;
    s32 *controllerField;

    osCreateMesgQueue(gPadState, gPadState + 0x18, 1);
    set_os_event_message(5, gPadState, 0);
    init_controller_pif(gPadState, gPadState + 0x17C, gPadState + 0x1C);
    start_controller_pad_read_dma(gPadState);
    do {
    } while (receive_message(gPadState, NULL, 0) == -1);
    controllerField = (s32 *)D_80058F34;
    unpack_controller_pad_data(controllerField);
    controllerData = (s32 *)((char *)controllerField - 0x2C);
    pfs_init_pak(controllerData, (char *)controllerData + 0xAC, 0);
    controllerField = (s32 *)((char *)controllerData + 0xAC);
    set_controller_motor_off(controllerField);
    set_controller_motor_off(controllerField);
    set_controller_motor_off(controllerField);
    set_controller_motor_off(controllerField);
    pakMesgQueue = (s32 *)((char *)controllerData + 0x114);
for (;;)
{
loop_4:
    receive_message(pakMesgQueue, &msg, 1);
    replyValue = (u32)msg[0];
    switch (replyValue) {
    case 1:
        start_controller_pad_read_dma(controllerData);
        receive_message(controllerData, NULL, 1);
        unpack_controller_pad_data((char *)pakMesgQueue - 0xE8);
        break;
    case 2:
        start_controller_status_dma(controllerData);
        receive_message(controllerData, NULL, 1);
        unpack_controller_status_data((char *)pakMesgQueue - 0xF8);
        break;
    case 4:
        replyValue = dispatch_controller_pak_command(msg[2]);
        break;
    case 3:
        replyValue = dispatch_pfs_file_command(msg[2]);
        break;
    }
    replyQueue = msg[1];
    if (replyQueue == 0) {
        continue;
    }
break;
}
    send_message(replyQueue, replyValue, 0);
    goto loop_4;
}
