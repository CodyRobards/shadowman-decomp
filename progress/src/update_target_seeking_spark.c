typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u32 color; } Vtx;
typedef struct { s32 pad; u32 count; Vec3f points[10]; } Trail;
typedef struct { s32 image; u8 width; u8 height; } Texture;
typedef struct {
    Vec3f pos;
    Vec3f target;
    Vec3f vel;
    u8 pad24[0x20];
    Trail *trail;
    u8 pad48[8];
    f32 unk50;
    f32 life;
} Spark;
typedef struct { u8 pad0[0x14]; f32 dt; } GameState;
void *alloc_vertices(s32);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, Texture *);
s32 emit_textured_strip(void *, u32, s32, void *, void *);
f32 random_offset(f32);
f32 random_scaled(f32);
f32 vec3_normalize(Vec3f *);
s32 acquire_object(s32);
void spawn_jittered_particle(Vec3f *, Vec3f *);
extern Texture *gLoadedObject;
extern Vec3f *gView;
extern GameState gEffectState;

/**
 * Updates and draws a target-seeking spark particle: while farther than 8 units from its target it
 * moves toward it at speed 8, otherwise it snaps its velocity to the remaining offset and expires its
 * life; each frame it sheds two jittered particles behind it, draws its head sprite, and shifts a
 * 10-point randomly jittered trail that is drawn as a fixed-width pink strip relative to the view
 * position.
 */
void update_target_seeking_spark(Spark *spark) {
    Vec3f targetDelta;
    Vec3f pos;
    Vec3f vel;
    Vec3f corner0;
    Vec3f corner1;
    Trail *trail = spark->trail;
    Vtx *trailVerts;
    s32 count;
    s32 i;
    Texture *headTexture;

    targetDelta.x = spark->target.x - spark->pos.x;
    targetDelta.y = spark->target.y - spark->pos.y;
    targetDelta.z = spark->target.z - spark->pos.z;
    if (sqrtf(targetDelta.x * targetDelta.x + targetDelta.y * targetDelta.y + targetDelta.z * targetDelta.z) >= 8.0f) {
        vec3_normalize(&targetDelta);
        spark->vel.x = targetDelta.x * 8.0f;
        spark->vel.y = targetDelta.y * 8.0f;
        spark->vel.z = targetDelta.z * 8.0f;
    } else {
        spark->life = spark->unk50 = 0.0f;
        spark->vel.x = spark->target.x - spark->pos.x;
        spark->vel.y = spark->target.y - spark->pos.y;
        spark->vel.z = spark->target.z - spark->pos.z;
    }
    spark->pos.x += spark->vel.x * gEffectState.dt;
    spark->pos.y += spark->vel.y * gEffectState.dt;
    spark->pos.z += spark->vel.z * gEffectState.dt;
    for (i = 2; i != 0; i--) {
        vel.x = spark->vel.x * random_scaled(2.0f) * -0.25f;
        vel.y = spark->vel.y * random_scaled(2.0f) * -0.25f;
        vel.z = spark->vel.z * random_scaled(2.0f) * -0.25f;
        pos.x = spark->pos.x + random_offset(3.0f);
        pos.y = spark->pos.y + random_offset(3.0f);
        pos.z = spark->pos.z + random_offset(3.0f);
        spawn_jittered_particle(&pos, &vel);
    }
    spark->life -= gEffectState.dt;
    if (spark->life <= 0.0f) {
        spark->life = 0.0f;
    }
    headTexture = (Texture *)acquire_object(0x17);
    gLoadedObject = headTexture;
    if (headTexture != NULL) {
        spawn_sprite(spark->pos.x, spark->pos.y, spark->pos.z, 2.0f, 2.0f, 8.0f, 0xFF, 0xFF, 0xFF, 0xFF, headTexture);
    }
    if (trail != NULL) {
        trail->count++;
        if (trail->count >= 10) {
            trail->count = 10;
        }
        for (i = trail->count - 1; i > 0; i--) {
            trail->points[i].x = trail->points[i - 1].x + random_offset(8.0f);
            trail->points[i].y = trail->points[i - 1].y + random_offset(8.0f);
            trail->points[i].z = trail->points[i - 1].z + random_offset(8.0f);
        }
        trail->points[0] = spark->pos;
        if (trail->count >= 2) {
            gLoadedObject = (Texture *)acquire_object(0x18);
            if (gLoadedObject != NULL) {
                trailVerts = alloc_vertices((trail->count - 1) * 4);
                if (trailVerts != NULL) {
                    corner0 = corner1 = trail->points[0];
                    corner0.x += 20.0f;
                    corner0.y += 20.0f;
                    corner0.z += 20.0f;
                    corner1.x -= 20.0f;
                    corner1.y -= 20.0f;
                    corner1.z -= 20.0f;
                    count = 0;
                    for (i = 1; i < trail->count; i++, count += 4) {
                        trailVerts[count].x = corner0.x - gView->x;
                        trailVerts[count].y = corner0.y - gView->y;
                        trailVerts[count].z = corner0.z - gView->z;
                        trailVerts[count + 1].x = corner1.x - gView->x;
                        trailVerts[count + 1].y = corner1.y - gView->y;
                        trailVerts[count + 1].z = corner1.z - gView->z;
                        corner0 = corner1 = trail->points[i];
                        corner0.x += 20.0f;
                        corner0.y += 20.0f;
                        corner0.z += 20.0f;
                        corner1.x -= 20.0f;
                        corner1.y -= 20.0f;
                        corner1.z -= 20.0f;
                        trailVerts[count + 2].x = corner1.x - gView->x;
                        trailVerts[count + 2].y = corner1.y - gView->y;
                        trailVerts[count + 2].z = corner1.z - gView->z;
                        trailVerts[count + 3].x = corner0.x - gView->x;
                        trailVerts[count + 3].y = corner0.y - gView->y;
                        trailVerts[count + 3].z = corner0.z - gView->z;
                    }
                    for (i = 0; i < count; i += 4) {
                        trailVerts[i].flag = 0;
                        trailVerts[i].s = 0;
                        trailVerts[i].t = 0;
                        trailVerts[i].color = 0xE39693FF;
                        trailVerts[i + 1].flag = 0;
                        trailVerts[i + 1].s = (s32)(f32)gLoadedObject->width << 6;
                        trailVerts[i + 1].t = 0;
                        trailVerts[i + 1].color = 0xE39693FF;
                        trailVerts[i + 2].flag = 0;
                        trailVerts[i + 2].s = (s32)(f32)gLoadedObject->width << 6;
                        trailVerts[i + 2].t = (s32)(f32)gLoadedObject->height << 6;
                        trailVerts[i + 2].color = 0xE39693FF;
                        trailVerts[i + 3].flag = 0;
                        trailVerts[i + 3].s = 0;
                        trailVerts[i + 3].t = (s32)(f32)gLoadedObject->height << 6;
                        trailVerts[i + 3].color = 0xE39693FF;
                    }
                    emit_textured_strip(trailVerts, count, 4, gLoadedObject, NULL);
                }
            }
        }
    }
}
