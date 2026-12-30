/**
 * Convert a 3x3 rotation matrix (rotationMatrix[0..8]) to a quaternion
 * stored as (w, x, y, z) in quaternion[0..3].
 *
 * The matrix columns are renormalised first if the matrix is not
 * orthonormal (their squared lengths deviate from 1 by more than the
 * pool epsilon, and each length is above the small-length guard).
 * Then the largest of the four standard candidates -- 1+trace and the
 * three diagonal-dominant variants -- selects the conversion branch;
 * the resulting components are scaled by 2/sqrt(best), negated as a
 * whole when w is negative. If no candidate is large enough, the
 * identity quaternion (1, 0, 0, 0) is written instead.
 *
 * The f32 constants are read from the original data pool at their
 * absolute ROM addresses (1.0f, the orthonormality/length epsilons,
 * the candidate threshold and the 2.0f scale), hence the raw casts.
 */
void rotation_matrix_to_quaternion(f32 *rotationMatrix, f32 *quaternion)
{
  f32 m00;
  f32 m10;
  f32 m20;
  f32 m01;
  f32 m11;
  f32 m21;
  f32 m02;
  f32 m12;
  f32 m22;
  f32 col0LenErr, col1LenErr, col2LenErr;
  f32 col0LenSq;
  f32 col1LenSq;
  f32 col2LenSq;
  f32 oneA;
  f32 lenEps;
  f32 oneB;
  f32 quatW;
  f32 quatX;
  f32 quatY;
  f32 quatZ;
  f32 scale;
  f32 onePlusM00;
  f32 oneMinusM00;
  f32 best;
  f32 cand1;
  f32 cand2;
  f32 cand3;
  s32 caseIndex;
  f32 col0Len;
  f32 col1Len;
  f32 col2Len;
  m00 = rotationMatrix[0]; m10 = rotationMatrix[3]; m20 = rotationMatrix[6];
  m11 = rotationMatrix[4]; m01 = rotationMatrix[1]; m21 = rotationMatrix[7];
  m02 = rotationMatrix[2]; m12 = rotationMatrix[5]; m22 = rotationMatrix[8];
  col0LenSq = ((m00 * m00) + (m10 * m10)) + (m20 * m20);
  oneA = *((f32 *) 0x202640);
  col0LenErr = oneA - col0LenSq;
  col1LenSq = ((m01 * m01) + (m11 * m11)) + (m21 * m21);
  col1LenErr = oneA - col1LenSq;
  col2LenSq = ((m02 * m02) + (m12 * m12)) + (m22 * m22);
  col2LenErr = oneA - col2LenSq;
  quatW = (quatX = (quatY = (quatZ = 0.0f)));
  if (*((f32 *) 0x202644) < (col0LenErr * col0LenErr + col1LenErr * col1LenErr) + col2LenErr * col2LenErr)
  {
    lenEps = *((f32 *) 0x202648);
    if (lenEps < col0LenSq)
    {
      do { col0Len = sqrt((f64) col0LenSq); } while (0);
      col0LenErr = oneA / col0Len;
      m00 *= col0LenErr; m10 *= col0LenErr; m20 *= col0LenErr;
    }
    if (lenEps < col1LenSq)
    {
      do { do { col1Len = sqrt((f64) col1LenSq); } while (0); } while (0);
      col1LenErr = oneA / col1Len;
      m01 *= col1LenErr; m11 *= col1LenErr; m21 *= col1LenErr;
    }
    if (lenEps < col2LenSq)
    {
      do { do { do { col2Len = sqrt((f64) col2LenSq); } while (0); } while (0); } while (0);
      col2LenErr = oneA / col2Len;
      m02 *= col2LenErr; m12 *= col2LenErr; m22 *= col2LenErr;
    }
  }
  oneB = *((f32 *) 0x20264C);
  onePlusM00 = m00 + oneB;
  oneMinusM00 = oneB - m00;
  best = (onePlusM00 + m11) + m22;
  cand1 = (onePlusM00 - m11) - m22;
  cand2 = (oneMinusM00 + m11) - m22;
  cand3 = (oneMinusM00 - m11) + m22;
  caseIndex = 0;
  if (best < cand1)
  {
    caseIndex = 1;
    best = cand1;
  }
  if (best < cand2)
  {
    caseIndex = 2;
    best = cand2;
  }
  if (best < cand3)
  {
    caseIndex = 3;
    best = cand3;
  }
  if (best < (*((f32 *) 0x202650)))
  {
    quaternion[0] = oneB;
    quaternion[1] = 0.0f;
    quaternion[2] = 0.0f;
    quaternion[3] = 0.0f;
    return;
  }
  switch (caseIndex)
  {
    case 0:
      quatW = best;
      quatX = m21 - m12;
      quatY = m02 - m20;
      quatZ = m10 - m01;
      break;

    case 1:
      quatW = m21 - m12;
      quatY = m10 + m01;
      quatX = best;
      quatZ = m02 + m20;
      break;

    case 2:
      quatW = m02 - m20;
      quatX = m10 + m01;
      quatY = best;
      quatZ = m21 + m12;
      break;

    case 3:
      quatW = m10 - m01;
      quatX = m02 + m20;
      quatZ = best;
      quatY = m21 + m12;
      break;

  }

  scale = (*((f32 *) 0x202654)) / __builtin_sqrtf(best);
  if (quatW < 0.0f)
  {
    scale = -scale;
  }
  quaternion[0] = quatW * scale;
  quaternion[1] = quatX * scale;
  quaternion[2] = quatY * scale;
  quaternion[3] = quatZ * scale;
}
