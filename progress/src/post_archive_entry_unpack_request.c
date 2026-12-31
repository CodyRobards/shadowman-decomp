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

M2C_UNK send_message(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK gEntryUnpackRequestQueue;
extern M2C_UNK gEntryUnpackRequest;

/**
 * Fills the static gEntryUnpackRequest message (archive at word 0, entry id at word 3, destination
 * buffer at word 1, reply queue at word 5) and sends it to the entry-unpack request queue for
 * entry_unpack_loader_loop to unpack; unlike queue_archive_entry_unpack_request it does not wait for a
 * reply.
 */
void post_archive_entry_unpack_request(s32 archive, s16 entryId, s32 destBuffer, s32 replyQueue) {
    M2C_FIELD(&gEntryUnpackRequest, s32 *, 0) = archive;
    M2C_FIELD(&gEntryUnpackRequest, s32 *, 0xC) = (s32) entryId;
    M2C_FIELD(&gEntryUnpackRequest, s32 *, 4) = destBuffer;
    M2C_FIELD(&gEntryUnpackRequest, s32 *, 0x14) = replyQueue;
    send_message(&gEntryUnpackRequestQueue, &gEntryUnpackRequest, 1);
}

