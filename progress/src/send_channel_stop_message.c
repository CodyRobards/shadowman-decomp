/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 send_message();
extern s32 gChannelCommandIndex;
extern char gChannelCommandMessages[];
extern char gSineOnOffState[];

/**
 * Sends a type-3 (stop) channel-control message to the gSineOnOffState queue: marks the current
 * rotating slot in gChannelCommandMessages (3 slots of 0x18 bytes) with type 3, posts it with
 * send_message, and advances the slot index modulo 3. Called on menu open and transitions to stop the
 * running channel effect handled by run_channel_control_loop.
 */
void send_channel_stop_message(void) {
    char *messageBase;
    s32 *message;

    messageBase = gChannelCommandMessages;
    message = (gChannelCommandIndex * 0x18) + messageBase;
    *message = 3;
    send_message(gSineOnOffState, message, 1);
    gChannelCommandIndex = (gChannelCommandIndex + 1) % 3;
}

