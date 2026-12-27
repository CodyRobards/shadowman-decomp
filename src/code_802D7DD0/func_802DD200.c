#include "common.h"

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

s32 func_802DECCC(Pfs *);
s32 func_802DE788(Pfs *);
s32 func_802DD63C(Pfs *, Cache *);
s32 func_80114D60(s32, s32, s32, u8 *);
s32 func_80115120(s32, s32, s32, u8 *, s32);
s32 func_802DE974(Pfs *, u8 *, u8, u8);
s32 func_802DD788(Pfs *, InodeUnit, Cache *);
s32 func_802DED94(Pfs *);

#define PFS_EOF 1
#define PFS_PAGE_NOT_USED 3

s32 func_802DD200(Pfs *pfs)
{
    int j;
    s32 ret;
    InodeUnit next_page;
    Inode checked_inode;
    Inode tmp_inode;
    Dir tmp_dir;
    InodeUnit file_next_node[16];
    Cache cache;
    int fixed = 0;
    u8 bank;
    s32 cc;
    s32 cl;
    s32 offset;

    ret = func_802DECCC(pfs);
    if (ret == 2) {
        ret = func_802DE788(pfs);
    }
    if (ret != 0) {
        return ret;
    }
    ret = func_802DD63C(pfs, &cache);
    if (ret != 0) {
        return ret;
    }
    for (j = 0; j < pfs->dir_size; j++) {
        ret = func_80114D60(pfs->queue, pfs->channel, (pfs->dir_table + j) & 0xFFFF, (u8 *)&tmp_dir);
        if (ret != 0) {
            return ret;
        }
        if (tmp_dir.company_code != 0 && tmp_dir.game_code != 0) {
            next_page = tmp_dir.start_page;
            cl = cc = 0;
            bank = 255;
            while (next_page.ipage >= pfs->inode_start_page &&
                   next_page.inode_t.bank < pfs->banks &&
                   next_page.inode_t.page != 0 &&
                   next_page.inode_t.page < 0x80) {
                if (bank != next_page.inode_t.bank) {
                    bank = next_page.inode_t.bank;
                    ret = func_802DE974(pfs, (u8 *)&tmp_inode, 0, bank);
                    if (ret != 0 && ret != 3) {
                        return ret;
                    }
                }
                cc = func_802DD788(pfs, next_page, &cache) - cl;
                if (cc != 0) {
                    break;
                }
                cl = 1;
                next_page = tmp_inode.inode_page[next_page.inode_t.page];
            }
            if (cc != 0 || next_page.ipage != PFS_EOF) {
                tmp_dir.company_code = 0;
                tmp_dir.game_code = 0;
                tmp_dir.start_page.ipage = 0;
                tmp_dir.status = 0;
                tmp_dir.data_sum = 0;
                if (pfs->activebank != 0) {
                    pfs->activebank = 0;
                    ret = func_802DED94(pfs);
                    if (ret != 0) {
                        return ret;
                    }
                }
                ret = func_80115120(pfs->queue, pfs->channel, (pfs->dir_table + j) & 0xFFFF, (u8 *)&tmp_dir, 0);
                if (ret != 0) {
                    return ret;
                }
                fixed++;
            }
        } else {
            if (tmp_dir.company_code != 0 || tmp_dir.game_code != 0) {
                tmp_dir.company_code = 0;
                tmp_dir.game_code = 0;
                tmp_dir.start_page.ipage = 0;
                tmp_dir.status = 0;
                tmp_dir.data_sum = 0;
                if (pfs->activebank != 0) {
                    pfs->activebank = 0;
                    ret = func_802DED94(pfs);
                    if (ret != 0) {
                        return ret;
                    }
                }
                ret = func_80115120(pfs->queue, pfs->channel, (pfs->dir_table + j) & 0xFFFF, (u8 *)&tmp_dir, 0);
                if (ret != 0) {
                    return ret;
                }
                fixed++;
            }
        }
    }
    for (j = 0; j < pfs->dir_size; j++) {
        ret = func_80114D60(pfs->queue, pfs->channel, (pfs->dir_table + j) & 0xFFFF, (u8 *)&tmp_dir);
        if (ret != 0) {
            return ret;
        }
        if (tmp_dir.company_code != 0 && tmp_dir.game_code != 0 &&
            tmp_dir.start_page.ipage >= (u16)pfs->inode_start_page) {
            file_next_node[j].ipage = tmp_dir.start_page.ipage;
        } else {
            file_next_node[j].ipage = 0;
        }
    }
    for (bank = 0; bank < pfs->banks; bank++) {
        ret = func_802DE974(pfs, (u8 *)&tmp_inode, 0, bank);
        if (ret != 0 && ret != 3) {
            return ret;
        }
        offset = (bank > 0) ? 1 : pfs->inode_start_page;
        for (j = 0; j < offset; j++) {
            checked_inode.inode_page[j].ipage = tmp_inode.inode_page[j].ipage;
        }
        for (; j < 128; j++) {
            checked_inode.inode_page[j].ipage = PFS_PAGE_NOT_USED;
        }
        for (j = 0; j < pfs->dir_size; j++) {
            while (file_next_node[j].inode_t.bank == bank &&
                   file_next_node[j].ipage >= (u16)pfs->inode_start_page) {
                u8 pp = file_next_node[j].inode_t.page;
                file_next_node[j] = checked_inode.inode_page[pp] = tmp_inode.inode_page[pp];
            }
        }
        ret = func_802DE974(pfs, (u8 *)&checked_inode, 1, bank);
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
