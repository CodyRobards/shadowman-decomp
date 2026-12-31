extern char D_80036664[];
extern char gCamera[];
u32 random_next(void);
void spawn_weapon_muzzle_effect(char *, void *);
typedef struct { f32 x, y, z; } Vec3;

/**
 * Fires the muzzle effect for the record at D_80036664 at a target point
 * scattered randomly around the camera position: x and z get a random
 * offset in [-30, 30) (random_next() % 61 minus the centre constant),
 * y gets a fixed raise. Called through a table, not directly. The
 * float constants at 0x2157C8/0x2157CC are genuine ROM addresses.
 */
void spawn_muzzle_effect_scattered_target(void) {
    Vec3 targetPoint;
    s32 range = 61;
    f32 xOffset;
    f32 zOffset;
    f32 scatterCenter;
    char *camera = gCamera;
    s32 zRandom;

    targetPoint = *(Vec3 *)(camera + 0x24);
    xOffset = (f32)((s32)random_next() % range);
    zRandom = (s32)random_next() % range;
    scatterCenter = *(f32 *)0x2157C8;
    xOffset -= scatterCenter;
    targetPoint.x += xOffset;
    zOffset = (f32)zRandom;
    zOffset -= scatterCenter;
    targetPoint.y += *(f32 *)0x2157CC;
    targetPoint.z += zOffset;
    spawn_weapon_muzzle_effect(D_80036664, &targetPoint);
}
