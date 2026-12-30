s32 unpack_chunk_checked();
s32 fill_chunk_with_repeated_byte();
u32 read_word(s32);
void dma_copy(s32,s32,s32);
typedef struct {
    s32 unk0;
    u32 unk4;
    u32 unk8;
    s32 unkC;
    s32 unk10;
    s32 *unk14;
    s32 unk18;
    s32 unk1C;
    u8 *unk20;
    u32 unk24;
    s32 unk28;
} Stream44;
u8 stream_read_byte(Stream44 *arg0) {
    s32 temp_s1;
    u32 block;
    u32 offset;
    if (arg0->unk4 >= arg0->unk8) {
        return 0xFF;
    }
    block = arg0->unk4 >> 14;
    if (arg0->unk24 != block) {
        arg0->unk24 = block;
        if (arg0->unk18 == 1) {
            offset = arg0->unk14[0];
            offset += block << 14;
            offset += 8;
            dma_copy(offset, (s32)arg0->unk20, 0x4000);
        } else if (arg0->unk18 == 0) {
            temp_s1 = arg0->unk14[block];
            switch (read_word(temp_s1)) {
            case 0x524E5801:
            case 0x524E4301:
                unpack_chunk_checked(temp_s1, arg0->unk1C, arg0->unk20, arg0->unk28);
                break;
            case 0x46494C4C:
                fill_chunk_with_repeated_byte(temp_s1, arg0->unk20);
                break;
            case 0x524E4302:
            case 0x524E5802:
                break;
            }
        }
    }
    offset = arg0->unk4 & 0x3FFF;
    arg0->unk4++;
    return arg0->unk20[offset];
}

