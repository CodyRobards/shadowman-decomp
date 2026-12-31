/**
 * Multiplies two row-major 3x3 float matrices: result (arg2) = left (arg0) * right (arg1), row by row.
 * Used by the object and effect drawers to compose a model's rotation with its parent/camera rotation.
 */
void multiply_matrix(f32 *left, f32 *right, f32 *result) {
    u32 col;
    u32 rowBase;
    f32 row0;
    f32 row1;
    f32 row2;

    rowBase = 0;
    __repair_rows: {
        row0 = left[0];
        row1 = left[1];
        row2 = left[2];
        col = 0;
        do {
            result[col + rowBase] = row0 * right[col] + row1 * right[col + 3] + row2 * right[col + 6];
            col++;
        } while (col < 3);
        rowBase += 3;
        left += 3;
    }
if (rowBase < 9) goto __repair_rows;
}

