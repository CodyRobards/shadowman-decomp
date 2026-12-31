typedef struct { u8 pad0[0x12]; u16 radius; } BodyInfo;
typedef struct { f32 x, y, z; u8 padC[0x58]; BodyInfo *info; } Actor;
extern Actor *gBody;
void *set_mem(void *, int, unsigned int);
f32 random_scaled(f32);
f32 random_offset(f32);
void *spawn_effect(s32, void *, void *, f32, f32, s32);

/**
 * Spawns effects around the current body: one type-3 effect at the body's position, then eight type-15
 * effects at positions randomly offset within the body's info radius on each axis. All effects get
 * zero velocity.
 */
void spawn_effects_around_body(void) {
    f32 zeroVelocity[3];
    f32 effectPos[3];
    s32 index;

    set_mem(zeroVelocity, 0, 0xC);
    spawn_effect(3, gBody, zeroVelocity, random_scaled(16.0f) + 4.0f, random_scaled(0.125f) + 0.1f, 1);
    for (index = 0; index < 8; index++) {
        effectPos[0] = gBody->x + random_offset(gBody->info->radius);
        effectPos[1] = gBody->y + random_offset(gBody->info->radius);
        effectPos[2] = gBody->z + random_offset(gBody->info->radius);
        spawn_effect(15, effectPos, zeroVelocity, random_scaled(4.0f) + 3.0f, random_scaled(0.2f) + 0.2f, 1);
    }
}
