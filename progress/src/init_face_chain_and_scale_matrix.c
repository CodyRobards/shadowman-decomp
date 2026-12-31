extern void make_diagonal_scale_fixed_matrix(void *, f32, f32, s32);
extern s32 gFixedScaleMatrix;
extern s16 gMaterialFaceHeadIndex[];

/**
 * Resets render face-list state at level load (also called from fallback_decay_view_velocity): fills
 * all 256 per-material face-list heads in gMaterialFaceHeadIndex with -1 (empty), then builds the
 * fixed-point scale matrix gFixedScaleMatrix with diagonal scales (f, f, 0xBE800000 bit pattern) where
 * f is the float constant at ROM address 0x2001B0. The matrix is later loaded per layer by
 * build_transition_display_lists.
 */
void init_face_chain_and_scale_matrix(void) {
    s16 *faceHeadTable;
    s32 index;
    s16 *entry;
    f32 scale;
    s16 emptyHead = -1;
    index = 0xFF;
    faceHeadTable = gMaterialFaceHeadIndex;
    entry = faceHeadTable + 0xFF;
    do {
        *entry = emptyHead;
        index--;
        entry--;
    } while (index >= 0);
    scale = *(f32 *)0x2001B0;
    make_diagonal_scale_fixed_matrix(&gFixedScaleMatrix, scale, scale, 0xBE800000);
}

