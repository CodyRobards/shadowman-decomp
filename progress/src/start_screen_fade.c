s32 func_80104980(s32, s32, s32 *, s32 *);
s32 asset_length(s32 *, s32);
s32 free_texture_heap_slots_for_owner(s32);
s32 alloc_zeroed_memory(s32);
extern s32 gMenuArchive;
extern s32 gEntryUnpackReplyQueue;
extern s32 D_80059848;

void start_screen_fade(s32 arg0, s16 arg1, s8 arg2, s8 arg3, s8 arg4) {
    s8 v;
    if (arg0 < 7U) {
        (*(u8 *)((s8 *)&D_80059848 + 0)) = arg0;
        (*(s8 *)((s8 *)&D_80059848 + 5)) = 4;
        (*(s8 *)((s8 *)&D_80059848 + 6)) = 2;
        (*(u8 *)((s8 *)&D_80059848 + 1)) = arg0;
        (*(s16 *)((s8 *)&D_80059848 + 0xA)) = arg1;
        (*(s16 *)((s8 *)&D_80059848 + 8)) = arg1;
        (*(s8 *)((s8 *)&D_80059848 + 2)) = arg2;
        (*(s8 *)((s8 *)&D_80059848 + 3)) = arg3;
        (*(s8 *)((s8 *)&D_80059848 + 4)) = arg4;
        if ((u32) (arg0 - 4) < 2U) {
            if ((*(s32 *)((s8 *)&D_80059848 + 0xC)) == 0) {
                s32 t = alloc_zeroed_memory(asset_length(&gMenuArchive, 0x3A));
                (*(s32 *)((s8 *)&D_80059848 + 0xC)) = t;
                func_80104980(0x3A, t, &gMenuArchive, &gEntryUnpackReplyQueue);
            }
        } else if ((*(s32 *)((s8 *)&D_80059848 + 0xC)) != 0) {
            free_texture_heap_slots_for_owner((*(s32 *)((s8 *)&D_80059848 + 0xC)));
            (*(s32 *)((s8 *)&D_80059848 + 0xC)) = 0;
        }
    }
}
