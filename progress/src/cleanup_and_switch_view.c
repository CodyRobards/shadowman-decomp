extern s32 D_8007DB68[];
extern s32 gFonts[];
extern char D_8004635C[];
extern char D_25C440[];
extern char gInitialView[];
extern s8 gCurrentViewChanged;
extern char *gCurrentView;
extern s32 gPendingOtherModeLMask;
extern s16 D_8007DB74;
extern u8 gEffectState[];
void unload_textures_for_owner(s32);
void mem_block_free(s32);
void free_texture_entries(void *, s32);
void restore_heap_block_lists(void);
void build_gamma_lut(void);
void set_pending_other_mode_l_bit_0x40(void);

/**
 * View teardown and switch: unloads the owner textures (D_8007DB68[0] and its block at [2]), frees and
 * clears font slot gFonts[3], frees the single texture entry at D_8004635C, then restores the heap
 * block lists, rebuilds the gamma LUT and clears pending-mode bit 0x80. Finally it marks the view
 * changed and selects gInitialView when flag 0x8000 in D_8007DB68[3] is set (D_25C440 otherwise), clears
 * gEffectState[4] unless effect state 2 is active or mode 5 is set, and clears the low halfword of
 * that flag word (the separately declared D_8007DB74 at the same address).
 */
void cleanup_and_switch_view(void) {
    unload_textures_for_owner(D_8007DB68[0]);
    mem_block_free(D_8007DB68[2]);
    mem_block_free(gFonts[3]);
    gFonts[3] = 0;
    free_texture_entries(D_8004635C, 1);
    restore_heap_block_lists();
    build_gamma_lut();
    set_pending_other_mode_l_bit_0x40();
    gPendingOtherModeLMask &= ~0x80;
    if (D_8007DB68[3] & 0x8000) {
        gCurrentViewChanged = 1;
        gCurrentView = gInitialView;
    } else {
        gCurrentViewChanged = 1;
        gCurrentView = D_25C440;
    }
    if (gEffectState[2] == 0 && gEffectState[0x8C] != 5) {
        gEffectState[4] = 0;
    }
    D_8007DB74 = 0;
}

