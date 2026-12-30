s32 stream_read_color24(s32);
extern s32 gLevelStream;

void func_802D170C(s32 *arg0, s32 arg1) {
    do {
        arg1 -= 1;
        arg0[1] = stream_read_color24(gLevelStream);
        arg0 += 2;
    } while (arg1 != 0);
}

