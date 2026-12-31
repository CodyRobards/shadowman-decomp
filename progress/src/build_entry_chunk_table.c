s32 alloc_zeroed_block(s32, s32, s32);
s32 read_word(s32);
extern s32 *gSharedChunkTable;

typedef struct {
    u8 pad[0xC];
    s32 flags;
    s32 unk10;
    s32 *table;
    s32 count;
} EntryChunkInfo;

#define CHUNK_TAG_RAW  0x52415721 /* 'RAW!' single unchunked blob */
#define CHUNK_TAG_RNC1 0x524E4301 /* 'RNC\x01' */
#define CHUNK_TAG_RNC2 0x524E4302 /* 'RNC\x02' */
#define CHUNK_TAG_RNX1 0x524E5801 /* 'RNX\x01' */
#define CHUNK_TAG_RNX2 0x524E5802 /* 'RNX\x02' */
#define CHUNK_TAG_FILL 0x46494C4C /* 'FILL' */
#define CHUNK_TAG_END  0x454E4421 /* 'END!' end of chunk list */

/**
 * Indexes an archive entry (12-byte records at *archive + entryIndex*0xC give offset/size) and walks
 * its chunk headers, collecting each chunk start into outInfo's table until the 'END!' tag. A 'RAW!'
 * first tag means a single unchunked blob; 'RNCx'/'RNXx' chunks advance by their aligned size word and
 * 'FILL' chunks by 8 bytes. Entries flagged bit 2 own a freshly allocated table sized for the entry,
 * otherwise the shared gSharedChunkTable buffer is reused.
 */
void build_entry_chunk_table(s32 *archive, s32 entryIndex, EntryChunkInfo *outInfo) {
    s32 chunkPos;
    s32 entrySize;
    u32 chunkTag;
    s32 chunkIndex;

    chunkPos = read_word(*archive + entryIndex * 0xC) + *archive;
    entrySize = read_word(*archive + entryIndex * 0xC + 4);
    if (read_word(chunkPos) == CHUNK_TAG_RAW) {
        outInfo->table = 0;
        outInfo->count = 1;
        if (outInfo->flags & 2) {
            outInfo->table = (s32 *)alloc_zeroed_block(4, 3, 0);
        } else {
            outInfo->table = gSharedChunkTable;
        }
        outInfo->table[0] = chunkPos;
        return;
    }
    chunkIndex = (u32)(entrySize + 0x4000) >> 14;
    if (outInfo->flags & 2) {
        outInfo->table = (s32 *)alloc_zeroed_block(chunkIndex * 4, 3, 0);
    } else {
        outInfo->table = gSharedChunkTable;
    }
    chunkIndex = 0;
    do {
        chunkTag = read_word(chunkPos);
        switch (chunkTag) {
        case CHUNK_TAG_RNC1:
        case CHUNK_TAG_RNC2:
        case CHUNK_TAG_RNX1:
        case CHUNK_TAG_RNX2:
            outInfo->table[chunkIndex++] = chunkPos;
            chunkPos += ((u32)(read_word(chunkPos + 8) + 0x19) >> 3) * 8;
            break;
        case CHUNK_TAG_FILL:
            outInfo->table[chunkIndex++] = chunkPos;
            chunkPos += 8;
            break;
        case CHUNK_TAG_END:
            break;
        }
    } while (chunkTag != CHUNK_TAG_END);
}
