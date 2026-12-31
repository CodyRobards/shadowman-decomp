typedef union {
    struct {
        u8 bank;
        u8 page;
    } inode_t;
    u16 ipage;
} InodeUnit;

typedef struct {
    InodeUnit inode_page[128];
} Inode;

typedef struct {
    u32 game_code;
    u16 company_code;
    InodeUnit start_page;
    u8 status;
    s8 reserved;
    u16 data_sum;
    u8 ext_name[4];
    u8 game_name[16];
} Dir;

typedef struct {
    u8 pad[0x100];
    u8 f100;
    u8 bits[0x100];
} Cache;

typedef struct {
    s32 status;
    s32 queue;
    s32 channel;
    u8 pad_C[0x44];
    s32 dir_size;
    u8 pad_54[2];
    u16 inode_table;
    u8 pad_58[2];
    u16 minode_table;
    u8 pad_5C[2];
    u16 dir_table;
    s32 inode_start_page;
    u8 banks;
    u8 activebank;
} Pfs;

s32 __osCheckId(Pfs *);
s32 __osGetId(Pfs *);
s32 pfs_build_inode_cache(Pfs *, Cache *);
s32 osPfsRawRead(s32, s32, s32, u8 *);
s32 osPfsRawWrite(s32, s32, s32, u8 *, s32);
s32 __osPfsRWInode(Pfs *, u8 *, u8, u8);
s32 pfs_count_inode_page_hits(Pfs *, InodeUnit, Cache *);
s32 __osPfsSelectBank(Pfs *);

#define PFS_EOF 1
#define PFS_PAGE_NOT_USED 3

/**
 * Checks every controller-pak directory entry and repairs the pak's inode bookkeeping: it walks each
 * file's page chain to confirm the first page is referenced only by the directory and every later page
 * by exactly one inode entry, clears the entries whose chain is broken or does not end at EOF, then
 * rebuilds each bank's inode table keeping only the pages the surviving chains still reach (marking
 * the rest PFS_PAGE_NOT_USED). Bit 2 of pfs->status is set when it had to clear at least one entry;
 * returns 0 or the first IO error.
 */
s32 osPfsChecker(Pfs *pfs)
{
    int j;
    s32 ret;
    InodeUnit next_page;
    Inode rebuilt_inode;
    Inode bank_inode;
    Dir dir_entry;
    InodeUnit file_next_node[16];
    Cache cache;
    int fixed = 0;
    u8 bank;
    s32 ref_error;
    s32 expected_refs;
    s32 start;

    ret = __osCheckId(pfs);
    if (ret == 2) {
        ret = __osGetId(pfs);
    }
    if (ret != 0) {
        return ret;
    }
    ret = pfs_build_inode_cache(pfs, &cache);
    if (ret != 0) {
        return ret;
    }
    for (j = 0; j < pfs->dir_size; j++) {
        ret = osPfsRawRead(pfs->queue, pfs->channel, (pfs->dir_table + j) & 0xFFFF, (u8 *)&dir_entry);
        if (ret != 0) {
            return ret;
        }
        if (dir_entry.company_code != 0 && dir_entry.game_code != 0) {
            next_page = dir_entry.start_page;
            expected_refs = ref_error = 0;
            bank = 255;
            while (next_page.ipage >= pfs->inode_start_page &&
                   next_page.inode_t.bank < pfs->banks &&
                   next_page.inode_t.page != 0 &&
                   next_page.inode_t.page < 0x80) {
                if (bank != next_page.inode_t.bank) {
                    bank = next_page.inode_t.bank;
                    ret = __osPfsRWInode(pfs, (u8 *)&bank_inode, 0, bank);
                    if (ret != 0 && ret != 3) {
                        return ret;
                    }
                }
                ref_error = pfs_count_inode_page_hits(pfs, next_page, &cache) - expected_refs;
                if (ref_error != 0) {
                    break;
                }
                expected_refs = 1;
                next_page = bank_inode.inode_page[next_page.inode_t.page];
            }
            if (ref_error != 0 || next_page.ipage != PFS_EOF) {
                dir_entry.company_code = 0;
                dir_entry.game_code = 0;
                dir_entry.start_page.ipage = 0;
                dir_entry.status = 0;
                dir_entry.data_sum = 0;
                if (pfs->activebank != 0) {
                    pfs->activebank = 0;
                    ret = __osPfsSelectBank(pfs);
                    if (ret != 0) {
                        return ret;
                    }
                }
                ret = osPfsRawWrite(pfs->queue, pfs->channel, (pfs->dir_table + j) & 0xFFFF, (u8 *)&dir_entry, 0);
                if (ret != 0) {
                    return ret;
                }
                fixed++;
            }
        } else {
            if (dir_entry.company_code != 0 || dir_entry.game_code != 0) {
                dir_entry.company_code = 0;
                dir_entry.game_code = 0;
                dir_entry.start_page.ipage = 0;
                dir_entry.status = 0;
                dir_entry.data_sum = 0;
                if (pfs->activebank != 0) {
                    pfs->activebank = 0;
                    ret = __osPfsSelectBank(pfs);
                    if (ret != 0) {
                        return ret;
                    }
                }
                ret = osPfsRawWrite(pfs->queue, pfs->channel, (pfs->dir_table + j) & 0xFFFF, (u8 *)&dir_entry, 0);
                if (ret != 0) {
                    return ret;
                }
                fixed++;
            }
        }
    }
    for (j = 0; j < pfs->dir_size; j++) {
        ret = osPfsRawRead(pfs->queue, pfs->channel, (pfs->dir_table + j) & 0xFFFF, (u8 *)&dir_entry);
        if (ret != 0) {
            return ret;
        }
        if (dir_entry.company_code != 0 && dir_entry.game_code != 0 &&
            dir_entry.start_page.ipage >= (u16)pfs->inode_start_page) {
            file_next_node[j].ipage = dir_entry.start_page.ipage;
        } else {
            file_next_node[j].ipage = 0;
        }
    }
    for (bank = 0; bank < pfs->banks; bank++) {
        ret = __osPfsRWInode(pfs, (u8 *)&bank_inode, 0, bank);
        if (ret != 0 && ret != 3) {
            return ret;
        }
        start = (bank > 0) ? 1 : pfs->inode_start_page;
        for (j = 0; j < start; j++) {
            rebuilt_inode.inode_page[j].ipage = bank_inode.inode_page[j].ipage;
        }
        for (; j < 128; j++) {
            rebuilt_inode.inode_page[j].ipage = PFS_PAGE_NOT_USED;
        }
        for (j = 0; j < pfs->dir_size; j++) {
            while (file_next_node[j].inode_t.bank == bank &&
                   file_next_node[j].ipage >= (u16)pfs->inode_start_page) {
                u8 page_no = file_next_node[j].inode_t.page;
                file_next_node[j] = rebuilt_inode.inode_page[page_no] = bank_inode.inode_page[page_no];
            }
        }
        ret = __osPfsRWInode(pfs, (u8 *)&rebuilt_inode, 1, bank);
        if (ret != 0) {
            return ret;
        }
    }
    if (fixed != 0) {
        pfs->status |= 2;
    } else {
        pfs->status &= ~2;
    }
    return 0;
}
