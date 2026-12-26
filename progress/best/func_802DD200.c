typedef struct {
    s32 status;
    void *queue;
    s32 channel;
    u8 id[32], label[32];
    s32 version, dir_size, inode_table, minode_table, dir_table, inode_start_page;
    u8 banks, activebank;
} Pak;

typedef struct {
    s32 gameCode;
    u16 companyCode, startPage;
    s8 status;
    u8 reserved09;
    s16 dataSum;
    u8 names[20];
} PakDirectory;

typedef struct {
    u8 data[0x208];
} PakCheckScratch;

s32 func_80114D60(void *, s32, u16, u8 *);
s32 func_80115120(void *, s32, u16, u8 *, s32);
s32 func_802DD63C(Pak *, PakCheckScratch *);
typedef union {
    u16 value;
    struct { u8 bank, page; } parts;
} PakInodeUnit;
s32 func_802DD788(Pak *, PakInodeUnit, PakCheckScratch *);
s32 func_802DE788(Pak *);
s32 func_802DE974(Pak *, u8 *, u8, u8);
s32 func_802DECCC(Pak *);
s32 func_802DED94(Pak *);

s32 func_802DD200(Pak *pak) {
    u16 newInode[128];
    u16 oldInode[128];
    PakDirectory entry;
    u16 starts[16];
    PakCheckScratch scratch;
    s32 ret;
    s32 repaired = 0;
    s32 i;
    s32 j;
    s32 start;
    u8 bank;
    u8 lastBank;
    PakInodeUnit page;
    s32 checked;
    s32 bad;
    u16 *slot;
    u16 *dst;
    u16 *src;
    u8 index;

    ret = func_802DECCC(pak);
    if (ret == 2) {
        ret = func_802DE788(pak);
    }
    if (ret != 0) {
        return ret;
    }
    ret = func_802DD63C(pak, &scratch);
    if (ret != 0) {
        return ret;
    }
    for (i = 0; i < pak->dir_size; i++) {
        ret = func_80114D60(pak->queue, pak->channel, pak->dir_table + i, (u8 *)&entry);
        if (ret != 0) {
            return ret;
        }
        if (entry.companyCode != 0) {
            bad = 0;
            if (entry.gameCode != 0) {
                u8 bank_a1;
                checked = 0;
                { u16 x = entry.startPage; if ((x < 5) || (x > 0)) {
page.value = x;  
} else { page.value = x; } }
                lastBank = 0xFF;
                while (page.value >= pak->inode_start_page && (page.value >> 8) < pak->banks &&
                       (u8)page.value != 0 && (s8)page.value >= 0) {
                    bank_a1 = page.value >> 8;
                    if (lastBank != bank_a1) {
                        lastBank = bank_a1;
                        ret = func_802DE974(pak, (u8 *)oldInode, 0, bank_a1);
                        if (ret != 0 && ret != 3) {
                            return ret;
                        }
                    }
                    bad = func_802DD788(pak, page, &scratch) - checked;
                    checked = 1;
                    if (bad != 0) {
                        break;
                    }
                    page.value = oldInode[(u8)page.value];
                }
                if (bad == 0 && page.value == 1) {
                    continue;
                }
            }
        } else if (entry.gameCode == 0) {
            continue;
        }
        entry.companyCode = 0;
        entry.gameCode = 0;
        entry.startPage = 0;
        entry.status = 0;
        entry.dataSum = 0;
        if (pak->activebank != 0) {
            pak->activebank = 0;
            ret = func_802DED94(pak);
            if (ret != 0) {
                return ret;
            }
        }
        ret = func_80115120(pak->queue, pak->channel, pak->dir_table + i, (u8 *)&entry, 0);
        do { repaired++; } while (0);
        if (ret != 0) {
            return ret;
        }
    }
    slot = starts;
    for (i = 0; i < pak->dir_size; slot++, i++) {
        ret = func_80114D60(pak->queue, pak->channel, pak->dir_table + i, (u8 *)&entry);
        if (ret != 0) {
            return ret;
        }
        if (entry.companyCode == 0) {
            *slot = 0;
        } else if (entry.gameCode == 0) {
            *slot = 0;
        } else if (!(entry.startPage < (u16)pak->inode_start_page)) {
            *slot = entry.startPage;
        } else {
            *slot = 0;
        }
    }
    for (bank = 0; bank < pak->banks; bank++) {
        ret = func_802DE974(pak, (u8 *)oldInode, 0, bank);
        if (ret != 0 && ret != 3) {
            return ret;
        }
        start = 1;
        if (bank == 0) {
            start = pak->inode_start_page;
        }
        for (i = 0; i < start; i++) {
            newInode[i] = oldInode[i];
        }
        for (; i < 128; i++) {
            newInode[i] = 3;
        }
        for (i = 0; i < pak->dir_size; i++) {
            if (((u8 *)&starts[i])[0] == bank) {
                do {
                    PakInodeUnit *current = (PakInodeUnit *)&starts[i];
                    if (current->value < (u16)pak->inode_start_page) {
                        break;
                    }
                    index = current->parts.page;
                    current->value = (newInode[index] = oldInode[index]);
                } while (((PakInodeUnit *)&starts[i])->parts.bank == bank);
            }
        }
        ret = func_802DE974(pak, (u8 *)newInode, 1, bank);
        if (ret != 0) {
            return ret;
        }
    }
    if (repaired != 0) {
        pak->status |= 2;
    } else {
        pak->status &= ~2;
    }
    return 0;
}
