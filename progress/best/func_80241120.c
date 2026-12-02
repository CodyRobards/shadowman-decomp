extern s32 *D_80061A10;
s32 func_80241120(u8 *arg0, f32 *arg1, f32 arg2)
{
  f32 *normal = (f32 *) (((u8 *) D_80061A10[7]) + ((*((u16 *) (arg0 + 8))) << 4));
  u8 n = arg0[0];
  u16 *indices = ((u16 *) D_80061A10[8]) + ((*((u16 *) (arg0 + 6))) * 3);
  s16 *vertices = (s16 *) D_80061A10[6];
  u16 *prev = (indices + (n * 3)) - 3;
  s32 i = n - 1;
  f32 radius2 = arg2 * arg2;
  if (i == (-1))
  {
    if (1)
    {
    }
    goto __shared_return_1;
  }
  do
  {
    do
    {
      s16 *v0 = vertices + ((*prev) * 3);
      s16 *v1 = vertices + ((*indices) * 3);
      s16 y0 = v0[1];
      f32 dy = (f32) (v1[1] - y0);
      f32 cy = dy * normal[2];
      s16 z0 = v0[2];
      f32 dz = (f32) (v1[2] - z0);
      f32 cz = dz * normal[1];
      s16 x0 = v0[0];
      f32 dy_nz = dy * normal[0];
      f32 dz_ny = dz * normal[2];
      f32 dx = (f32) (v1[0] - x0);
      f32 dz_nx = dz * normal[0];
      f32 dx_nz = dx * normal[2];
      f32 dx_ny = dx * normal[1];
      f32 c0 = cy - cz;
      f32 c1 = dz_nx - dx_nz;
      f32 c2 = dx_ny - dy_nz;
      f32 dot = (((arg1[0] - ((f32) x0)) * c0) + ((arg1[1] - ((f32) y0)) * c1)) + ((arg1[2] - ((f32) z0)) * c2);
      prev = indices;
      if ((dot > 0.0f) && ((radius2 * (((c0 * c0) + (c1 * c1)) + (c2 * c2))) < (dot * dot)))
      {
        return 0;
      }
      indices++;
      i--;
    }
    while (i != (-1));
    __shared_return_1:
    return 1;

  }
  while (0);
}

