typedef struct { s32 type; s32 reply; s32 channel; f32 paramX, paramY, paramZ; } ChannelCommandMessage;
extern s32 send_message(void *, void *, s32);
extern s32 gChannelCommandIndex;
extern ChannelCommandMessage gChannelCommandMessages[];
extern u8 gSineOnOffState[];
extern u16 gCameraMotionMode;

/**
 * Queue a type-2 (start) channel command for `channel` with three float
 * parameters, unless camera motion mode bit 4 is set. The message is taken
 * from the rotating pool gChannelCommandMessages[gChannelCommandIndex]
 * (index advances mod 3 after sending), its reply field is cleared, and it
 * is blocking-sent to the channel queue in the gSineOnOffState block, whose
 * type-2 handler in run_channel_control_loop records the channel and calls
 * the channel's handler with this message. Callers pass channel 3 (camera
 * and weapon effects) or 1 (radial bursts).
 */
void queue_camera_command(s32 channel, f32 paramX, f32 paramY, f32 paramZ) {
    ChannelCommandMessage *message;
    s32 *messageIndexPtr;
    if (!(gCameraMotionMode & 4)) {
        ChannelCommandMessage *messages = gChannelCommandMessages;
        messageIndexPtr = &gChannelCommandIndex;
        message = messages + *messageIndexPtr;
        message->channel = channel;
        message->type = 2;
        message->reply = 0;
        message->paramX = paramX;
        message->paramY = paramY;
        message->paramZ = paramZ;
        send_message(gSineOnOffState, message, 1);
        *messageIndexPtr = (*messageIndexPtr + 1) % 3;
    }
}
