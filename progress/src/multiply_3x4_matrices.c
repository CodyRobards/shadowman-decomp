/**
 * Multiplies two 3x4 matrices (12 floats each) into outMatrix: for each of the three rows it dots the
 * left row's first three elements with the right matrix's columns, and writes the fourth output
 * element from the right matrix's last row plus the left matrix's translation element (left[9..11]).
 */
void multiply_3x4_matrices(f32 *leftMatrix, f32 *rightMatrix, f32 *outMatrix) {
    u32 j;
    u32 rowBase;
    f32 rowElem0;
    f32 rowElem1;
    f32 rowElem2;
    f32 colElem0;
    f32 colElem1;
    f32 colElem2;
    f32 *outRow;
    f32 *leftRow;

    rowBase = 0;
    leftRow = leftMatrix;
    outRow = outMatrix;
rows: {
        rowElem0 = leftMatrix[0];
        rowElem1 = leftMatrix[1];
        rowElem2 = leftMatrix[2];
        j = 0;
        do {
            colElem0 = rightMatrix[j];
            colElem1 = rightMatrix[j + 3];
            colElem2 = rightMatrix[j + 6];
            outMatrix[j + rowBase] = rowElem0 * colElem0 + rowElem1 * colElem1 + rowElem2 * colElem2;
            j++;
        } while (j < 3);
        leftMatrix += 3;
        rowBase += 3;
        colElem0 = rightMatrix[9];
        colElem1 = rightMatrix[10];
        colElem2 = rightMatrix[11];
        outRow[9] = rowElem0 * colElem0 + rowElem1 * colElem1 + rowElem2 * colElem2 + leftRow[9];
        leftRow++;
        outRow++;
    }
    if (rowBase < 9) goto rows;
}

