typedef struct { char pad[0x18]; s16 *rows; char pad2[0x16]; u16 count; } R;
/**
 * Scales every x/y/z row of a model mesh in place by scaleFactor (callers pass 0.5f), converting each
 * scaled component back to s16. Used by the camera model loaders on the transition mesh.
 */
void scale_model_rows(R *mesh, f32 scaleFactor) {
    s16 *row = mesh->rows;
    s32 rowsRemaining = mesh->count;
    s32 currentRow;
    rowsRemaining -= 1;
    if (mesh->count != 0) {
        do {
            currentRow = rowsRemaining;
            rowsRemaining -= 1;
            row[0] = (s16)(s32)((f32)row[0] * scaleFactor);
            row[1] = (s16)(s32)((f32)row[1] * scaleFactor);
            row[2] = (s16)(s32)((f32)row[2] * scaleFactor);
            row += 3;
        } while (currentRow != 0);
    }
}
