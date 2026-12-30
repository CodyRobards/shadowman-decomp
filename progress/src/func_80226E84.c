u8 stream_read_byte(s32);

s8 *func_80226E84(s8 *arg0, s32 arg1, s32 arg2) {
    u8 c;

    for (arg1--; arg1 != -1; arg1--) {
        c = stream_read_byte(arg2);
        *arg0++ = c;
        if (c == 10) {
            arg0[-1] = 0;
            break;
        }
        if (c == 0xFF) {
            arg0[-1] = 0;
            return NULL;
        }
    }
    *arg0 = 0;
    return arg0;
}

