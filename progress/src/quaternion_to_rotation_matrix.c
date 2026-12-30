/**
 * Convert a unit quaternion in [w,x,y,z] order to the 3x3 rotation matrix stored in the first nine
 * floats of a 3x4 matrix (translation slots 9-11 are left for the caller). Used by
 * evaluate_animation_joint to turn animated joint orientations into matrices.
 */
void quaternion_to_rotation_matrix(f32 *quaternion, f32 *matrix)
{
    f32 w = quaternion[0];
    f32 x = quaternion[1];
    f32 y = quaternion[2];
    f32 z = quaternion[3];
    f32 ww = w * w;
    f32 xx = x * x;
    f32 yy = y * y;
    f32 zz = z * z;

    matrix[0] = ww + xx - yy - zz;
    matrix[4] = ww - xx + yy - zz;
    matrix[1] = 2.0f * (x * y - z * w);
    matrix[3] = 2.0f * (x * y + z * w);
    matrix[6] = 2.0f * (z * x - y * w);
    matrix[2] = 2.0f * (z * x + y * w);
    matrix[5] = 2.0f * (y * z - x * w);
    matrix[7] = 2.0f * (y * z + x * w);
    matrix[8] = ww - xx - yy + zz;
}

