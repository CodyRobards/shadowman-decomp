typedef struct { u8 pad0[0x1C]; f32 yaw; u8 pad20[4]; EffectVec pos; u8 pad30[4]; u8 rotationMatrix[4]; } Obj;
s32 random_next();
f32 yaw_between_points(EffectVec *, EffectVec *);
void transform_vector(f32, f32, f32, EffectVec *, void *);
void turn_body_yaw(f32);
void spawn_spin_particle(EffectVec *, EffectVec *, EffectVec *, s32, f32, f32, s32);
void spawn_effect_at(EffectVec *, EffectVec *, void *, s32, s32, s32);
extern char D_217B6C[];
extern Obj *gBody;
extern Obj gCamera;
extern u8 *gActor;

/**
 * Spawns a spinning particle and an effect at a point offset from the
 * actor's body by (xOffset, -yDrop, zOffset) in body space. The body yaw
 * is nudged before and after. The effect direction points from the body
 * toward the camera (with random jitter) when the normalised yaw
 * difference to the camera falls in the configured window, otherwise it
 * is the body's transformed -200 Z direction. Called repeatedly by the
 * actor update while its burst timer runs.
 */
void spawn_actor_effect_toward_camera(f32 xOffset, f32 yDrop, f32 zOffset) {
    EffectVec effectDir;
    EffectVec cameraPos;
    EffectVec zeroVelocity;
    EffectVec spawnPos;
    EffectVec spin;
    f32 zeroF;
    f32 yawDiff;
    f32 jitterX;
    s32 rollMod = 20;
    s32 jitterRollX;
    s32 jitterRollY;

    turn_body_yaw(*(f32 *)0x2144D8);
    *(s32 *)&spin.x = 0;
    *(s32 *)&spin.z = 0;
    spin.y = gBody->yaw - *(f32 *)0x2144DC;
    zeroF = spin.x;
    transform_vector(xOffset, zeroF, zOffset, &spawnPos, gBody->rotationMatrix);
    spawnPos.x += gBody->pos.x;
    spawnPos.y += gBody->pos.y - yDrop;
    spawnPos.z += gBody->pos.z;
    zeroVelocity.x = zeroF;
    zeroVelocity.y = zeroF;
    zeroVelocity.z = zeroF;
    spawn_spin_particle(&spawnPos, &zeroVelocity, &spin, 0x14, *(f32 *)0x2144E0, *(f32 *)0x2144E0, 0);
    cameraPos.x = gCamera.pos.x;
    cameraPos.y = gCamera.pos.y;
    cameraPos.z = gCamera.pos.z;
    random_next();
    random_next();
    yawDiff = gBody->yaw - yaw_between_points(&cameraPos, &gBody->pos);
    if (yawDiff < zeroF) {
        yawDiff += *(f32 *)0x2144E4;
    }
    if (*(f32 *)0x2144E8 < yawDiff) {
        yawDiff -= *(f32 *)0x2144E8;
    }
    do { do { if (*(f32 *)0x2144EC < yawDiff && yawDiff < *(f32 *)0x2144F0) {
        s32 rollMod = 20;
        jitterRollX = (s32)random_next() % rollMod + 1;
        jitterX = jitterRollX;
        jitterRollY = (s32)random_next() % rollMod + 1;
        jitterX -= *(f32 *)0x2144F4;
        effectDir.x = gCamera.pos.x - gBody->pos.x + jitterX;
        { f32 jitterY; jitterY = (f32)jitterRollY - *(f32 *)0x2144F4; effectDir.y = (gCamera.pos.y - gBody->pos.y) + jitterY; }
        effectDir.z = gCamera.pos.z - gBody->pos.z - jitterX;
    } else {
        transform_vector(0.0f, 0.0f, -200.0f, &effectDir, gBody->rotationMatrix);
    } } while (0); } while (0);
    spawn_effect_at(&spawnPos, &effectDir, D_217B6C, 0, 1, gActor[0x40]);
    turn_body_yaw(*(f32 *)0x2144F8);
}
