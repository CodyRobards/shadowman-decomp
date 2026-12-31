extern s32 gViewMatrixStackDepth;
extern f32 gViewMatrixStack[][64];

/**
 * Pops the top 3x4 view matrix (12 floats) off the view-matrix stack into
 * matrix. The stack is stored transposed -- gViewMatrixStack[row][depth],
 * 64 slots per row -- matching push_view_matrix; the depth is decremented
 * first, then row 0..11 are copied from the freed slot.
 */
void pop_view_matrix(f32 *matrix) {
    s32 row;

    gViewMatrixStackDepth--;
    for (row = 0; row < 12; row++) {
        matrix[row] = gViewMatrixStack[row][gViewMatrixStackDepth];
    }
}
