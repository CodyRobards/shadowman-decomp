void queue_archive_entry_unpack_request(s32, s32, s32, s32, s32);

/**
 * Synchronous wrapper around queue_archive_entry_unpack_request: requests unpacking of entryId from
 * archive into destBuffer and blocks for the reply on replyQueue (waitForReply=1), unlike the async
 * queueing form.
 */
void unpack_archive_entry_sync(s16 entryId, s32 destBuffer, s32 archive, s32 replyQueue) {
    queue_archive_entry_unpack_request(archive, entryId, destBuffer, replyQueue, 1);
}

