typedef struct {
    u32 game_code;
    u16 company_code;
    u16 start_page;
    u8 status;
    s8 reserved;
    u16 data_sum;
    u8 ext_name[4];
    u8 game_name[16];
} PfsDirE1B0;
typedef struct {
    s32 status;
    s32 queue;
    s32 channel;
    u8 pad0C[0x44];
    s32 dir_size;
    s32 inode_table;
    s32 minode_table;
    s32 dir_table;
} PfsE1B0;
s32 osPfsRawRead();
s32 __osCheckId();
/**
 * Searches the controller pak directory for a file: returns 2 immediately when __osCheckId(pfs)
 * reports 2, otherwise reads each of the pfs->dir_size directory entries with osPfsRawRead
 * (propagating any read error) and matches on company code and game code, plus the 16-byte game name
 * and 4-byte ext name when those pointers are non-null. On a match it stores the entry index in
 * *file_no and returns 0; if no entry matches it stores -1 in *file_no and returns 5.
 */
s32 __osPfsFindFile(PfsE1B0 *pfs, u16 company_code, u32 game_code, u8 *game_name, u8 *ext_name, s32 *file_no)
{
    PfsDirE1B0 dir;
    s32 i;
    s32 entryIndex;
    s32 ret;
    s32 err;

    if (__osCheckId(pfs) == 2) {
        return 2;
    }
    for (entryIndex = 0; entryIndex < pfs->dir_size; entryIndex++) {
        ret = osPfsRawRead(pfs->queue, pfs->channel, (u16)(pfs->dir_table + entryIndex), (u8 *)&dir);
        if (ret != 0) {
            return ret;
        }
        if (dir.company_code == company_code && dir.game_code == game_code) {
            err = 0;
            if (game_name != 0) {
                for (i = 0; i < 16; i++) {
                    if (dir.game_name[i] != game_name[i]) {
                        err = 1;
                        break;
                    }
                }
            }
            if (ext_name != 0 && !err) {
                for (i = 0; i < 4; i++) {
                    if (dir.ext_name[i] != ext_name[i]) {
                        err = 1;
                        break;
                    }
                }
            }
            if (!err) {
                *file_no = entryIndex;
                return ret;
            }
        }
    }
    *file_no = -1;
    return 5;
}

