typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 r, g, b, a; } Vtx;
typedef struct { s32 head; u32 count; Vec3f points[15]; } Trail;
typedef struct { s32 image; u8 width; u8 height; } Texture;
typedef struct {
    Vec3f pos;
    Vec3f target;
    Vec3f vel;
    u8 pad24[0x20];
    Trail *trail;
    u8 pad48[8];
    f32 lifeMax;
    f32 life;
    u8 pad58[0x14];
    s32 bone;
} Spark;
typedef struct { u8 pad0[0x14]; f32 dt; } GameState;
void *alloc_vertices(s32);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, Texture *);
s32 emit_textured_strip(void *, u32, s32, void *, void *);
void transform_motion_point(void *, s32, Vec3f *, Vec3f *);
s32 acquire_object(s32);
extern Texture *gLoadedObject;
extern Vec3f gParticleVelBase;
extern Texture D_80036B9C;
extern u8 gCameraMotion[];
extern GameState gEffectState;

/**
 * Updates and draws one spark particle: steers its velocity toward the camera-motion target point and
 * integrates/damps it, draws a head sprite (texture acquired as object 0x17), then records the new
 * position in its 15-point ring-buffer trail and draws the trail as a growing, fading pink textured
 * strip (object 0x18, alpha from life/lifeMax).
 */
void update_spark_particle_trail(Spark *spark) {
    Vec3f pos;
    Vec3f unusedTarget;
    Vec3f corner0;
    Vec3f corner1;
    Trail *trail;
    Texture *headTexture;
    Vtx *trailVerts;
    s32 count;
    s32 head;
    u32 i;
    u32 tailAlpha;
    u32 headAlpha;
    f32 trailHalfSize;
    f32 trailSizeStep;
    f32 currentAlpha;
    f32 life;
    f32 alphaStep;

    transform_motion_point(gCameraMotion, spark->bone, &gParticleVelBase, &pos);
    spark->vel.x += (pos.x - spark->pos.x) * 0.012f * gEffectState.dt;
    spark->vel.y += (pos.y - spark->pos.y) * 0.012f * gEffectState.dt;
    spark->vel.z += (pos.z - spark->pos.z) * 0.012f * gEffectState.dt;
    spark->pos.x += spark->vel.x * gEffectState.dt;
    spark->pos.y += spark->vel.y * gEffectState.dt;
    spark->pos.z += spark->vel.z * gEffectState.dt;
    spark->life -= gEffectState.dt;
    if (spark->life <= 0.0f) {
        spark->life = 0.0f;
    }
    spark->vel.x *= 0.85f / gEffectState.dt;
    spark->vel.y *= 0.85f / gEffectState.dt;
    spark->vel.z *= 0.85f / gEffectState.dt;
    headTexture = (Texture *)acquire_object(0x17);
    gLoadedObject = headTexture;
    if (headTexture != NULL) {
        spawn_sprite(spark->pos.x, spark->pos.y, spark->pos.z, 2.0f, 2.0f, 8.0f, 0xFF, 0xFF, 0xFF, 0xFF, headTexture);
    }
    gLoadedObject = &D_80036B9C;
    trail = spark->trail;
    if (trail != NULL) {
        if (trail->head-- == 0) {
            trail->head = 14;
        }
        trail->points[trail->head] = spark->pos;
        trail->count++;
        if (trail->count >= 16) {
            trail->count = 15;
        }
        if (trail->count >= 2) {
            gLoadedObject = (Texture *)acquire_object(0x18);
            if (gLoadedObject != NULL) {
                trailVerts = alloc_vertices(trail->count * 4);
                if (trailVerts != NULL) {
                    trailHalfSize = 6.0f;
                    trailSizeStep = 6.0f / trail->count * 2.0f;
                    life = spark->life * 255.0f;
                    if (spark->lifeMax != 0.0f) {
                        tailAlpha = life / spark->lifeMax;
                    } else {
                        tailAlpha = life;
                    }
                    alphaStep = tailAlpha / trail->count;
                    currentAlpha = tailAlpha;
                    head = trail->head;
                    corner0.x = corner1.x = trail->points[head].x - spark->pos.x;
                    corner0.y = corner1.y = trail->points[head].y - spark->pos.y;
                    corner0.z = corner1.z = trail->points[head].z - spark->pos.z;
                    corner0.x += trailHalfSize;
                    corner0.y += trailHalfSize;
                    corner0.z += trailHalfSize;
                    corner1.x -= trailHalfSize;
                    corner1.y -= trailHalfSize;
                    corner1.z -= trailHalfSize;
                    count = 0;
for (i = 0; i < trail->count - 1; i++, count += 4) {
                        trailVerts[count].x = corner0.x;
                        trailVerts[count].y = corner0.y;
                        trailVerts[count].z = corner0.z;
                        trailVerts[count + 1].x = corner1.x;
                        trailVerts[count + 1].y = corner1.y;
                        trailVerts[count + 1].z = corner1.z;
                        head++;
                        if (head == 15) {
                            head = 0;
                        }
                        trailHalfSize += trailSizeStep;
                        corner0.x = corner1.x = trail->points[head].x - spark->pos.x;
                        corner0.y = corner1.y = trail->points[head].y - spark->pos.y;
                        corner0.z = corner1.z = trail->points[head].z - spark->pos.z;
                        corner0.x += trailHalfSize;
                        corner0.y += trailHalfSize;
                        corner0.z += trailHalfSize;
                        corner1.x -= trailHalfSize;
                        corner1.y -= trailHalfSize;
                        corner1.z -= trailHalfSize;
                        trailVerts[count + 2].x = corner1.x;
                        trailVerts[count + 2].y = corner1.y;
                        trailVerts[count + 2].z = corner1.z;
                        trailVerts[count + 3].x = corner0.x;
                        trailVerts[count + 3].y = corner0.y;
                        trailVerts[count + 3].z = corner0.z;
                    }
                    tailAlpha = 0;
                    headAlpha = 255;
                    for (i = 0, count = 0; i < trail->count - 1; i++, count += 4) {
                        trailVerts[count].flag = 0;
                        trailVerts[count].t = 0;
                        trailVerts[count].s = 0;
                        trailVerts[count].r = 0xE3;
                        trailVerts[count].g = 0x96;
                        trailVerts[count].b = 0x93;
                        trailVerts[count].a = tailAlpha;
                        trailVerts[count + 1].flag = 0;
                        trailVerts[count + 1].s = gLoadedObject->width << 6;
                        trailVerts[count + 1].t = 0;
                        trailVerts[count + 1].r = 0xE3;
                        trailVerts[count + 1].g = 0x96;
                        trailVerts[count + 1].b = 0x93;
                        trailVerts[count + 1].a = tailAlpha;
                        trailVerts[count + 2].flag = 0;
                        trailVerts[count + 2].s = gLoadedObject->width << 6;
                        trailVerts[count + 2].t = gLoadedObject->height << 6;
                        trailVerts[count + 2].r = 0xE3;
                        trailVerts[count + 2].g = 0x96;
                        trailVerts[count + 2].b = 0x93;
                        trailVerts[count + 2].a = headAlpha;
                        trailVerts[count + 3].flag = 0;
                        trailVerts[count + 3].s = 0;
                        trailVerts[count + 3].t = gLoadedObject->height << 6;
                        trailVerts[count + 3].r = 0xE3;
                        trailVerts[count + 3].g = 0x96;
                        trailVerts[count + 3].b = 0x93;
                        trailVerts[count + 3].a = headAlpha;
                        tailAlpha = currentAlpha;
                        currentAlpha -= alphaStep;
                        headAlpha = currentAlpha;
                    }
                    emit_textured_strip(trailVerts, count, 4, gLoadedObject, &spark->pos);
                }
            }
        }
    }
}
