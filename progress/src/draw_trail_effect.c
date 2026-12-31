typedef struct { f32 x, y, z; } Vec3f;
typedef struct { f32 x, y, z, w; } Vec4f;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 r, g, b, a; } Vtx;
typedef struct { s32 count; u8 pad4[0x1C]; Vec3f **points; } Trail;
typedef struct { u8 pad0[0x30]; s32 image; u8 width; u8 height; } Texture;
typedef struct {
    u8 pad0[0xC];
    Trail *trail;
    u8 pad10[0x1C];
    f32 lifeMax;
    f32 life;
    u8 pad34[0x20];
    Vec3f origin;
    u8 pad60[0xC];
    u8 rotation[0x1C];
    f32 height;
} Effect;
typedef struct {
    u8 pad00[0x18];
    Vec3f offset;
    Vec3f origin;
    f32 scale;
    u8 transform[0x30];
    s32 texture;
    s32 zero68;
    s32 zero6C;
    u8 alpha;
    u8 pad71[0xF];
    s32 displayList;
    u8 pad84[8];
} Draw;
void *alloc_vertices(s32);
s32 emit_textured_strip(void *, u32, s32, void *, void *);
void set_model_color(s32, s32, s32, s32);
void draw_object(void *, s32, s32, s32);
s32 acquire_object(s32);
s32 get_model(s32, f32);
void build_direction_matrix(void *, void *);
f32 compute_life_scale(void *, f32, f32);
extern Texture *gLoadedObject;
extern s32 D_8002C7A4;

/**
 * Draws a trail/ribbon effect: first a life-scaled, alpha-faded glowing model (model 0x16), then a
 * textured ribbon strip built from the trail buffer's two edge point histories relative to the effect
 * origin, with UVs scrolling along its length and vertex colours fading from the head (bright blue) to
 * the tail (black). The strip is emitted through emit_textured_strip.
 */
void draw_trail_effect(Effect *effect) {
    Draw draw;
    Vec4f p0;
    Vec4f p1;
    Vtx *ribbonVerts;
    Vtx *v;
    Vtx *q;
    Trail *trail;
    s32 segments;
    u32 quad;
    u32 count;
    u8 alpha;
    u8 r, g, b;
    u8 dr, dg, db;
    u8 r0, g0, r1, g1, b1;
    f32 t;
    f32 dt;

    draw.displayList = acquire_object(D_8002C7A4);
    if (draw.displayList == 0) {
        return;
    }
    ribbonVerts = alloc_vertices(0x258);
    if (ribbonVerts == NULL) {
        return;
    }
    draw.origin = effect->origin;
    draw.texture = get_model(0x16, 0.0f);
    draw.offset.z = 0.0f;
    draw.offset.x = 0.0f;
    draw.offset.y = effect->height;
    draw.zero6C = 0;
    draw.zero68 = 0;
    draw.alpha = 0xFF;
    draw.scale = compute_life_scale(effect, 1.0f, 0.95f);
    build_direction_matrix(effect->rotation, draw.transform);
    alpha = effect->life / effect->lifeMax * 230.0f;
    if (alpha != 0) {
        set_model_color(alpha, alpha, alpha, alpha);
        draw_object(&draw, 6, 0x46, -1);
    }
    gLoadedObject = (Texture *)acquire_object(0xC);
    if (gLoadedObject == NULL) {
        return;
    }
    trail = effect->trail;
    if (trail == NULL) {
        return;
    }
    segments = trail->count - 1;
    if (segments <= 0) {
        return;
    }
    p0.x = trail->points[0][0].x - effect->origin.x;
    p0.y = trail->points[0][0].y - effect->origin.y;
    p0.z = trail->points[0][0].z - effect->origin.z;
    p1.x = trail->points[1][0].x - effect->origin.x;
    p1.y = trail->points[1][0].y - effect->origin.y;
    p1.z = trail->points[1][0].z - effect->origin.z;
    count = 0;
    for (quad = 0; quad < segments; quad++, count += 4) {
        ribbonVerts[count].x = p0.x;
        ribbonVerts[count].y = p0.y;
        ribbonVerts[count].z = p0.z;
        ribbonVerts[count + 1].x = p1.x;
        ribbonVerts[count + 1].y = p1.y;
        ribbonVerts[count + 1].z = p1.z;
        p0.x = trail->points[0][quad + 1].x - effect->origin.x;
        p0.y = trail->points[0][quad + 1].y - effect->origin.y;
        p0.z = trail->points[0][quad + 1].z - effect->origin.z;
        p1.x = trail->points[1][quad + 1].x - effect->origin.x;
        p1.y = trail->points[1][quad + 1].y - effect->origin.y;
        p1.z = trail->points[1][quad + 1].z - effect->origin.z;
        ribbonVerts[count + 2].x = p1.x;
        ribbonVerts[count + 2].y = p1.y;
        ribbonVerts[count + 2].z = p1.z;
        ribbonVerts[count + 3].x = p0.x;
        ribbonVerts[count + 3].y = p0.y;
        ribbonVerts[count + 3].z = p0.z;
    }
    t = 0.0f;
    dt = 0.2f;
    r = effect->life / effect->lifeMax * 78.5f;
    g = effect->life / effect->lifeMax * 127.5f;
    b = effect->life / effect->lifeMax * 180.0f;
    dr = r / segments;
    dg = g / segments;
    db = b / segments;
    g0 = 0;
    r0 = 0;
    r1 = r;
    g1 = g;
    b1 = b;
    for (quad = 0; quad < count; quad += 4) {
        if (quad == 1) {
            r0 = r;
            g0 = g;
            b1 = b;
        }
        ribbonVerts[quad].flag = 0;
        ribbonVerts[quad].s = 0;
        ribbonVerts[quad].t = (s32)(t * gLoadedObject->height) << 6;
        ribbonVerts[quad].r = 0;
        ribbonVerts[quad].g = r0;
        ribbonVerts[quad].b = g0;
        ribbonVerts[quad].a = b1;
        ribbonVerts[quad + 1].flag = 0;
        ribbonVerts[quad + 1].s = gLoadedObject->width << 6;
        ribbonVerts[quad + 1].t = (s32)(t * gLoadedObject->height) << 6;
        ribbonVerts[quad + 1].r = 0;
        ribbonVerts[quad + 1].g = r0;
        ribbonVerts[quad + 1].b = g0;
        ribbonVerts[quad + 1].a = b1;
        t += dt;
        if (quad == trail->count - 2) {
            g1 = 0;
            r1 = 0;
            b1 = 0;
        }
        ribbonVerts[quad + 2].flag = 0;
        ribbonVerts[quad + 2].s = gLoadedObject->width << 6;
        ribbonVerts[quad + 2].t = (s32)(t * gLoadedObject->height) << 6;
        ribbonVerts[quad + 2].r = 0;
        ribbonVerts[quad + 2].g = r1;
        ribbonVerts[quad + 2].b = g1;
        ribbonVerts[quad + 2].a = b1;
        ribbonVerts[quad + 3].flag = 0;
        ribbonVerts[quad + 3].s = 0;
        ribbonVerts[quad + 3].t = (s32)(t * gLoadedObject->height) << 6;
        ribbonVerts[quad + 3].r = 0;
        ribbonVerts[quad + 3].g = r1;
        ribbonVerts[quad + 3].b = g1;
        ribbonVerts[quad + 3].a = b1;
        r -= dr;
        g -= dg;
        b -= db;
    }
    emit_textured_strip(ribbonVerts, count, 4, &gLoadedObject->image, &effect->origin);
}
