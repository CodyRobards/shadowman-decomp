typedef struct { f32 x; f32 y; f32 z; } Vec3;
extern struct { u8 pad[0x24]; Vec3 v; } gCamera;
extern char D_800355D0[];
extern char D_80035608[];
s32 random_next(void);
void spawn_weapon_muzzle_effect(void *effectDef, void *pos);

/**
 * Spawns two muzzle effects at the camera position, each jittered by a
 * random offset (random_next() % 61 minus a bias on x/z, plus a fixed
 * height offset on y), using two different effect definitions.
 */
void spawn_muzzle_effects_at_camera(void) {
    Vec3 effectPos;
    f32 randX;
    f32 randZ;
    f32 spreadBias;
    f32 heightOffset;
    s32 randModulus;
    f32 zOffset;
    f32 centerY;

    randModulus = 61;

    effectPos = gCamera.v;
    randX = (f32)((s32)random_next() % randModulus);
    randZ = (f32)((s32)random_next() % randModulus);
    spreadBias = *(f32 *)0x21527C;
    centerY = effectPos.y;
    randX -= spreadBias;
    heightOffset = *(f32 *)0x215280;
    zOffset = randZ - spreadBias;
    effectPos.x += randX;
    effectPos.y = centerY + heightOffset;
    effectPos.z += zOffset;
    spawn_weapon_muzzle_effect(D_800355D0, &effectPos);

    effectPos = gCamera.v;
    randX = (f32)((s32)random_next() % randModulus);
    randZ = (f32)((s32)random_next() % randModulus);
    randX -= spreadBias;
    effectPos.x += randX;
    effectPos.y += heightOffset;
    randZ -= spreadBias;
    effectPos.z += randZ;
    spawn_weapon_muzzle_effect(D_80035608, &effectPos);
}
