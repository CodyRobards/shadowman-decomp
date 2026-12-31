/* adapted from similar verified C in __osPfsDeclearPage in FIFA 99 (matched), with its names changed by decompdecomp */
/* identical to __osPfsDeclearPage in CyberTiger (local match library) (matched), with its names changed by decompdecomp */
/* identical to __osPfsDeclearPage in Bust A Move 2 (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_800A3760 in Bust A Move '99 (local match library) (matched), with its names changed by decompdecomp */
/* identical to __osPfsDeclearPage in A Bug's Life (local match library) (matched), with its names changed by decompdecomp */
/* identical to __osPfsDeclearPage in Bottom of the 9th (local match library) (matched), with its names changed by decompdecomp */
/* identical to __osPfsDeclearPage in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_800099D0 in Resident Evil II (local match library) (matched), with its names changed by decompdecomp */
s32 __osPfsWritePage(u8 *, s32, s32, u8);

/**
 * Declares up to pages_to_declare free inode pages in one PFS bank: scans the inode table for
 * entries marked 3, links each declared page to the next page in this bank, and writes the last
 * page out marked 1. Sets start_page_out to the first declared page (or -1 when none is free),
 * pages_declared_out to the count declared, and last_page_out when the bank runs out mid-request.
 * Called by osPfsAllocFile while allocating a file's pages.
 */
s32 __osPfsDeclearPage(u8 *pfs, u16 *inode, s32 pages_to_declare, s32 *start_page_out, u8 bank, s32 *pages_declared_out, s32 *last_page_out) {
    u8 page_data[0x20];
    s32 result;
    s32 scan_start_page;
    s32 page_index;
    s32 previous_page;
    s32 reserved_first_page;
    s32 first_declared_page;

    result = 0;
    scan_start_page = 1;
    if (bank == 0) {
        scan_start_page = *(s32 *)(pfs + 0x60);
    }
    page_index = scan_start_page;
    for (; page_index < 0x80; page_index++) {
        if (inode[page_index] == 3) {
            break;
        }
    }
    if (page_index == 0x80) {
        *start_page_out = -1;
        return result;
    }
    {
        s32 bytes_to_clear = 0x1F;
        u8 *clear_ptr = &page_data[0x1F];
        do {
            *clear_ptr = 0;
            bytes_to_clear--;
            clear_ptr--;
        } while (bytes_to_clear >= 0);
    }
    *pages_declared_out = 1;
    previous_page = page_index;
    first_declared_page = previous_page;
    page_index = previous_page + 1;
    for (; *pages_declared_out < pages_to_declare && page_index < 0x80; page_index++) {

            if (inode[page_index] == 3) {
                u8 *inode_entry_bytes = (u8 *)(inode + previous_page);
                inode_entry_bytes[0] = bank;
                inode_entry_bytes[1] = page_index;
                result = __osPfsWritePage(pfs, previous_page, (s32)page_data, bank & 0xFF);
                if (result != 0) {
                    return result;
                }
                (*pages_declared_out)++;
                previous_page = page_index;
            }
}
    *start_page_out = first_declared_page;
    if (page_index == 0x80 && *pages_declared_out < pages_to_declare) {
        *last_page_out = previous_page;
        return result;
    }
    {
        u16 *last_inode_entry = inode + previous_page;
        *last_inode_entry = 1;
    }
    result = __osPfsWritePage(pfs, previous_page, (s32)page_data, bank);
    *last_page_out = 0;
    return result;
}
