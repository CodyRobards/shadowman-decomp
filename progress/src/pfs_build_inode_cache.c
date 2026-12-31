typedef struct {
    u8 pad00[0x60];
    s32 inodeStartPage;
    u8 banks;
} PfsInodeCacheCard;

typedef struct {
    u16 inodePage[128];
    u8 cachedBank;
    u8 bankPageMap[0x100];
} PfsInodeCache;

s32 __osPfsRWInode(PfsInodeCacheCard *, u8 *, u8, u8);

/**
 * Build the inode cache's bank/page usage map. Clears the map and marks
 * no bank cached (cachedBank = 0xFF), then for each bank reads its inode
 * table and, for every entry pointing at a page in a different bank,
 * sets bit (bank & 7) in map[(page >> 2) + ((targetBank & 7) << 5)].
 * pfs_count_inode_page_hits uses this map to find banks that may hold a page.
 * Returns 0, or the first card error other than 3 (inode checksum failed
 * on both the primary and backup copies, which the caller tolerates).
 */
s32 pfs_build_inode_cache(PfsInodeCacheCard *pfs, PfsInodeCache *cache) {
    u16 inodeTable[128];
    s32 index;
    s32 status;
    s32 firstPage;
    u8 bank;

    index = 0xFF;
    {
        u8 *mapPtr = (u8 *)cache + index;
        do {
            mapPtr[0x101] = 0;
            index--;
            mapPtr--;
        } while (index >= 0);
    }
    cache->cachedBank = 0xFF;

    for (bank = 0; bank < pfs->banks; bank++) {
        firstPage = 1;
        if (bank == 0) {
            firstPage = pfs->inodeStartPage;
        }
        status = __osPfsRWInode(pfs, (u8 *)inodeTable, 0, bank);
        if (status != 0 && status != 3) {
            return status;
        }
        for (index = firstPage; index < 0x80; index++) {
            u16 inodeEntry = inodeTable[index];
            s32 bankIndex = bank;
            if (inodeEntry >= pfs->inodeStartPage && (inodeEntry >> 8) != bankIndex) {
                cache->bankPageMap[((inodeEntry & 0xFF) >> 2) + (((inodeEntry >> 8) & 7) << 5)] |= 1 << (bankIndex & 7);
            }
        }
    }
    return 0;
}
