extern char D_8003669C[];
extern char gCamera[];
u32 random_next(void);
void spawn_weapon_muzzle_effect(char *, void *);
typedef struct { f32 x, y, z; } Vec3;

/**
 * Spawns one weapon muzzle effect (definition D_8003669C) at the camera
 * position jittered by a random offset: x/z get random_next() % 61 minus
 * a bias constant, y gets a fixed height offset. Called by script
 * command 12 in execute_script_command after set_current_actor; the twin
 * spawn_muzzle_effects_at_camera spawns two such effects.
 */
void spawn_single_muzzle_effect_at_camera(void) {
    Vec3 effectPos;
    s32 spreadRange = 61;
    f32 xOffset;
    f32 zOffset;
    f32 spreadBias;
    char *cameraBase = gCamera;
    s32 zRemainder;

    effectPos = *(Vec3 *)(cameraBase + 0x24);
    xOffset = (f32)((s32)random_next() % spreadRange);
    zRemainder = (s32)random_next() % spreadRange;
    spreadBias = *(f32 *)0x2157D0;
    xOffset -= spreadBias;
    effectPos.x += xOffset;
    zOffset = (f32)zRemainder;
    zOffset -= spreadBias;
    effectPos.y += *(f32 *)0x2157D4;
    effectPos.z += zOffset;
    spawn_weapon_muzzle_effect(D_8003669C, &effectPos);
}
