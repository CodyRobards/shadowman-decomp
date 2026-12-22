#include "decompdecomp_sync_2cb3da9f6ba637687bdf.h"
#line 1 "func.c"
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

s32 func_80114D60(void *, s32, u16, u8 *);
s32 func_80115120(void *, s32, u16, u8 *, s32);
s32 func_802DE974(PakFileSystem *, u8 *, u8, u8);
s32 func_802DECCC(PakFileSystem *);
s32 func_802DED94(PakFileSystem *);

static inline s32 pakNextPage(PakFileSystem *pak, u8 *lastBank, u16 *inode, PakFilePage *page) {
    s32 ret;
    if (page->parts.bank != *lastBank) {
        *lastBank = page->parts.bank;
        ret = func_802DE974(pak, (u8 *)inode, 0, *lastBank);
        if (ret != 0) {
            return ret;
        }
    }
    page->value = *(u16 *)((u32)inode + ((u32)page->parts.page << 1));
    if (page->value < pak->inodeStart || page->parts.bank >= pak->banks ||
        page->parts.page == 0 || (s8)page->parts.page < 0) {
        if (page->value == 1) {
            return 5;
        }
        return 3;
    }
    return 0;
}

s32 func_802DDBC0(PakFileSystem *pak, s32 file, u8 write, s32 offset, s32 length, u8 *buffer) {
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
    if (func_802DECCC(pak) == 2) {
        return 2;
    }
    if (pak->activeBank != 0) {
        pak->activeBank = 0;
        ret = func_802DED94(pak);
        if (ret != 0) {
            return ret;
        }
    }
    ret = func_80114D60(pak->queue, pak->channel, (u16)pak->directory + file, (u8 *)&dir);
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
                ret = func_802DED94(pak);
                if (ret != 0) {
                    return ret;
                }
            }
            address = page.parts.page * 8 + block;
            if (!write) {
                ret = func_80114D60(pak->queue, pak->channel, address, data);
            } else {
                ret = func_80115120(pak->queue, pak->channel, address, data, 0);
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
        ret = func_802DED94(pak);
        if (ret != 0) {
            return ret;
        }
        ret = func_80115120(pak->queue, pak->channel, (u16)pak->directory + file, (u8 *)&dir, 0);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

