extern s32 receive_message(s32, s32, s32);
extern s32 send_message(void *, s32 *, s32, s32);
extern s32 gEntryUnpackRequestQueue;

/**
 * Queues an archive entry-unpack request: fills words 0, 1, 3 and 5 of a stack request with the
 * archive, destination buffer, entry id and reply queue, sends it (blocking) to the entry-unpack
 * request queue, and if waitForReply is set blocks receiving a reply message on that queue.
 */
void queue_archive_entry_unpack_request(s32 archive, s16 entryId, s32 destBuffer, s32 replyQueue, u8 waitForReply) {
    s32 request[6];
    request[0] = archive;
    request[1] = destBuffer;
    request[3] = (s32) entryId;
    request[5] = replyQueue;
    send_message(&gEntryUnpackRequestQueue, request, 1, replyQueue);
    if (waitForReply) {
        receive_message(replyQueue, 0, 1);
    }
}
