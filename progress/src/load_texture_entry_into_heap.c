s32 asset_length(s32, s16);
s32 allocate_texture_heap_block(s32, u16);
void func_80104980(s16, s32, s32, void *);
void rebase_texture_pointers(s32, s32);
void update_texture_table_pointers(void *, s32);
extern s32 gEntryUnpackReplyQueue;
extern s32 gFrameCounter;
extern s32 gTextureHeapFailedAllocSize;

void load_texture_entry_into_heap(u8 *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 g;
    u16 flags;

    if (!(*(u16 *)(arg0 + 6) & 2)) {
        temp_v0 = asset_length(*(s32 *)(arg0 + 0), *(s16 *)(arg0 + 4));
        temp_v0_2 = allocate_texture_heap_block(temp_v0, *(u16 *)(arg0 + 0x18));
        if (temp_v0_2 == 0) {
            gTextureHeapFailedAllocSize = temp_v0;
            return;
        }
        func_80104980(*(s16 *)(arg0 + 4), temp_v0_2, *(s32 *)(arg0 + 0), &gEntryUnpackReplyQueue);
        rebase_texture_pointers(0, temp_v0_2);
        g = gFrameCounter;
        flags = *(u16 *)(arg0 + 6);
        *(u16 *)(arg0 + 6) = flags | 2;
        *(s32 *)(arg0 + 0x1C) = g;
        update_texture_table_pointers(arg0, temp_v0_2);
    }
}

