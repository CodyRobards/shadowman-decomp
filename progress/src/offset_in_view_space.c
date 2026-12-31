extern void transform_vec3(f32 *, f32 *, s32);
extern s32 gView;

/**
 * Offsets a position by a per-channel view-space amount: builds the offset vector from the pooled
 * constants (channel x from 0x20DED0/0x20DED4, shared y from 0x20DED8, z = 0), rotates it by the view
 * matrix at gView+0x3C via transform_vec3, and adds the result into position. Used to move
 * effect/weapon spawn points sideways from the view position for each camera channel (0 or 1); any
 * other channel value leaves the offset uninitialised, so callers only pass 0 or 1.
 */
void offset_in_view_space(f32 *position, s32 channel) {
    f32 viewOffset[3];
    f32 worldOffset[3];

    switch (channel) {
    case 0:
        viewOffset[0] = *(f32 *)0x20DED0;
        viewOffset[1] = *(f32 *)0x20DED8;
        viewOffset[2] = 0;
        break;
    case 1:
        viewOffset[0] = *(f32 *)0x20DED4;
        viewOffset[1] = *(f32 *)0x20DED8;
        viewOffset[2] = 0;
        break;
    }
    transform_vec3(viewOffset, worldOffset, gView + 0x3C);
    position[0] += worldOffset[0];
    position[1] += worldOffset[1];
    position[2] += worldOffset[2];
}

