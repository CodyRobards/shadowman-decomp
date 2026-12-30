s32 __osPfsRWInode(void *, u16 (*)[], s32, s32);
s32 __osCheckId();
/**
 * Counts free space on a Controller Pak. Returns 5 if the PfsCard status bit 0 is clear and 2 if
 * __osCheckId reports an id mismatch; otherwise it reads each inode-table bank (the bank byte count is
 * at pfs+0x64) with __osPfsRWInode, counts entries equal to 3 (free inodes) starting at the bank-0
 * start word at pfs+0x60 for bank 0 and at entry 1 for later banks, stores the count shifted left 8
 * (256 bytes per free inode) through freeBytesOut, and returns 0 or the first inode-read error.
 */
s32 __osPfsCountFreeBytes(void *pfs, s32 *freeBytesOut) {
    u16 inodeTable[128];
    s32 freeInodeCount = 0;
    s32 bank;
    s32 status;
    if (!(*(s32 *)pfs & 1)) return 5;
    if (__osCheckId(pfs) == 2) return 2;
    bank = 0;
    if ((u32)freeInodeCount < *(u8 *)((u8 *)pfs + 0x64)) {
        do {
            status = __osPfsRWInode(pfs, (u16 (*)[])inodeTable, 0, bank & 0xFF);
            if (status != 0) return status;
            {
                s32 startIndex = (bank & 0xFF) == 0 ? *(s32 *)((u8 *)pfs + 0x60) : 1;
                s32 entryIndex = startIndex;
                while (entryIndex < 0x80) {
                    if (inodeTable[entryIndex] == 3) freeInodeCount++;
                    entryIndex++;
                }
            }
            bank++;
        } while ((u8)bank < *(u8 *)((u8 *)pfs + 0x64));
    }
    *freeBytesOut = freeInodeCount << 8;
    return 0;
}

