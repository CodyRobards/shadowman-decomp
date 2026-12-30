s32 func_8022F130();
s32 sweep_texture_slots();
s32 func_80263C5C();
s32 init_camera_for_new_scene();
s32 load_level_script_asset();
s32 func_802D6260();
extern s32 gCurrentActorIndex;
extern s32 D_80045B64[];
extern char gLevelArchive[];
extern s32 gLevelId;
extern s32 D_8007C2F8;
extern void *D_8007C324;
extern s8 D_8007C328;
extern u16 gAssetId;
extern s32 gLevelEntryPending;
extern s32 gScriptActorEntries;
extern s32 D_8007DA70[];

void start_level_entry(s32 arg0) {
    s32 *e;
    s32 (*cb)(void *);
    s32 i;
    s32 base;

    func_8022F130();
    sweep_texture_slots(0);
    gLevelEntryPending = 1;
    D_8007C328 = 0;
    if (arg0 >= 0) {
        D_8007C2F8 = 1;
        base = D_80045B64[gLevelId];
        e = (s32 *)(arg0 * 0x14 + base);
        cb = (s32 (*)(void *))e[0];
        gScriptActorEntries = base;
        if (cb != NULL) {
            gAssetId = ((u16 *)e)[2];
            D_8007C324 = e;
            if (cb(e) == 1) {
                i = 0x13;
                do {
                    D_8007DA70[i] = 0;
                    i--;
                } while (i >= 0);
                if (load_level_script_asset(gLevelArchive, (s16)gAssetId) != 0) {
                    if (((s32 *)(arg0 * 0x14 + gScriptActorEntries))[3] != 0) {
                        func_80263C5C(((s32 *)(arg0 * 0x14 + gScriptActorEntries))[3]);
                    }
                    gCurrentActorIndex = arg0;
                    init_camera_for_new_scene();
                    gLevelEntryPending = 0;
                }
                func_802D6260();
            }
        }
    }
}

