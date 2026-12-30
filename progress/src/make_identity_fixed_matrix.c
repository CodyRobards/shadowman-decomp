typedef struct { s32 m[4][4]; } Mtx;
static __inline__ void make_float_identity(f32 matrix[4][4]) {
  int row, col;
  f32 one;
  row = 0;
  one = *(f32 *)(uintptr_t)0x102450;
  for (; row < 4; row++) {
    for (col = 0; col < 4; col++) {
      if (row == col) matrix[row][col] = one; else matrix[row][col] = 0.0f;
    }
  }
}
static __inline__ void convert_float_to_fixed(f32 matrix[4][4], Mtx *fixed) {
  int row, col, e1, e2;
  int *dstTop, *dstBottom;
  f32 scale;
  dstTop = (int *)&fixed->m[0][0];
  dstBottom = (int *)&fixed->m[2][0];
  row = 0;
  scale = *(f32 *)(uintptr_t)0x102454;
  for (; row < 4; row++) {
    for (col = 0; col < 2; col++) {
      e1 = (s32)(matrix[row][col*2] * scale);
      e2 = (s32)(matrix[row][col*2+1] * scale);
      *(dstTop++) = (e1 & 0xffff0000) | ((e2 >> 16) & 0xffff);
      *(dstBottom++) = ((e1 << 16) & 0xffff0000) | (e2 & 0xffff);
    }
  }
}
/**
 * Write the 4x4 identity matrix into m as fixed point: build the float
 * identity (1.0f from the ROM float at 0x102450), then scale-convert it
 * by the ROM float at 0x102454, packing pairs of elements into the
 * top/bottom halves of each fixed-point word.
 */
void make_identity_fixed_matrix(Mtx *m){f32 mf[4][4];make_float_identity(mf);convert_float_to_fixed(mf,m);}
