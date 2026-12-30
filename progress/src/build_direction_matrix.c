#define SQRT(v) __builtin_sqrtf(v)
/**
 * Builds a 3x3 rotation matrix (row-major, 9 floats) from a direction vector: normalises the vector
 * (identity matrix if it is near zero), then fills the matrix from the normalised components and the
 * horizontal (x,z) length, with a fallback matrix when the direction is near-vertical. Used by the
 * trail/particle effects to orient copies along a direction.
 */
void build_direction_matrix(f32 *direction, f32 *matrix) {
    f32 x;
    f32 y;
    f32 z;
    f32 lengthSq;
f32 __repair_len_1;
    f32 normalizeScale;
    f32 horizontalScale;
    x = direction[0];
    y = direction[1];
    z = direction[2];
    lengthSq = x * x + y * y + z * z;

    if (lengthSq < *(f32 *)0x2162B0) {
        matrix[0] = matrix[4] = matrix[8] = *(f32 *)0x2162B4;
        matrix[1] = matrix[2] = matrix[3] = matrix[5] = matrix[6] = matrix[7] = 0.0f;
        return;
    }
    do { normalizeScale = *(f32 *)0x2162B8 / SQRT(lengthSq); } while (0);
    do { x *= normalizeScale; } while (0);
    y *= normalizeScale;
    do { z *= normalizeScale; } while (0);
    __repair_len_1 = x * x + z * z;
    if (__repair_len_1 < *(f32 *)0x2162B0) {
        matrix[0] = *(f32 *)0x2162B8;
        matrix[5] = y;
        matrix[7] = -y;
        matrix[1] = matrix[2] = matrix[3] = matrix[4] = matrix[6] = matrix[8] = 0.0f;
        return;
    }
    horizontalScale = *(f32 *)0x2162B8 / SQRT(__repair_len_1);
    matrix[3] = 0.0f;
    matrix[2] = x;
    matrix[5] = y;
    matrix[8] = z;
    matrix[0] = z * horizontalScale;
    matrix[6] = -x * horizontalScale;
    matrix[1] = -y * x * horizontalScale;
    matrix[4] = __repair_len_1 * horizontalScale;
    matrix[7] = -y * z * horizontalScale;
}


