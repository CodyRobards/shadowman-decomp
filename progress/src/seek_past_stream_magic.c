s32 stream_seek_to(s32, s32, s32);
s32 stream_at_end(s32);
s32 read_stream_bytes(s32 *, s32, s32, s32);

s32 seek_past_stream_magic(s32 arg0, s32 arg1) {
    s32 sp10;

    while (1) {
        read_stream_bytes(&sp10, 4, 1, arg0);
        if (stream_at_end(arg0) != 0) {
            return 0;
        }
        stream_seek_to(arg0, -3, 1);
        if (sp10 == arg1) {
            break;
        }
    }
    stream_seek_to(arg0, 3, 1);
    return 1;
}

