typedef struct {
    s32 status;
    void *queue;
    s32 channel;
    u8 id[32], label[32];
    s32 version, dirSize, inodeTable, mirrorTable, directory, inodeStart;
    u8 banks, activeBank;
} PakFileSystem;

typedef union {
    u16 value;
    struct { u8 bank, page; } parts;
} PakFilePage;

typedef struct {
    s32 gameCode;
    u16 companyCode;
    PakFilePage start;
    u8 status;
    u8 name[23];
} PakFileDirectory;

s32 osPfsRawRead(void *, s32, u16, u8 *);
s32 osPfsRawWrite(void *, s32, u16, u8 *, s32);
s32 __osPfsRWInode(PakFileSystem *, u8 *, u8, u8);
s32 __osCheckId(PakFileSystem *);
s32 __osPfsSelectBank(PakFileSystem *);

/* Follows a file's page chain to the next 32-byte sector group: loads the new
 * bank's inode table when the bank changes, then decodes the next page pointer. */
static inline s32 pakNextPage(PakFileSystem *pak, u8 *lastBank, u16 *inode, PakFilePage *page) {
    s32 ret;
    if (page->parts.bank != *lastBank) {
        *lastBank = page->parts.bank;
        ret = __osPfsRWInode(pak, (u8 *)inode, 0, *lastBank);
        if (ret != 0) {
            return ret;
        }
    }
    page->value = *(u16 *)((u8 *)inode + ((u32)page->parts.page << 1));
    if (page->value < pak->inodeStart || page->parts.bank >= pak->banks ||
        page->parts.page == 0 || (s8)page->parts.page < 0) {
        if (page->value == 1) {
            return 5;
        }
        return 3;
    }
    return 0;
}

/* Reads or writes a run of 32-byte-aligned blocks of a Controller Pak file.
 * Validates the request and the file's directory entry, walks the file's page
 * chain from its first page (loading inode tables and switching pak banks as
 * needed), transfers the blocks with osPfsRawRead/osPfsRawWrite, and after the
 * first write marks the directory entry as used. */
s32 osPfsReadWriteFile(PakFileSystem *pak, s32 file, u8 write, s32 offset, s32 length, u8 *buffer) {
    PakFileDirectory dir;
    u16 inode[128];
    u8 lastBank;
    PakFilePage page;
    s32 block;
    s32 count;
    s32 ret;
    u16 address;

    if (file >= pak->dirSize || file < 0 || length <= 0 || (length & 31) ||
        offset < 0 || (offset & 31) || !(pak->status & 1)) {
        return 5;
    }
    if (__osCheckId(pak) == 2) {
        return 2;
    }
    if (pak->activeBank != 0) {
        pak->activeBank = 0;
        ret = __osPfsSelectBank(pak);
        if (ret != 0) {
            return ret;
        }
    }
    ret = osPfsRawRead(pak->queue, pak->channel, (u16)pak->directory + file, (u8 *)&dir);
    if (ret != 0) {
        return ret;
    }
    if (dir.companyCode == 0 || dir.gameCode == 0) {
        return 5;
    }
    if (dir.start.value < pak->inodeStart || dir.start.parts.bank >= pak->banks ||
        dir.start.parts.page == 0 || (s8)dir.start.parts.page < 0) {
        if (dir.start.value == 1) {
            return 5;
        }
        return 3;
    }
    if (!write && !(dir.status & 2)) {
        return 6;
    }
    lastBank = 0xFF;
    block = offset / 32;
    page = dir.start;
    while (block >= 8) {
        ret = pakNextPage(pak, &lastBank, inode, &page);
        block -= 8;
        if (ret != 0) {
            return ret;
        }
    }
    {
        u8 *data;

        count = length / 32;
        data = buffer;
        while (count > 0) {
            if (block == 8) {
                ret = pakNextPage(pak, &lastBank, inode, &page);
                block = 0;
                if (ret != 0) {
                    return ret;
                }
            }
            if (pak->activeBank != page.parts.bank) {
                pak->activeBank = page.parts.bank;
                ret = __osPfsSelectBank(pak);
                if (ret != 0) {
                    return ret;
                }
            }
            address = page.parts.page * 8 + block;
            if (!write) {
                ret = osPfsRawRead(pak->queue, pak->channel, address, data);
            } else {
                ret = osPfsRawWrite(pak->queue, pak->channel, address, data, 0);
            }
            data += 32;
            if (ret != 0) {
                return ret;
            }
            count--;
            block++;
        }
    }
    if (write == 1 && !(dir.status & 2)) {
        dir.status |= 2;
        pak->activeBank = 0;
        ret = __osPfsSelectBank(pak);
        if (ret != 0) {
            return ret;
        }
        ret = osPfsRawWrite(pak->queue, pak->channel, (u16)pak->directory + file, (u8 *)&dir, 0);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}
