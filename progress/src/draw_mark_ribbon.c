typedef struct { f32 x, y, z; } Vec3_D250;
typedef struct { Vec3_D250 p; f32 w; } Mark_D250;
typedef struct { u8 r, g, b, a; } Color_D250;
typedef struct { u8 pad0[0xB]; u8 paused; u8 padC[8]; f32 dt; } State_D250;

extern u8 *gLoadedObject;
extern u32 gMarkCount;
extern Mark_D250 gMarks[2][30];
extern State_D250 gEffectState;
u8 *alloc_vertices(s32);
void queue_primitive(u8 *, s32, s32, u8, u8, u8 *);
void set_vertex(u8 *, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, u8 *);
u8 *acquire_object(s32);

/**
 * Draws the fading ribbon trail: for each pair of consecutive marks it emits one textured quad whose
 * corners are the two mark rows, colours it with the orange-to-yellow gradient running along the trail,
 * and sets its alpha from the mark's remaining life. Each quad goes into a fresh vertex buffer that is
 * queued for rendering, then both marks' life decays by half the frame delta while the game is not paused.
 */
void draw_mark_ribbon(void)
{
    struct { u32 color; u32 pad[3]; } alpha;
    Vec3_D250 points[4];
    Color_D250 colors[4];
    f32 u[4];
    f32 v[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
    Color_D250 start = { 245, 68, 6, 0 };
    Color_D250 end = { 255, 210, 0, 0 };
    s32 r, g, b;
    f32 red, green, blue;
    f32 du, dr, dg, db;
    f32 tex = 0.0f;
    f32 w;
    f32 nextTex, nextRed, nextGreen, nextBlue;
    u32 i, j;
    u8 done = 0;
    u8 *vtx;

    red = start.r;
    green = start.g;
    blue = start.b;
    if (gMarkCount == 0) {
        return;
    }
    gLoadedObject = acquire_object(12);
    du = 0.06666667f;
    dr = (end.r - start.r) * 0.033333335f;
    dg = (end.g - start.g) * 0.033333335f;
    db = (end.b - start.b) * 0.033333335f;
    for (i = 0; !done; i++) {
        if (i >= gMarkCount - 1) {
            done = 1;
            continue;
        }
        w = gMarks[0][i].w;
        if (w <= 0.0f && gMarks[0][i + 1].w <= 0.0f) {
            continue;
        }
        r = red;
        g = green;
        b = blue;
        points[0] = gMarks[0][i].p;
        points[1] = gMarks[1][i].p;
        points[2] = gMarks[1][i + 1].p;
        points[3] = gMarks[0][i + 1].p;
        nextTex = tex + du;
        nextRed = red + dr;
        nextGreen = green + dg;
        nextBlue = blue + db;
        u[0] = tex;
        u[1] = tex;
        u[2] = nextTex;
        u[3] = nextTex;
        colors[0].r = ((u8 *)&r)[3];
        colors[0].g = ((u8 *)&g)[3];
        colors[0].b = ((u8 *)&b)[3];
        red = nextRed; r = nextRed;
        green = nextGreen; g = nextGreen;
        blue = nextBlue; b = nextBlue;
        colors[3].r = ((u8 *)&r)[3];
        colors[3].g = ((u8 *)&g)[3];
        colors[3].b = ((u8 *)&b)[3];
        tex = nextTex;
        colors[1] = colors[0];
        colors[2] = colors[3];
        /* Alpha of this segment: life runs 0..25, so 10.2 scales it to 0..255. */
        alpha.color = w * 10.2f;
        vtx = alloc_vertices(4);
        if (vtx == NULL) {
            return;
        }
        for (j = 0; j < 4; j++) {
            set_vertex(vtx + j * 0x10, points[j].x, points[j].y, points[j].z, 0, u[j], v[j], colors[j].r, colors[j].g, colors[j].b, ((u8 *)&alpha.color)[3], gLoadedObject + 0x10);
        }
        if (gLoadedObject != NULL) {
            queue_primitive(vtx, 0, 0, 4, 0, gLoadedObject + 0x10);
        }
        if (gEffectState.paused == 0) {
            if (gMarks[0][i].w > 0.0f) {
                gMarks[0][i].w -= gEffectState.dt * 0.5f;
            }
            if (gMarks[1][i].w > 0.0f) {
                gMarks[1][i].w -= gEffectState.dt * 0.5f;
            }
            if (gMarks[0][i].w < 0.0f) {
                gMarks[0][i].w = 0.0f;
            }
            if (gMarks[1][i].w < 0.0f) {
                gMarks[1][i].w = 0.0f;
            }
        }
    }
}
