s32 allocZeroedBlock(s32, s32, s32);
s32 read_word(s32);
extern s32 *gSharedChunkTable;

typedef struct {
    u8 pad[0xC];
    s32 flags;
    s32 unk10;
    s32 *table;
    s32 count;
} Obj80105074;

void build_entry_chunk_table(s32 *arg0, s32 arg1, Obj80105074 *arg2) {
    s32 pos;
    s32 size;
    u32 tag;
    s32 i;

    pos = read_word(*arg0 + arg1 * 0xC) + *arg0;
    size = read_word(*arg0 + arg1 * 0xC + 4);
    if (read_word(pos) == 0x52415721) {
        arg2->table = 0;
        arg2->count = 1;
        if (arg2->flags & 2) {
            arg2->table = (s32 *)allocZeroedBlock(4, 3, 0);
        } else {
            arg2->table = gSharedChunkTable;
        }
        arg2->table[0] = pos;
        return;
    }
    i = (u32)(size + 0x4000) >> 14;
    if (arg2->flags & 2) {
        arg2->table = (s32 *)allocZeroedBlock(i * 4, 3, 0);
    } else {
        arg2->table = gSharedChunkTable;
    }
    i = 0;
    do {
        tag = read_word(pos);
        switch (tag) {
        case 0x524E4301:
        case 0x524E4302:
        case 0x524E5801:
        case 0x524E5802:
            arg2->table[i++] = pos;
            pos += ((u32)(read_word(pos + 8) + 0x19) >> 3) * 8;
            break;
        case 0x46494C4C:
            arg2->table[i++] = pos;
            pos += 8;
            break;
        case 0x454E4421:
            break;
        }
    } while (tag != 0x454E4421);
}

