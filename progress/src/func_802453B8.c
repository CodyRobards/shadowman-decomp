extern s32 tick_countdown_timer();
extern void set_flag(s32);
extern void func_802422FC(void);
extern void invoke_callback_on_all_object_lists(s32, void *);
extern char D_25B474[];
extern s16 D_8006A9D4;
extern s32 gLevelId;

s32 func_802453B8(s32 *arg0) {
    if (arg0[2] == 1 && tick_countdown_timer() != 0) {
        D_8006A9D4 = 0;
        switch (gLevelId) {
        case 0xC:
            set_flag(0x63);
            func_802422FC();
            break;
        case 0xE:
            set_flag(0x64);
            func_802422FC();
            break;
        }
        invoke_callback_on_all_object_lists(0x10000, D_25B474);
        arg0[2] = 2;
    }
    return 1;
}

