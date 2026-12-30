s32 stream_read_u8(s32);
s32 stream_read_s16(s32);

void skip_stream_entries(s32 arg0, s32 arg1) {
    s16 i;
    s16 j;

    for (i = arg1 - 1; i != -1; i--) {
        stream_read_s16(arg0);
        stream_read_u8(arg0);
        for (j = stream_read_u8(arg0) - 1; j != -1; j--) {
            stream_read_s16(arg0);
        }
        stream_read_u8(arg0);
        stream_read_u8(arg0);
    }
}

