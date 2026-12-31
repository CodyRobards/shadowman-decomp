float sqrtf(float);
/**
 * Computes the centre and bounding radius of an axis-aligned box given as min/max per axis:
 * centerAndRadius[0..2] receive the centre ((min+max)*0.5 per axis) and centerAndRadius[3] the radius,
 * the length of the centre-to-corner vector (half the box diagonal).
 */
void compute_box_center_and_radius(float *box, float *centerAndRadius) {
    float half = *(float *)0x202968;
    float dx, dy, dz;
    centerAndRadius[0] = (box[1] + box[0]) * half;
    centerAndRadius[1] = (box[3] + box[2]) * half;
    centerAndRadius[2] = (box[5] + box[4]) * half;
    dx = box[1] - centerAndRadius[0];
    dy = box[3] - centerAndRadius[1];
    dz = box[5] - centerAndRadius[2];
    centerAndRadius[3] = sqrtf(dx * dx + dy * dy + dz * dz);
}

