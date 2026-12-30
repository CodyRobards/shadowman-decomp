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

s32 func_80260E74(void) {
    s32 var_v0;

    D_80030C50 = 0;
    gExtraObjectListIds = 0;
    gObjectListHeads = 0;
    gTeamListHeads = 0;
    D_8002D490 = 0;
    D_8002D494 = 0;
    D_8002D498 = 0;
    gDefaultListHead = 0;
    gCollisionBoxListHead = 0;
    var_v0 = 0;
    initialize_list_heads();
    if (build_extra_object_id_table() != 0) {
        var_v0 = get_sound_group_list_heads() != 0;
    }
    return var_v0;
}

