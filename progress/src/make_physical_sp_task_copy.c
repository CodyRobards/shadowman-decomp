s32 get_dram_physical_address(s32);
u8 *memcpy(u8 *, u8 *, s32);

/* SP task descriptor (0x40 bytes) DMAed by load_sp_task to SP DMEM; same
 * layout as SpTaskLoadCopy in the newer per-file header. Its DRAM pointer
 * words (+0x10, +0x18, +0x20, +0x28, +0x2C, +0x30, +0x38) are made physical
 * below; the words between them are lengths. */
typedef struct {
    s32 type;
    s32 flags;
    void *ucode;
    s32 ucodeSize;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
} SpTaskCopy;
extern SpTaskCopy gSpTaskCopyBuffer;

/**
 * Copies an SP task into the static gSpTaskCopyBuffer (the copy load_sp_task
 * DMAs into SP DMEM) and converts its DRAM pointer words (+0x10, +0x18,
 * +0x20, +0x28, +0x2C, +0x30, +0x38) from KSEG0 to physical addresses with
 * get_dram_physical_address, skipping words that are zero. The in-between
 * words (+0x14, +0x1C, +0x24, +0x34, +0x3C) are lengths, not pointers, so
 * they are copied unchanged. Returns the buffer.
 */
SpTaskCopy *make_physical_sp_task_copy(SpTaskCopy *task) {
    SpTaskCopy *copy = &gSpTaskCopyBuffer;
    SpTaskCopy *ret = copy;

    memcpy((u8 *)ret, (u8 *)task, 0x40);
    if (copy->field10 != 0) copy->field10 = get_dram_physical_address(copy->field10);
    if (copy->field18 != 0) copy->field18 = get_dram_physical_address(copy->field18);
    if (copy->field20 != 0) copy->field20 = get_dram_physical_address(copy->field20);
    if (copy->field28 != 0) copy->field28 = get_dram_physical_address(copy->field28);
    if (copy->field2C != 0) copy->field2C = get_dram_physical_address(copy->field2C);
    if (copy->field30 != 0) copy->field30 = get_dram_physical_address(copy->field30);
    if (copy->field38 != 0) copy->field38 = get_dram_physical_address(copy->field38);
    return ret;
}
