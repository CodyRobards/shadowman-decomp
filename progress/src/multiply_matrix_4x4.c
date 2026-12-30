/**
 * Multiplies two row-major 4x4 float matrices (result = left * right) through a zeroed 64-byte stack
 * temporary, then copies the temporary to resultMatrix. The temporary lets resultMatrix alias
 * leftMatrix, as rebuild_view_projection_matrices does. The right-matrix element address is held in an
 * s32 byte address, which a 64-bit PC port must widen (see note).
 */
void multiply_matrix_4x4(f32 *leftMatrix, f32 *rightMatrix, f32 *resultMatrix)
{
  u8 tempMatrix[64];
  f32 *tempCell;
  f32 *tempCellCopy;
  f32 *leftRow;
  f32 *resultRowCopy;
  f32 *resultRow;
  f32 *leftElement;
  f32 *tempCellPtr;
  f32 *leftRowStart;
  f32 product;
  s32 innerIndex;
  s32 column;
  s32 row;
  s32 columnByteOffset;
  s32 rightColumnByteOffset;
  s32 tempByteOffset;
  s32 rightMatrixByteAddress;
  s32 tempCopyByteOffset;
  leftRow = leftMatrix;
 do { resultRow = resultMatrix; row = 0; do { /*__repair_loop_weight*/column = 0; leftRowStart = leftRow; tempByteOffset = row * 0x10; columnByteOffset = column; loop_2: tempCell = (f32 *) (tempMatrix + tempByteOffset); do { *tempCell = 0.0f; innerIndex = 0; rightColumnByteOffset = columnByteOffset; tempCellPtr = tempCell; leftElement = leftRowStart; rightMatrixByteAddress = (s32) rightMatrix; } while (0); loop_3: product = (*leftElement) * (*((f32 *) (rightColumnByteOffset + rightMatrixByteAddress))); leftElement++; rightMatrixByteAddress += 0x10; innerIndex++; *tempCellPtr += product; if (innerIndex < 4) { goto loop_3; } tempByteOffset += 4; column++; columnByteOffset += 4; if (column < 4) { goto loop_2; } row++; leftRow += 4; } while (row < 4); } while (0);
  row = 0;
  do
  {
    column = 0;
    resultRowCopy = resultRow;
    tempCopyByteOffset = row * 0x10;
    loop_8:
    tempCellCopy = (f32 *) (tempMatrix + tempCopyByteOffset);

    tempCopyByteOffset += 4;
    column++;
    *resultRowCopy = *tempCellCopy;
    resultRowCopy++;
    if (column < 4)
    {
      goto loop_8;
    }
    row++;
    resultRow += 4;
  }
  while (row < 4);
}

