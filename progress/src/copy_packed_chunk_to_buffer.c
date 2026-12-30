s32 copy_memory_bytes(s32, s32, s32);
s32 read_word(s32);
s32 dma_copy(s32, s32, s32);

s32 copy_packed_chunk_to_buffer(s32 arg0, s32 arg1) {
    s32 var_s0;

    var_s0 = read_word(arg0 + 8) + 0x12;
    if (var_s0 & 7) {
        do {
            var_s0 += 1;
        } while (var_s0 & 7);
    }
    if (arg0 >= 0) {
        copy_memory_bytes(arg0, arg1, var_s0);
    } else {
        dma_copy(arg0, arg1, var_s0);
    }
    return var_s0;
}
