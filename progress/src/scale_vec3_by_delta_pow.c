f32 powf(f32, f32);
extern volatile float gEffectDelta;
/**
 * Multiplies each of the three floats at vector (x, y, z) by powf(baseFactor, gEffectDelta), scaling
 * the vector by a frame-time-dependent exponential factor (decay when baseFactor is below 1, growth
 * when above). Used by the effects code through a function pointer/table.
 */
void scale_vec3_by_delta_pow(void *vector, f32 baseFactor) {
 f32 scale=powf(baseFactor, gEffectDelta);
 *(f32*)((char*)vector+0)*=scale;
 *(f32*)((char*)vector+4)*=scale;
 *(f32*)((char*)vector+8)*=scale;
}

