/* adapted from similar verified C in guMtxIdentF in PENNY RACERS (matched), with its names changed by decompdecomp */
/* identical to matrix_set_identity_f in V-RALLY-PAL (matched), with its names changed by decompdecomp */
/**
 * Sets a 4x4 float matrix (16 words) to the identity: diagonal entries get 1.0f (loaded from the ROM
 * constant at 0x00102458) and every off-diagonal entry gets 0.
 */
void matrix_set_identity_f(s32 *matrix)
{
  s32 row;
  s32 col;
  s32 *entry;
  s32 *diagonalEntry;
  f32 one;

  row = 0;
  one = *(f32 *)0x00102458;
  diagonalEntry = matrix;
  do {
    col = 0;
    entry = matrix;
    do {
      if (row == col) {
        *(f32 *)diagonalEntry = one;
      } else {
        *entry = 0;
      }
      col++;
      entry++;
    } while (col < 4);
    diagonalEntry += 5;
    row++;
    matrix += 4;
  } while (row < 4);
}

