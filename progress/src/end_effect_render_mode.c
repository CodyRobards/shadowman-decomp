typedef struct { u32 w0; u32 w1; } Gfx;
extern s32 gSystemFlags;
extern u8 D_8002C1BD;
extern Gfx *gDisplayListPosLayer0;
extern Gfx *gDisplayListPos;
extern s32 gActiveFadeMode;
extern u8 gFreezeUpdates;

/**
 * Ends the special effect render mode: when D_8002C1BD is clear, no fade is active (gActiveFadeMode
 * bit 0 clear), system flag 0x40 is set and updates are not frozen, it sets D_8002C1BD=1 and appends
 * the restoring display-list commands (pipe sync, other-mode L/H, a combine on Layer0, and a D9
 * command). Called at the end of draw_mirrored_effect_models and update_and_draw_particles.
 */
void end_effect_render_mode(void) {
    Gfx *pipeSyncCmd; Gfx *otherModeLCmd; Gfx *otherModeHCmd; Gfx *combineCmd; Gfx *gfxCmdD9; Gfx *finalPipeSyncCmd;
    if ((D_8002C1BD == 0) && !(gActiveFadeMode & 1) && (gSystemFlags & 0x40) && (gFreezeUpdates == 0)) {
        D_8002C1BD = 1;
        pipeSyncCmd = gDisplayListPos++; pipeSyncCmd->w0 = 0xE7000000; pipeSyncCmd->w1 = 0;
        otherModeLCmd = gDisplayListPos++; otherModeLCmd->w0 = 0xE3000A01; otherModeLCmd->w1 = 0;
        otherModeHCmd = gDisplayListPos++; otherModeHCmd->w0 = 0xE200001C; otherModeHCmd->w1 = 0x504A50;
        combineCmd = gDisplayListPosLayer0++; combineCmd->w0 = 0xFC127FFF; combineCmd->w1 = -0xDC8;
        gfxCmdD9 = gDisplayListPos++; gfxCmdD9->w0 = 0xD9FEFFFF; gfxCmdD9->w1 = 0;
        finalPipeSyncCmd = gDisplayListPos++; finalPipeSyncCmd->w0 = 0xE7000000; finalPipeSyncCmd->w1 = 0;
    }
}

