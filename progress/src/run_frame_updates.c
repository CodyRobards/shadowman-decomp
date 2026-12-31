extern s32 gForceFixedFrameDelta;
extern s32 gSwayClock;
extern s32 gOverlayEffectAngle;
extern s32 gFrameTicks;
extern f32 gFrameDelta;
extern s32 gUpdateFlags;
void update_frame_phase1(void);
void update_active_camera(void);
void update_current_sector_visibility(void);
void update_frame_phase2(void);
void destroy_queued_objects(void);
void update_pending_level_transition(void);
void update_frame_timing(void);

/**
 * Runs one frame of game updates. Advances the sway clock by gFrameTicks and increments the overlay
 * effect angle when ticks are nonzero; if gForceFixedFrameDelta is set, forces a single tick and the
 * fixed frame-delta constant at 0x20A1A4. Then, with gUpdateFlags=1, runs update_frame_phase1, the
 * active camera update and sector visibility; with gUpdateFlags=2, runs update_frame_phase2, destroys
 * queued objects, processes any pending level transition, and updates frame timing. Called by
 * tick_script_commands.
 */
void run_frame_updates(void) {
    if (gFrameTicks != 0) {
        gOverlayEffectAngle += 1;
    }
    gSwayClock += gFrameTicks;
    if (gForceFixedFrameDelta != 0) {
        gFrameTicks = 1;
        gFrameDelta = *(f32 *)0x20A1A4;
    }
    gUpdateFlags = 1;
    update_frame_phase1();
    update_active_camera();
    update_current_sector_visibility();
    gUpdateFlags = 2;
    update_frame_phase2();
    destroy_queued_objects();
    update_pending_level_transition();
    update_frame_timing();
}

