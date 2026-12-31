s32 apply_camera_local_offset(f32, f32, f32);

/**
 * Applies a fixed preset local camera offset: X=0, Y read from the float at absolute address 0x217F38,
 * Z=32, delegated to apply_camera_local_offset which moves the camera in local space. Called through a
 * table (no direct callers found); one of a trio of such preset wrappers.
 */
void apply_camera_preset_offset_z32(void) {
    apply_camera_local_offset(0.0f, *(f32 *)0x217F38, 32.0f);
}

