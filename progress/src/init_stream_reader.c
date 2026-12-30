extern s32 D_8001E430;
extern s32 gCompressedChunkBuffer;
extern s32 D_8004ADDC;
extern s32 gUnpackStateBuffer;
s32 read_word(s32);
s32 build_entry_chunk_table(s32 *, s32, void *);

s32 init_stream_reader(s32 *arg0, s32 arg1) {
    s32 *p = &D_8001E430;
    p[2] = read_word(*arg0 + arg1 * 0xC + 4);
    p[3] = 1;
    p[7] = gCompressedChunkBuffer;
    p[8] = D_8004ADDC;
    p[10] = gUnpackStateBuffer;
    p[1] = 0;
    p[9] = -1;
    p[6] = 0;
    build_entry_chunk_table(arg0, arg1, p);
    return (s32)p;
}
