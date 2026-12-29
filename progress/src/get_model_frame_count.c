extern char gModelTable[];

s32 get_model_frame_count(s32 arg0) {
    char *p = gModelTable;
    return *(s32 *)(p + (arg0 * 0x10) + 4);
}

