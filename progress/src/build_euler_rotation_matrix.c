f32 math_cos(f32);
f32 math_sin(f32);
/**
 * Builds a 3x3 rotation matrix from the Euler angles (degrees, at angles+0/+4/+8, converted by the ROM
 * constant at 0x2024A4) into matrix+0..0x20, and zeroes the three floats at +0x24/+0x28/+0x2C. Entries
 * combine sin/cos of each angle in the order cy*cz, cy*sz, -sy, sx*cy, cx*cy and the cross terms
 * sx*sy*cz-cx*sz, cx*sy*cz+sx*sz, sx*sy*sz+cx*cz, cx*sy*sz-sx*cz.
 */
void build_euler_rotation_matrix(void *angles, void *matrix)
{
  f32 angleXRad;
  f32 sinZ;
  f32 angleYRad;
  f32 cosY;
  f32 angleZRad;
  f32 sinY;
  f32 cosX;
  f32 sinX;
  f32 temp_fs2f_2;
  f32 unused0;
  f32 unused1;
  f32 cosYTimesCosZ;
  f32 unusedRomConst;
  f32 cosZ;
  f32 unused2;
  f32 sinXTimesSinY;
  f32 unused3;
  unusedRomConst = *((f32 *) 0x2024A4);
  angleXRad = (*((f32 *) (((char *) angles) + 0))) * (*((f32 *) 0x2024A4));
  angleYRad = (*((f32 *) (((char *) angles) + 4))) * (*((f32 *) 0x2024A4));
  angleZRad = (*((f32 *) (((char *) angles) + 8))) * (*((f32 *) 0x2024A4));
  sinX = math_sin(angleXRad);
  cosX = math_cos(angleXRad);
  sinY = math_sin(angleYRad);
  cosY = math_cos(angleYRad);
  sinZ = math_sin(angleZRad);
  cosZ = math_cos(angleZRad);
  cosYTimesCosZ = cosY * cosZ;
  sinXTimesSinY = sinX * sinY;
  ;
  ;
  ;
  ;
  ;
  *((f32 *) (((char *) matrix) + 0x18)) = (f32) (-sinY);
  *((s32 *) (((char *) matrix) + 0x24)) = 0;
  *((s32 *) (((char *) matrix) + 0x28)) = 0;
  *((s32 *) (((char *) matrix) + 0x2C)) = 0;
  *((f32 *) (((char *) matrix) + 0)) = cosYTimesCosZ;
  *((f32 *) (((char *) matrix) + 0xC)) = (f32) (cosY * sinZ);
  *((f32 *) (((char *) matrix) + 4)) = (f32) ((sinXTimesSinY * cosZ) - (cosX * sinZ));
  *((f32 *) (((char *) matrix) + 0x10)) = (f32) ((sinXTimesSinY * sinZ) + (cosX * cosZ));
  *((f32 *) (((char *) matrix) + 0x1C)) = (f32) (sinX * cosY);
  *((f32 *) (((char *) matrix) + 8)) = (f32) (((cosX * sinY) * cosZ) + (sinX * sinZ));
  *((f32 *) (((char *) matrix) + 0x14)) = (f32) (((cosX * sinY) * sinZ) - (sinX * cosZ));
  *((f32 *) (((char *) matrix) + 0x20)) = (f32) (cosX * cosY);
}


