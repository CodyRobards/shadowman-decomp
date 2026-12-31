extern int get_sound_group_list_heads(void);
extern int build_extra_object_id_table(void);
extern void refresh_global_stage_from_flags(void);
extern void func_80242F60(void);
extern void func_80242FD8(void);
extern int gZoneTriggerCount;
extern int gObjectRecordCount;

int func_802429C0(void) {
    if (get_sound_group_list_heads() != 0) {
        if (build_extra_object_id_table() != 0) {
            gZoneTriggerCount = 0;
            gObjectRecordCount = 0;
            refresh_global_stage_from_flags();
            func_80242F60();
            func_80242FD8();
            return 1;
        }
    }
    return 0;
}

