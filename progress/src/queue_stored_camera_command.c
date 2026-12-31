/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

void queue_camera_command(s32 channel, f32 paramX, f32 paramY, f32 paramZ); /* extern */
extern StoredChannelCommand gStoredChannelCommand;

/**
 * Re-queue the stored channel command in gStoredChannelCommand: forwards its
 * channel and three float parameters to queue_camera_command, which rebuilds
 * the type-2 message (the stored copy's type/reply words are not sent). No
 * direct callers are known; reached through a pointer or table.
 */
void queue_stored_camera_command(void) {
    StoredChannelCommand *storedCommand;
    storedCommand = &gStoredChannelCommand;
    queue_camera_command(storedCommand->channel, storedCommand->paramX, storedCommand->paramY, storedCommand->paramZ);
}
