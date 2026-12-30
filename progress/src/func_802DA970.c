extern void set_video_mode(u16);
extern char D_2D7DD0[];
extern u16 D_80000322;
extern s8 gCurrentViewChanged;
extern void *gCurrentView;
extern s32 gCurrentVideoMode;

void func_802DA970(void) {
    s32 i;

    if (gCurrentVideoMode != D_80000322) {
        set_video_mode(D_80000322);
        i = 0x989680;
        while (i--) {
        }
    }
    gCurrentViewChanged = 1;
    gCurrentView = D_2D7DD0;
}

