extern char gTlbPageManager[];
/**
 * Copies the TLB page manager's nine-word counter block (load counts,
 * last fault address, and per-node use extremes, at manager+4) into
 * the caller's buffer. game_main_loop calls it to fill the debug
 * timing display it draws when system flag 0x10 is set.
 */
void copy_tlb_page_manager_stats(TlbPageManagerStats *out)
{
    char *base = gTlbPageManager;
    *out = *(TlbPageManagerStats *)(base + 4);
}
