extern s8 D_A0000000;
void *make_physical_sp_task_copy();
s32 sp_dma_busy(s32);
s32 sp_dma_transfer(s32, s32, void *, s32);
s32 sp_try_set_pc(s32);
s32 sp_write_status(s32);
s32 invalidate_cache_range(void *, s32);

void load_sp_task(void *arg0) {
    void *temp_v0;

    temp_v0 = make_physical_sp_task_copy();
    if (*(s32 *)((s8 *)temp_v0 + 4) & 1) {
        *(s32 *)((s8 *)temp_v0 + 0x18) = *(s32 *)((s8 *)temp_v0 + 0x38);
        *(s32 *)((s8 *)temp_v0 + 0x1C) = *(s32 *)((s8 *)temp_v0 + 0x3C);
        *(s32 *)((s8 *)arg0 + 4) &= ~1;
        if (*(s32 *)((s8 *)temp_v0 + 4) & 4) {
            *(s32 *)((s8 *)temp_v0 + 0x10) = *(volatile u32 *)((*(u32 *)((s8 *)arg0 + 0x38) + 0xBFC) | 0xA0000000);
        }
    }
    invalidate_cache_range(temp_v0, 0x40);
    sp_write_status(0x2B00);
    while (sp_try_set_pc(0x04001000) == -1) { }
    while (sp_dma_transfer(1, 0x04000FC0, temp_v0, 0x40) == -1) { }
    while (((s32 (*)(void))sp_dma_busy)() != 0) { }
    while (sp_dma_transfer(1, 0x04001000, *(void **)((s8 *)temp_v0 + 8), *(s32 *)((s8 *)temp_v0 + 0xC)) == -1) { }
}
