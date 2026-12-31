s32 get_dram_physical_address(void *a);

/**
 * Emits the three Acmds that run the delay section's low-pass filter (lp) over the DMEM buffer buff
 * for count samples: a set-buffer command for count<<1 bytes at buff, a command referencing the DRAM
 * data at lp+8, and a filter command (opcode 0x0E) packed from lp's fields, with the DRAM address of
 * the buffer at lp+0x28. Clears the word at lp+0x2C and returns the next free Acmd slot (pkt + 6
 * words).
 */
void *fx_filter_buffer(void *lp, s32 buff, s32 count, void *pkt)
{
    s32 *acmd;
    u16 buff16;
    s32 secondWord;
    void *nextAcmd;

    buff16 = buff;
    acmd = pkt;
    acmd[0] = buff16 | 0x08000000;
    secondWord = (buff16 << 0x10) | ((count << 1) & 0xFFFF);
    acmd[1] = secondWord;
    acmd[2] = 0x0B000020;
    acmd[3] = get_dram_physical_address((char *) lp + 8);
    nextAcmd = acmd + 6;
    acmd[4] = (((*((u8 *) lp + 0x2F)) << 0x10) | 0x0E000000) | *((u16 *) ((char *) lp + 2));
    acmd[5] = get_dram_physical_address(*((void **) ((char *) lp + 0x28)));
    *((s32 *) ((char *) lp + 0x2C)) = 0;
    return nextAcmd;
}

