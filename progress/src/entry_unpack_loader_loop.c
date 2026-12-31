#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

M2C_UNK unpack_entry_chunks(s32, s32, s32, s32);
s32 read_word(s32);
M2C_UNK receive_message(M2C_UNK *, void **, M2C_UNK);
M2C_UNK send_message(s32, M2C_UNK, M2C_UNK);
M2C_UNK osCreateMesgQueue(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern M2C_UNK gEntryUnpackRequestQueue;
extern M2C_UNK gEntryUnpackRequestMsgBuffer;
extern M2C_UNK gEntryUnpackReplyQueue;
extern M2C_UNK gEntryUnpackReplyMsgBuffer;

/**
 * Entry-unpack loader thread loop: creates the request and reply message queues (10 slots each), then
 * forever waits for a request, unpacks the requested archive entry's chunks into the caller's buffer
 * via unpack_entry_chunks, and acknowledges completion by sending the 0x0C0DFACE magic to the
 * request's reply queue.
 */
void entry_unpack_loader_loop(void) {
    void *request;
    s32 *archiveBasePtr;
    s32 entryOffset;
    s32 entrySrc;
    s32 completionMagic;

    completionMagic = 0x0C0DFACE;
    osCreateMesgQueue(&gEntryUnpackRequestQueue, &gEntryUnpackRequestMsgBuffer, 0xA);
    osCreateMesgQueue(&gEntryUnpackReplyQueue, &gEntryUnpackReplyMsgBuffer, 0xA);
    for (;;) {
        receive_message(&gEntryUnpackRequestQueue, &request, 1);
        archiveBasePtr = M2C_FIELD(request, s32 **, 0);
        entryOffset = M2C_FIELD(request, s16 *, 0xE) * 0xC;
        entrySrc = read_word(*archiveBasePtr + entryOffset) + *archiveBasePtr;
        unpack_entry_chunks(entrySrc, M2C_FIELD(request, s32 *, 4), read_word(*archiveBasePtr + entryOffset + 8), read_word(*archiveBasePtr + entryOffset + 4));
        send_message(M2C_FIELD(request, s32 *, 0x14), completionMagic, 1);
    }
}
