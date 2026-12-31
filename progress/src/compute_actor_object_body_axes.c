void transform_vector(f32, f32, f32, void *, void *);
extern s32 gBody;
extern f32 D_80101F7C;

/**
 * Computes two scaled axes of the current body rotation matrix (at gBody+0x34) into the script actor
 * object's vectors at +4 and +0x10, using the ROM float at 0x101F7C as the scale. Called from the
 * script-actor updates just before update_script_actor_line_of_sight_yaw.
 */
void compute_actor_object_body_axes(s32 actorObject) {
    f32 axisScale;

    axisScale = *(f32 *)0x101F7C;
    transform_vector(0.0f, 0.0f, axisScale, (void *)(actorObject + 4), (void *)(gBody + 0x34));
    transform_vector(axisScale, 0.0f, 0.0f, (void *)(actorObject + 0x10), (void *)(gBody + 0x34));
}
