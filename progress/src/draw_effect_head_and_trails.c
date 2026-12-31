typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 type; u8 pad1[3]; u8 w; u8 h; } Texture;
typedef struct {
    u8 pad00[0x18];
    Vec axis;
    Vec pos;
    f32 scale;
    u8 matrix[0x30];
    s32 image;
    s32 unk68;
    s32 unk6C;
    u8 alpha;
    u8 pad71[0xF];
    Texture *texture;
    u8 pad84[8];
} Render;
typedef struct {
    u8 pad00[0xC];
    Vec points[5][10];
    u32 counts[5];
} Trails;
typedef struct {
    u8 pad00[0xC];
    Trails *trails;
    u8 pad10[0x18];
    f32 frame, length, elapsed;
    u8 pad34[0x1C];
    u8 flags;
    u8 pad51[3];
    Vec pos;
    u8 pad60[0xC];
    u8 transform[1];
} Effect;
typedef struct { s16 x, y, z, flag, s, t; u8 r, g, b, a; } Vertex;

extern Vec gParticleVelBase;
extern Vec *gView;
extern Texture *gLoadedObject;
extern Texture *gTextureEntries;
Vertex *alloc_vertices(s32);
void emit_textured_strip(Vertex *, u32, s32, Texture *, s32);
void draw_object(void *, s32, s32, s32);
Texture *acquire_object(s32);
s32 get_model(s32, f32);
void build_direction_matrix(void *, void *);
f32 compute_life_scale(void *, f32, f32);
u8 level8_current_actor_fx_suppressed(void);

static inline u32 divide(f32 a, f32 b) {
    if (b != 0.0f) {
        a /= b;
        return a;
    }
    return a;
}

/**
 * Draws one effect: unless actor FX is suppressed on level 8, it selects the head model by animation
 * frame, scales it by remaining life and fades its alpha in over the first 40% of life (or linearly
 * when flag 4 is set), then draws each of up to five recorded trails as a width-5 textured strip whose
 * alpha fades along the trail (purple when suppressed, cyan otherwise).
 */
void draw_effect_head_and_trails(Effect *effect) {
    Trails *trails = effect->trails;
    Render render;
    Vec high;
    Vec low;
    Vertex *verts;
    u32 i, j, n;
    s32 red, green, blue;
    f32 intensity, step;
    u32 alpha0, alpha1;

    if (!level8_current_actor_fx_suppressed()) {
        gLoadedObject = gTextureEntries;
        if (gLoadedObject != 0) {
            switch ((u32)effect->frame) {
            case 0:
                render.image = get_model(2, 0.0f);
                break;
            case 1:
            case 2:
            case 3:
                render.image = get_model(2, 1.0f);
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                render.image = get_model(2, 2.0f);
                break;
            case 8:
            case 9:
            case 10:
                render.image = get_model(2, 3.0f);
                break;
            }
            render.texture = acquire_object(6);
            if (render.texture != 0) {
                render.pos = effect->pos;
                render.axis = gParticleVelBase;
                render.unk6C = 0;
                render.unk68 = 0;
                render.scale = compute_life_scale(effect, effect->frame * 0.125f + 0.5f, 0.4f);
                if (effect->flags & 4) {
                    render.alpha = divide(effect->elapsed * 254.0f, effect->length);
                } else if (effect->elapsed < effect->length * 0.4f) {
                    render.alpha = divide(effect->elapsed * 255.0f, effect->length * 0.4f);
                } else {
                    render.alpha = 254;
                }
                build_direction_matrix(effect->transform, render.matrix);
                draw_object(&render, 2, 6, -1);
            }
        }
    }
    if (trails == 0) return;
    gLoadedObject = acquire_object(0x18);
    if (gLoadedObject == 0) return;
    if (level8_current_actor_fx_suppressed() == 1) {
        red = 0x4A;
        green = 0xF;
        blue = 0x80;
    } else {
        red = 8;
        green = 0xFF;
        blue = 0xD2;
    }
    for (i = 0; i < 5; i++) {
        if (trails->counts[i] < 2) continue;
        verts = alloc_vertices((trails->counts[i] - 1) * 4);
        if (verts == 0) return;
        low = trails->points[i][0];
        high = low;
        high.x += 5.0f;
        high.y += 5.0f;
        high.z += 5.0f;
        low.x -= 5.0f;
        low.y -= 5.0f;
        low.z -= 5.0f;
        n = 0;
        for (j = 0; j < trails->counts[i] - 1; j++) {
            verts[n].x = high.x - gView->x;
            verts[n].y = high.y - gView->y;
            verts[n].z = high.z - gView->z;
            verts[n + 1].x = low.x - gView->x;
            verts[n + 1].y = low.y - gView->y;
            verts[n + 1].z = low.z - gView->z;
            low = trails->points[i][j + 1];
            high = low;
            high.x += 5.0f;
            high.y += 5.0f;
            high.z += 5.0f;
            low.x -= 5.0f;
            low.y -= 5.0f;
            low.z -= 5.0f;
            verts[n + 2].x = low.x - gView->x;
            verts[n + 2].y = low.y - gView->y;
            verts[n + 2].z = low.z - gView->z;
            verts[n + 3].x = high.x - gView->x;
            verts[n + 3].y = high.y - gView->y;
            verts[n + 3].z = high.z - gView->z;
            n += 4;
        }
        intensity = effect->elapsed / effect->length * 255.0f;
        step = intensity / trails->counts[i];
        alpha0 = 0;
        alpha1 = 255;
        for (j = 0; j < n; j += 4) {
            verts[j].flag = 0;
            verts[j].t = 0;
            verts[j].s = 0;
            verts[j].r = red;
            verts[j].g = green;
            verts[j].b = blue;
            verts[j].a = alpha0;
            verts[j + 1].flag = 0;
            verts[j + 1].s = gLoadedObject->w << 6;
            verts[j + 1].t = 0;
            verts[j + 1].r = red;
            verts[j + 1].g = green;
            verts[j + 1].b = blue;
            verts[j + 1].a = alpha0;
            verts[j + 2].flag = 0;
            verts[j + 2].s = gLoadedObject->w << 6;
            verts[j + 2].t = gLoadedObject->h << 6;
            verts[j + 2].r = red;
            verts[j + 2].g = green;
            verts[j + 2].b = blue;
            verts[j + 2].a = alpha1;
            verts[j + 3].flag = 0;
            verts[j + 3].s = 0;
            verts[j + 3].t = gLoadedObject->h << 6;
            verts[j + 3].r = red;
            verts[j + 3].g = green;
            verts[j + 3].b = blue;
            verts[j + 3].a = alpha1;
            alpha0 = (u32)intensity;
            intensity -= step;
            alpha1 = (u32)intensity;
        }
        emit_textured_strip(verts, n, 4, gLoadedObject, 0);
    }
}
