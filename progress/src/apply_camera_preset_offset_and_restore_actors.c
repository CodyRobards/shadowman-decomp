s32 apply_camera_local_offset(f32, f32, f32);
void restore_slot_actors(s32);
/**
 * Applies a fixed preset local camera offset (0, *(f32*)0x217F3C, 47) and then restores both actor
 * slots (restoreMode 1).
 */
void apply_camera_preset_offset_and_restore_actors(void) {
    apply_camera_local_offset(0.0f, *(f32 *)0x217F3C, 47.0f);
    restore_slot_actors(1);
}
