extern u8 D_800619E0[], gEffectColor[];
extern s32 D_80061A00, D_80061A04;

/**
 * Prepares two 4-entry effect colour tables for reuse: sets the two shared fill words (D_80061A04=-1
 * and D_80061A00=-0x80), then writes each fill value into all four s32 entries of gEffectColor and
 * D_800619E0. Called when resetting transition/effect state.
 */
void reset_effect_color_tables(void) {
    s32 index = 0;
    D_80061A04 = -1;
    D_80061A00 = -0x80;
    for (; index < 4; index++) {
        *(s32 *)(gEffectColor + index * 4) = D_80061A04;
        *(s32 *)(D_800619E0 + index * 4) = D_80061A00;
    }
}
