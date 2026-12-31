extern s32 gViewMatrixStackDepth;
extern f32 gViewMatrixStack[][64];

/**
 * Pushes a 3x4 view matrix (12 floats) onto the 64-entry view-matrix stack at the current
 * gViewMatrixStackDepth slot, then advances the depth; pop_view_matrix reads it back.
 */
void push_view_matrix(f32 *matrix) {
    s32 row;
    for (row = 0; row < 12; row++) {
        gViewMatrixStack[row][gViewMatrixStackDepth] = matrix[row];
    }
    gViewMatrixStackDepth++;
}

