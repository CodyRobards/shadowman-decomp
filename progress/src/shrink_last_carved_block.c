extern void *gCarvedFromBlock;
extern void *gLastCarvedBlock;

void shrink_last_carved_block(s32 arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_t1;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v0_2;

    temp_a1 = (arg1 + 7) & -8;
    temp_t1 = *((s32 *)(((char *)gLastCarvedBlock) + 8));
    if (temp_t1 == arg0) {
        temp_v1 = *((s32 *)(((char *)gLastCarvedBlock) + 0xC)) & 0xFFFFFF;
        temp_a0 = *((s32 *)(((char *)gCarvedFromBlock) + 8));
        if (temp_a0 == temp_t1 + temp_v1) {
            temp_a1 = temp_v1 - temp_a1;
            *((s32 *)(((char *)gCarvedFromBlock) + 8)) = temp_a0 - temp_a1;
            temp_v0 = *((s32 *)(((char *)gCarvedFromBlock) + 0xC));
            *((s32 *)(((char *)gCarvedFromBlock) + 0xC)) = (temp_v0 & 0xFF000000) | (((temp_v0 & 0xFFFFFF) + temp_a1) & 0xFFFFFF);
            temp_v0_2 = *((s32 *)(((char *)gLastCarvedBlock) + 0xC));
            *((s32 *)(((char *)gLastCarvedBlock) + 0xC)) = (temp_v0_2 & 0xFF000000) | (((temp_v0_2 & 0xFFFFFF) - temp_a1) & 0xFFFFFF);
        }
    }
}

