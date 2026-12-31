extern f32 sqrtf(f32);
/**
 * Normalize a 3-vector in place: scale it by the constant at 0x202394 divided by the square root of
 * its squared length. A zero vector becomes (0, 0, constant at 0x202398).
 */
void normalize_vec(f32 *vec) {
    f32 lengthSq = vec[0]*vec[0] + vec[1]*vec[1] + vec[2]*vec[2];
    if (lengthSq != 0.0f) {
        f32 invLength = *(f32 *)0x202394 / sqrtf(lengthSq);
        vec[0] *= invLength;
        vec[1] *= invLength;
        vec[2] *= invLength;
    } else {
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = *(f32 *)0x202398;
    }
}
