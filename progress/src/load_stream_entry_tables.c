/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 init_stream_reader();
s32 close_stream();
s16 stream_read_u8();
s16 stream_read_s16();
s32 find_streamed_entry_for_model_id();
s32 skip_stream_entries();
s32 allocate_and_load_stream_entries();
s32 sort_stream_entry_table_by_first_id();

void load_stream_entry_tables(s32 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4) {
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 var_s1;
    s16 var_s3;
    s16 var_v0;
    s32 temp_v0;
    s32 temp_v0_4;

    if ((arg0 != 0) && (arg1 != -1)) {
        var_s3 = 0;
        temp_v0 = init_stream_reader(arg0, arg1);
        temp_v0_2 = stream_read_s16(temp_v0);
        if (temp_v0_2 > 0) {
            do {
                (void)&temp_v0_3;
                temp_v0_3 = stream_read_s16(temp_v0);
                var_s1 = 1;
                if (temp_v0_3 & 0x8000) {
                    var_s1 = stream_read_u8(temp_v0);
                }
                temp_v0_4 = find_streamed_entry_for_model_id(temp_v0_3 & 0x7FFF, arg2, arg3, arg4);
                if (temp_v0_4 == 0) {
                    skip_stream_entries(temp_v0, var_s1);
                    var_v0 = var_s3 + 1;
                } else {
                    allocate_and_load_stream_entries(temp_v0, var_s1, temp_v0_4);
                    sort_stream_entry_table_by_first_id(temp_v0_4);
                    var_v0 = var_s3 + 1;
                }
                var_s3 = var_v0;
            } while (var_v0 < temp_v0_2);
        }
        close_stream(temp_v0);
    }
}

