void queue_archive_entry_unpack_request(s32, s32, s32, s32, s32);

void unpack_archive_entry_sync(s16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    queue_archive_entry_unpack_request(arg2, arg0, arg1, arg3, 1);
}

