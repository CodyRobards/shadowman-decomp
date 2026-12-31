/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 build_extra_object_id_table();                                /* extern */
s32 initialize_list_heads();                            /* extern */
s32 get_sound_group_list_heads();                                /* extern */
extern s32 D_8002D490;
extern s32 D_8002D494;
extern s32 D_8002D498;
extern s32 gDefaultListHead;
extern s32 gCollisionBoxListHead;
extern s32 D_80030C50;
extern s32 gExtraObjectListIds;
extern s32 gObjectListHeads;
extern s32 gTeamListHeads;

/**
 * Level-load reset of the object-list globals (called from load_level, result dropped): clears every
 * list-head word, recreates the heads with initialize_list_heads, then builds the extra object id
 * table. Returns 1 only if that table was built and the object list heads exist, else 0.
 */
s32 initialize_all_object_lists(void) {
    s32 success;

    D_80030C50 = 0;
    gExtraObjectListIds = 0;
    gObjectListHeads = 0;
    gTeamListHeads = 0;
    D_8002D490 = 0;
    D_8002D494 = 0;
    D_8002D498 = 0;
    gDefaultListHead = 0;
    gCollisionBoxListHead = 0;
    success = 0;
    initialize_list_heads();
    if (build_extra_object_id_table() != 0) {
        success = get_sound_group_list_heads() != 0;
    }
    return success;
}

