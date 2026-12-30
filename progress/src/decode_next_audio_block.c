s32 decode_audio_block(s32 *);
s32 decode_audio_imdct(void *, s32 *);
extern u16 D_80028832;
extern s32 gStreamState;
extern u8 D_80051590[];

void *decode_next_audio_block(void) {
    s32 *p = &gStreamState;
    u16 *q;
    void *var_v0;
    if (p[4] == 0) {
        return NULL;
    }
    decode_audio_block(p);
    q = &D_80028832;
    *q = *q + 1;
    if ((u32)(*q & 0xFFFF) >= 6U) {
        *q = 0;
    }
    decode_audio_imdct(D_80051590 + (*q << 9), p);
    var_v0 = D_80051590 + (*q << 9);
    p[4] = p[4] - 1;
    return var_v0;
}
