extern s32 D_8002D490;
extern s32 D_8002E0A0;
extern s32 *gObjectListHeads;
extern s32 *gTeamListHeads;
extern s32 gSoundGroupIndex;
extern s32 gObjectList;
extern s32 D_80074CF8[];
extern s8 gSceneObjectId;
void func_8023934C(s32);
void func_80239774(s32);
void func_80260F00(void);
s32 set_active_model(s32, s32, s32);

void func_802610F4(s32 arg0) {
    s32 prev = gSoundGroupIndex;
    s32 i;

    if (set_active_model(gObjectList, arg0, 0) != 0) {
        func_8023934C(gObjectListHeads[arg0]);
        func_8023934C(D_8002E0A0);
        func_8023934C(gTeamListHeads[arg0]);
        func_8023934C(D_8002D490);
        func_80260F00();
        for (i = 0; D_80074CF8[i] != -1; i++) {
            if (set_active_model(gObjectList, D_80074CF8[i], 0) != 0) {
                func_8023934C(gObjectListHeads[D_80074CF8[i]]);
                func_8023934C(gTeamListHeads[D_80074CF8[i]]);
            } else {
                func_80239774(gObjectListHeads[D_80074CF8[i]]);
                func_80239774(gTeamListHeads[D_80074CF8[i]]);
            }
        }
        if (set_active_model(gObjectList, prev, 0) == 0) {
            set_active_model(gObjectList, gSceneObjectId, 0);
        }
    }
}

