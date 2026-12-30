s32 send_audio_sound_request(s32, s32, s32, s32);
s32 func_80109D80(void);
s32 func_802367B4(void);
s32 reset_active_entities(void *);
s32 call_linked_list_callbacks(s32);
s32 update_active_camera(void);
s32 func_802D0850(s32 *);
s32 set_active_model(s32, s8, s32);
extern s32 D_20A068;
extern s32 D_25D6EC;
extern s8 gCurrentViewChanged;
extern s32 D_800305B0;
extern s32 D_80030E34;
extern s32 D_80030E3C;
extern s32 *gCurrentView;
extern void *gCurrentLevel;
extern s32 gObjectList;
extern s32 *gView;
extern s32 gEntityPoolCount;
extern s32 gEntityPool;
extern s32 D_80074BF0;
extern s32 gMode1Camera;
extern s8 gSceneObjectId;
extern s8 gMaxVertexRangeLocked;
extern u8 gGameMode;

void func_8025C7C0(void) {
    s32 temp_v1;

    func_802D0850(&D_20A068);
    func_80109D80();
    if (gGameMode != 5) {
        send_audio_sound_request(0, -1, 1, 0x7F);
    }
    D_800305B0 = 0;
    set_active_model(gObjectList, gSceneObjectId, 1);
    temp_v1 = *(s32 *)((char *)gCurrentLevel + 0x10);
    if (temp_v1 != 0) {
        gEntityPool = temp_v1;
        gEntityPoolCount = *(s16 *)((char *)gCurrentLevel + 0x1C);
        reset_active_entities(gCurrentLevel);
    }
    if (D_80030E34 >= 3 && D_80030E3C < 4) {
        D_80030E34 = D_80030E3C;
    }
    func_802367B4();
    gMaxVertexRangeLocked = 1;
    gCurrentViewChanged = 1;
    gCurrentView = &D_25D6EC;
    call_linked_list_callbacks(D_80074BF0);
    gView = &gMode1Camera;
    D_80030E3C = D_80030E34;
    update_active_camera();
}
