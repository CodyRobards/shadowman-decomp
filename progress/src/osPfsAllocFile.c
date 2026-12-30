typedef union { struct { u8 bank; u8 page; } inode_t; u16 ipage; } __OSInodeUnit;
typedef struct { __OSInodeUnit inode_page[128]; } __OSInode;
typedef struct { u32 game_code; u16 company_code; __OSInodeUnit start_page; u8 status; s8 reserved; u16 data_sum; u8 ext_name[4]; u8 game_name[16]; } __OSDir;
typedef struct { s32 status; void *queue; s32 channel; u8 id[32]; u8 label[32]; s32 version; s32 dir_size; s32 inode_table; s32 minode_table; s32 dir_table; s32 inode_start_page; u8 banks; u8 activebank; } OSPfs;
s32 __osCheckId(OSPfs *);
s32 __osPfsFindFile(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
s32 __osPfsCountFreeBytes(OSPfs *, s32 *);
s32 __osPfsRWInode(OSPfs *, __OSInode *, u8, u8);
s32 __osPfsDeclearPage(OSPfs *, __OSInode *, s32, s32 *, u8, s32 *, s32 *);
s32 osPfsRawWrite(void *, s32, u16, u8 *, s32);
/**
 * Validates the PFS, checks the file does not already exist and enough free space remains, then
 * allocates inode pages across banks for the requested file size, links the chunk in the previous
 * bank's inode table, and writes the new directory entry. Returns 0 on success or a PFS error code (5
 * invalid, 7 not enough free space, 8 no empty directory slot, 9 file exists, 3 could not allocate all
 * pages).
 */
s32 osPfsAllocFile(OSPfs *pfs, u16 company_code, u32 game_code, u8 *game_name, u8 *ext_name, s32 file_size_in_bytes, s32 *file_no) {
    __OSInode inode;
    __OSInode backup_inode;
    __OSDir dir;
    s32 free_bytes;
    s32 start_page;
    s32 pages_declared;
    s32 last_page;
    s32 previous_bank_last_page = 0;
    s32 have_previous_chunk = 0;
    u8 old_bank = 0;
    s32 ret;
    s32 file_size_in_pages;
    s32 i;
    u8 bank;
    __OSInodeUnit first_chunk_start;

    if (company_code == 0 || game_code == 0) {
        goto invalid;
    }
    file_size_in_pages = (file_size_in_bytes + 255) / 256;
    if (!(pfs->status & 1)) {
        goto invalid;
    }
    if (__osCheckId(pfs) == 2) {
        return 2;
    }
    ret = __osPfsFindFile(pfs, company_code, game_code, game_name, ext_name, file_no);
    if (ret != 0 && ret != 5) {
        return ret;
    }
    if (*file_no != -1) {
        return 9;
    }
    __osPfsCountFreeBytes(pfs, &free_bytes);
    if (file_size_in_bytes > free_bytes) {
        return 7;
    }
    if (file_size_in_pages == 0) {
        goto invalid;
    }
    ret = __osPfsFindFile(pfs, 0, 0, NULL, NULL, file_no);
    if (ret != 0 && ret != 5) {
        return ret;
    }
    if (*file_no == -1) {
        return 8;
    }
    for (bank = 0; bank < pfs->banks; bank++) {
        if ((ret = __osPfsRWInode(pfs, &inode, 0, bank)) != 0) {
            return ret;
        }
        if ((ret = __osPfsDeclearPage(pfs, &inode, file_size_in_pages, &start_page, bank, &pages_declared, &last_page)) != 0) {
            return ret;
        }
        if (start_page != -1) {
            if (have_previous_chunk == 0) {
                first_chunk_start.inode_t.page = start_page;
                first_chunk_start.inode_t.bank = bank;
            } else {
                backup_inode.inode_page[previous_bank_last_page].inode_t.bank = bank;
                backup_inode.inode_page[previous_bank_last_page].inode_t.page = start_page;
                if ((ret = __osPfsRWInode(pfs, &backup_inode, 1, old_bank)) != 0) {
                    return ret;
                }
            }
            for (i = 0; i < 128; i++) {
                backup_inode.inode_page[i].ipage = inode.inode_page[i].ipage;
            }
            previous_bank_last_page = last_page;
            old_bank = bank;
            have_previous_chunk++;
            if (file_size_in_pages > pages_declared) {
                file_size_in_pages -= pages_declared;
            } else {
                file_size_in_pages = 0;
                break;
            }
        }
    }
    if (file_size_in_pages > 0 || start_page == -1) {
        return 3;
    }
    backup_inode.inode_page[previous_bank_last_page].inode_t.bank = bank;
    backup_inode.inode_page[previous_bank_last_page].inode_t.page = start_page;
    if ((ret = __osPfsRWInode(pfs, &backup_inode, 1, old_bank)) != 0) {
        return ret;
    }
    dir.start_page = first_chunk_start;
    dir.company_code = company_code;
    dir.game_code = game_code;
    dir.data_sum = 0;
    for (i = 0; i < 16; i++) {
        dir.game_name[i] = *game_name++;
    }
    for (i = 0; i < 4; i++) {
        dir.ext_name[i] = *ext_name++;
    }
    if ((ret = osPfsRawWrite(pfs->queue, pfs->channel, pfs->dir_table + *file_no, (u8 *) &dir, 0)) != 0) {
        return ret;
    }
    return 0;
invalid:
    return 5;
}
