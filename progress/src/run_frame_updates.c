extern s32 D_800305B4;
extern s32 gSwayClock;
extern s32 gOverlayEffectAngle;
extern s32 gFrameTicks;
extern f32 gFrameDelta;
extern s32 gUpdateFlags;
void update_frame_phase1(void);
void update_active_camera(void);
void update_current_sector_visibility(void);
void update_frame_phase2(void);
void func_8025D4C4(void);
void update_pending_level_transition(void);
void update_frame_timing(void);

void run_frame_updates(void) {
    if (gFrameTicks != 0) {
        gOverlayEffectAngle += 1;
    }
    gSwayClock += gFrameTicks;
    if (D_800305B4 != 0) {
        gFrameTicks = 1;
        gFrameDelta = *(f32 *)0x20A1A4;
    }
    gUpdateFlags = 1;
    update_frame_phase1();
    update_active_camera();
    update_current_sector_visibility();
    gUpdateFlags = 2;
    update_frame_phase2();
    func_8025D4C4();
    update_pending_level_transition();
    update_frame_timing();
}

