extern void set_video_mode(u16);
extern char D_2D7DD0[];
extern u16 D_80000322;
extern s8 gCurrentViewChanged;
extern void *gCurrentView;
extern s32 gCurrentVideoMode;

/**
 * If the pending video-mode word at 0x80000322 differs from gCurrentVideoMode, switches to it with
 * set_video_mode and busy-waits 0x989680 counts for the display to settle. Always then flags the view
 * as changed and points gCurrentView at the view block at 0x2D7DD0.
 */
void apply_pending_video_mode(void) {
    s32 delayCountdown;

    if (gCurrentVideoMode != D_80000322) {
        set_video_mode(D_80000322);
        delayCountdown = 0x989680;
        while (delayCountdown--) {
        }
    }
    gCurrentViewChanged = 1;
    gCurrentView = D_2D7DD0;
}

