extern vs32 gSpPcRegister;

/**
 * Tries to set the RSP program counter: if the SP status register at
 * 0xA4040010 does not have bit 0 (halted) set, the RSP is still running
 * so this returns -1 and the caller retries. Once halted, writes the
 * entry address to the SP PC register (gSpPcRegister) and returns 0.
 * load_sp_task spins on this with the ucode entry address 0x04001000
 * (in RSP DMEM) after loading a task.
 */
s32 sp_try_set_pc(s32 entryAddress) {
    if (!(*(vs32 *)0xA4040010 & 1)) {
        return -1;
    }
    gSpPcRegister = entryAddress;
    return 0;
}
