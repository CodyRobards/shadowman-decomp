extern void apply_camera_local_offset(float, float, float);

/**
 * Applies a fixed preset local camera offset: X=0, Y=0, Z=125.17999f, delegated to
 * apply_camera_local_offset which moves the camera in local space. Called through a table (no direct
 * callers found); one of a trio of such preset wrappers (compare apply_camera_preset_offset_z32).
 */
void apply_camera_preset_offset_z125_18(void) {
    apply_camera_local_offset(0.0f, 0.0f, 125.17999f);
}

