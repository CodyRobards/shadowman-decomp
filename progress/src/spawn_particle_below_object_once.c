extern f32 D_00202E5C;
void *spawn_particle_with_sound(f32 *, f32);

/**
 * Once per object (guarded by the s16 at object+0x7A): spawn a sound particle at the object's position
 * (+0x24), lowered by the constant at 0x202E5C on Y, copy the object's byte at +0x71 into the particle
 * at +0x70, and set the object's guard flag to 1 so it does not spawn again.
 */
void spawn_particle_below_object_once(void *entry) {
    f32 position[3];
    u8 *object;
    u8 *particle;

    object = *(u8 **)((u8 *)entry + 8);
    if (*(s16 *)(object + 0x7A) == 0) {
        position[0] = *(f32 *)(object + 0x24);
        position[1] = *(f32 *)(object + 0x28) - *(f32 *)0x202E5C;
        position[2] = *(f32 *)(object + 0x2C);
        particle = spawn_particle_with_sound(position, 1.0f);
        if (particle != NULL) {
            *(s16 *)(particle + 0x70) = *(s8 *)(object + 0x71);
            *(s16 *)(object + 0x7A) = 1;
        }
    }
}

