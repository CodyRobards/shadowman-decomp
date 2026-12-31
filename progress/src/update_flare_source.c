/* 3-float vector. */
typedef struct {
    f32 x, y, z;
} FlareVec3;

/* Flare light source, overlaid on the game objects update_flare_source walks. */
typedef struct {
    FlareVec3 pos;
    u8 pad0C[0x40];
    f32 size;
    u8 pad50[4];
    f32 brightness;
    u8 pad58[4];
    f32 timer;
    u8 pad60[8];
    u8 red, green, blue;
    u8 pad6B[8];
    s8 visible;
} FlareSource;

/* View and projection state the flares are transformed and projected with. */
typedef struct {
    FlareVec3 pos;
    u8 pad0C[0x30];
    f32 view[12];
    u8 pad6C[0x60];
    f32 scaleX;
    u8 padD0[4];
    f32 scaleY;
    u8 padD8[8];
    f32 centerX, centerY;
} FlareCamera;

/* One slot of gFlareEntries: view-space direction, depth and screen position. */
typedef struct {
    FlareVec3 view;
    f32 distanceSq;
    FlareVec3 screen;
    f32 weight;
    FlareSource *source;
} FlareEntry;

extern FlareCamera *gView;
extern s32 gLoadedObject;
extern u32 gFlareCount;
extern FlareEntry *gFlareEntries;
extern s32 gFrameTicks;

s32 point_hits_box_list(FlareVec3 *, f32, s32);
s32 acquire_object(s32);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

static inline void transform(f32 *out, f32 *in, f32 *m) {
    f32 x = in[0], y = in[1], z = in[2];
    out[0] = x * m[0] + y * m[1] + z * m[2] + m[9];
    out[1] = x * m[3] + y * m[4] + z * m[5] + m[10];
    out[2] = x * m[6] + y * m[7] + z * m[8] + m[11];
}
static inline void project(f32 *out, f32 *in) {
    f32 s;
    if (in[2] <= 0.0f) s = 1.0f; else s = 1.0f / in[2];
    out[0] = in[0] * gView->scaleX * s + gView->centerX;
    out[1] = in[1] * gView->scaleY * s + gView->centerY;
    out[2] = s;
}
static inline void copy(f32 *out, f32 *in) { out[0] = in[0]; out[1] = in[1]; out[2] = in[2]; }
static inline f32 lengthSq(f32 *v) { return v[0] * v[0] + v[1] * v[1] + v[2] * v[2]; }
static inline void add_flare_entry(f32 *v, f32 *s, FlareSource *source) {
    gFlareEntries[gFlareCount].view.x = v[0];
    gFlareEntries[gFlareCount].view.y = v[1];
    gFlareEntries[gFlareCount].view.z = v[2];
    gFlareEntries[gFlareCount].distanceSq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    gFlareEntries[gFlareCount].screen.x = s[0];
    gFlareEntries[gFlareCount].screen.y = s[1];
    gFlareEntries[gFlareCount].screen.z = s[2];
    gFlareEntries[gFlareCount].weight = 1.0f;
    gFlareEntries[gFlareCount].source = source;
    gFlareCount++;
}
/**
 * Updates one flare light source for the frame: ticks its timer, re-runs the
 * visibility test every 8 ticks, fades brightness in or out with gFrameTicks,
 * appends the flare to gFlareEntries while it is bright, and spawns its sprite
 * with a distance-based alpha whenever it is visible or lit.
 */
void update_flare_source(FlareSource *source) {
    FlareVec3 pos;
    FlareVec3 cameraPos;
    FlareVec3 viewPos;
    FlareVec3 screen;
    FlareEntry *entry;
    f32 dist;
    u32 alpha;

    pos = source->pos;
    cameraPos = gView->pos;
    source->timer -= 1.0f;
    if (gFlareCount < 50) {
        if (source->timer <= 0.0f) {
            source->timer = 8.0f;
            source->visible = point_hits_box_list(&pos, 170.0f, 7) != 0;
        }
        if (source->brightness != 0.0f || source->visible != 0) {
            transform(&viewPos.x, &source->pos.x, gView->view);
            project(&screen.x, &viewPos.x);
            add_flare_entry(&viewPos.x, &screen.x, source);
        }
    } else {
        source->visible = 0;
    }
    if (source->visible == 0) {
        if (gFrameTicks < source->brightness) {
            source->brightness -= gFrameTicks;
        } else {
            source->brightness = 0.0f;
        }
    } else {
        source->brightness += gFrameTicks;
        if (source->brightness >= 4.0f) {
            source->brightness = 4.0f;
        }
    }
    if (source->visible != 0 || source->brightness != 0.0f) {
        gLoadedObject = acquire_object(7);
        if (gLoadedObject != 0) {
            pos.x -= gView->pos.x;
            pos.y -= gView->pos.y;
            pos.z -= gView->pos.z;
            dist = pos.x * pos.x + pos.y * pos.y + pos.z * pos.z;
            if (!(dist < 40000.0f)) {
                if (dist > 640000.0f) {
                    dist = 640000.0f;
                }
                dist -= 40000.0f;
                dist *= 1.6666667e-06f;
                alpha = dist * 255.0f;
                spawn_sprite(source->pos.x, source->pos.y, source->pos.z, 1.0f, 1.0f,
                              source->size * source->brightness * 0.25f,
                              source->red, source->green, source->blue,
                              alpha & 0xFF, gLoadedObject);
            }
        }
    }
}
