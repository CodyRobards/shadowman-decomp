s32 set_active_model(s32, s32, s32);
extern s32 D_8002D2B4;
extern s32 gObjectList;
extern s8 D_800755D9;

void func_802763B4(s16 arg0) {
    if ((set_active_model(gObjectList, arg0, 0) == 0) && (D_800755D9 != -1) && (set_active_model(gObjectList, D_800755D9, 0) == 0)) {
        set_active_model(gObjectList, D_8002D2B4, 0);
    }
}

