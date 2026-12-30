/**
 * Transforms count packed s8 vertices (8-byte stride) from srcVertices by
 * the 3x3 float matrix into dstVertices, truncating each result component
 * back to s8. Used for model row and child vertex rows.
 */
void transform_model_row_vertices(s8 *dstVertices, f32 *matrix, s16 count, s8 *srcVertices) {
    f32 transformed[3];
    f32 x, y, z;
    s16 index;
    s16 nextIndex;

    for (index = 0; index < count; ) {
        x = srcVertices[0];
        transformed[0] = x;
        y = srcVertices[1];
        transformed[1] = y;
        z = srcVertices[2];
        transformed[2] = z;
        transformed[0] = x * matrix[0] + y * matrix[1] + z * matrix[2];
        transformed[1] = x * matrix[3] + y * matrix[4] + z * matrix[5];
        transformed[2] = x * matrix[6] + y * matrix[7] + z * matrix[8];
        nextIndex = index + 1;
        index = nextIndex;
        srcVertices += 8;
        dstVertices[0] = transformed[0];
        dstVertices[1] = transformed[1];
        dstVertices[2] = transformed[2];
        dstVertices += 8;
    }
}
