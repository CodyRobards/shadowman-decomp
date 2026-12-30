void func_80266BA4(s32 a, s32 b, s32 c);
extern s32 gActiveModelId;
extern s32 **gObjectListHeads;
extern s32 **gTeamListHeads;

void func_80266D74(s32 arg0, s32 arg1) {
    if (arg0 & 1) {
        func_80266BA4(*gTeamListHeads[gActiveModelId], arg0, arg1);
    }
    arg0 &= ~1;
    if (arg0 != 0) {
        func_80266BA4(*gObjectListHeads[gActiveModelId], arg0, arg1);
    }
}

