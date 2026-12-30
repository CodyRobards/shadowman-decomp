s32 unpack_chunk_checked(s32, s32, s32, s32);
s32 fill_chunk_with_repeated_byte(s32, s32);
u32 read_word(s32);
s32 dma_copy(s32, s32, u32);
extern s32 gCompressedChunkBuffer;
extern s32 gUnpackStateBuffer;

void unpack_entry_chunks(s32 arg0, s32 arg1) {
    u32 v0;
    u32 n;

    do {
        v0 = read_word(arg0);
        switch (v0) {
        case 0x524E4301:
        case 0x524E5801:
            arg0 = unpack_chunk_checked(arg0, gCompressedChunkBuffer, arg1, gUnpackStateBuffer);
            arg1 += 0x4000;
            break;
        case 0x46494C4C:
            fill_chunk_with_repeated_byte(arg0, arg1);
            arg0 += 8;
            arg1 += 0x4000;
            break;
        case 0x52415721:
            n = read_word(arg0 + 4);
            arg0 += 8;
            while (n & 3) n++;
            dma_copy(arg0, arg1, n);
            arg0 += n;
            break;
        case 0x454E4421:
            return;
        }
    } while (v0 != 0x454E4421);
}

