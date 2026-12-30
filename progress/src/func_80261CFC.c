typedef struct { u8 pad[0x18]; s32 k; } S;
extern s32 gLevelId;
s32 flag_is_set(s32);
s32 spawn_object_from_record(S *, s32);

s32 func_80261CFC(S *a0) {
    if (gLevelId == 7) {
        switch (a0->k) {
        case 1:
            if (!flag_is_set(0x17)) return spawn_object_from_record(a0, 0x27);
            break;
        case 2:
            if (!flag_is_set(0x18)) return spawn_object_from_record(a0, 0x27);
            break;
        case 3:
            if (!flag_is_set(0x19)) return spawn_object_from_record(a0, 0x27);
            break;
        case 4:
        case 5:
            break;
        default:
            return 0;
        }
    }
    return spawn_object_from_record(a0, 0x28);
}

