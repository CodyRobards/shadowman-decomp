extern s32 gSavedMotionObject;
void transform_motion_point(s32, s32, void *, void *);
void play_sound(s32, void *, s32);

/* Transform the zero point by motion transform 0 of the saved motion
 * object and pass the resulting point to play_sound with sound id -1. */
void play_sound_at_transformed_zero_point(void) {
    f32 zero = 0.0f;
    struct { f32 origin[3]; f32 soundPosition; s32 padding[2]; } point;
    point.origin[2] = zero;
    point.origin[1] = zero;
    point.origin[0] = zero;
    transform_motion_point(gSavedMotionObject, 0, point.origin, &point.soundPosition);
    play_sound(-1, &point.soundPosition, 0);
}
