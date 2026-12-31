/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
void post_archive_entry_unpack_request();
/**
 * Asynchronous counterpart of unpack_archive_entry_sync (same parameter order): reorders the arguments
 * for post_archive_entry_unpack_request and passes 0 as the extra wait flag, so the unpack is queued
 * to entry_unpack_loader_loop without waiting for a reply.
 */
void unpack_archive_entry_async(s16 entryId, s32 destBuffer, s32 archive, s32 replyQueue) {
    post_archive_entry_unpack_request(archive, entryId, destBuffer, replyQueue, /* extra? */ 0);
}
