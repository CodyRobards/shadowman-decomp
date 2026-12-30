s32 apply_camera_local_offset(f32, f32, f32);
void restore_slot_actors(s32);
void func_802BA4F8(void) {
    apply_camera_local_offset(0.0f, *(f32 *)0x217F3C, 47.0f);
    restore_slot_actors(1);
}
