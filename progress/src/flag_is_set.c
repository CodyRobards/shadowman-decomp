extern s32 gFlags[];

s32 flag_is_set(s32 arg0) {
    s32 t = arg0 / 32;
    s32 *p = &gFlags[t];
    return *p & (1 << (arg0 - t * 32));
}

