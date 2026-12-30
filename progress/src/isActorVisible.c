s32 func_80232908();
s32 set_active_model();
extern s32 D_8002D2B0;
extern s32 gActiveModelId;
extern s32 gCurrentLevel;
extern s32 gObjectList;

s32 isActorVisible(s32 arg0) {
    s32 temp_v0;
    s32 v;

    if ((gCurrentLevel == 0) || (D_8002D2B0 == 0)) {
        return 1;
    }
    if (set_active_model(gObjectList, gActiveModelId, 0) == 0) {
        return 0;
    }
    temp_v0 = func_80232908(arg0);
    v = *(u8 *)(D_8002D2B0 + (temp_v0 >> 3));
    return (v >> (temp_v0 & 7)) & 1;
}

