extern s32 gGlobalStage;
void set_flag(s32);

void apply_global_stage_flags(void) {
    switch (gGlobalStage) {
    case 6:
        set_flag(0x84);
    case 5:
        set_flag(0x85);
    case 4:
        set_flag(0x86);
    case 3:
        set_flag(0x87);
    case 2:
        set_flag(0x88);
    case 1:
        set_flag(0x89);
    }
}

