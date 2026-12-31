typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x14]; f32 unk14; u8 pad18[0x80]; } State;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } VtxB808;
typedef struct { u8 pad0[0x10]; } TexB808;
typedef struct { u8 pad0[0x3C]; f32 mtx[9]; } CamB808;

f32 math_sin(f32);
VtxB808 *alloc_vertices(s32);
void fill_vertex_record(VtxB808 *, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, TexB808 *);
void emit_textured_strip(VtxB808 *, s32, s32, TexB808 *, Vec3 *);
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
void copy_matrix_3x4(f32 *, f32 *);
TexB808 *acquireObject(s32);
extern TexB808 *gLoadedObject;
extern f32 D_8002D330[];
extern CamB808 *gView;
extern State gEffectState;
extern f32 gMenuWaveHeights[4][32];
extern f32 gMenuWavePhases[4][32];
extern f32 gMenuWaveSpeeds[4][32];

void draw_menu_wave_overlay(u8 alpha)
{
    Vec3 top0;
    Vec3 bot0;
    Vec3 top1;
    Vec3 bot1;
    Vec3 cur;
    Vec3 next;
    Vec3 origin;
    s32 row;
    s32 i;
    s32 nv;
    s32 n = 32;
    u8 shade;
    u8 shadeStep;
    f32 last;
    f32 width;
    f32 v;
    f32 v1;
    VtxB808 *verts;
    f32 step = 0.125f;
    f32 span = 255.0f;
    f32 h = 24.0f;

    gLoadedObject = acquireObject(0x4A);
    push_view_matrix(gView->mtx);
    copy_matrix_3x4(D_8002D330, gView->mtx);
    shade = shadeStep = alpha >> 2;
    origin.x = -177.5f;
    origin.y = 240.0f;
    origin.z = 500.0f;
    for (row = 3; row >= 0; row--, shade += shadeStep) {
        for (i = 0; i < 32; i++) {
            f32 old = gMenuWaveHeights[row][i];

            gMenuWaveHeights[row][i] = math_sin(gMenuWavePhases[row][i] * 0.017453294f) * 4.0f;
            if (i > 0) {
                gMenuWaveHeights[row][i] += gMenuWaveHeights[row][i - 1] * 0.45f;
            }
            if (i < 31) {
                gMenuWaveHeights[row][i] += gMenuWaveHeights[row][i + 1] * 0.45f;
            }
            gMenuWavePhases[row][i] += gMenuWaveSpeeds[row][i] * gEffectState.unk14;
        }
        width = span / n * 1.45f;
        v = 0.0f;
        verts = alloc_vertices(4);
        if (verts == NULL) {
            break;
        }
        cur.x = -40.0f;
        cur.y = 0.0f;
        cur.z = 0.0f;
        next.x = cur.x + width + 40.0f;
        next.y = gMenuWaveHeights[row][0];
        next.z = 0.0f;
        top0.x = cur.x;
        top0.y = h;
        top0.z = cur.z;
        bot0.x = cur.x;
        bot0.y = -h;
        bot0.z = cur.z;
        top1.x = next.x;
        top1.y = next.y + h;
        top1.z = next.z;
        bot1.x = next.x;
        bot1.y = next.y - h;
        bot1.z = next.z;
        fill_vertex_record(&verts[0], top0.x, top0.y, top0.z, 0, 0.0f, 0.9375f, shade, shade, shade, shade, gLoadedObject + 4);
        fill_vertex_record(&verts[1], bot0.x, bot0.y, bot0.z, 0, 1.0f, 0.9375f, shade, shade, shade, shade, gLoadedObject + 4);
        fill_vertex_record(&verts[2], bot1.x, bot1.y, bot1.z, 0, 1.0f, 0.1f, shade, shade, shade, shade, gLoadedObject + 4);
        fill_vertex_record(&verts[3], top1.x, top1.y, top1.z, 0, 0.0f, 0.1f, shade, shade, shade, shade, gLoadedObject + 4);
        emit_textured_strip(verts, 4, 4, gLoadedObject + 4, &origin);

        nv = 0;
        last = next.x;
        verts = alloc_vertices((n - 2) * 4);
        if (verts == NULL) {
            break;
        }
        for (i = 1; i < n - 2; i++) {
            f32 y = gMenuWaveHeights[row][i];

            if (i == 1) {
                cur.x = last;
                cur.y = next.y;
                cur.z = 0.0f;
            }
            next.x = cur.x + width;
            next.y = y;
            next.z = 0.0f;
            if (i == n - 1) {
                next.y = 0.0f;
            }
            top0.x = cur.x;
            top0.y = cur.y + h;
            top0.z = cur.z;
            bot0.x = cur.x;
            bot0.y = cur.y - h;
            bot0.z = cur.z;
            top1.x = next.x;
            top1.y = next.y + h;
            top1.z = next.z;
            bot1.x = next.x;
            bot1.y = next.y - h;
            bot1.z = next.z;
            if (i != 0) {
                cur = next;
            } else {
                cur.x = next.x;
            }
            v1 = v + step;
            fill_vertex_record(&verts[nv++], top0.x, top0.y, top0.z, 0, 0.0f, v, shade, shade, shade, shade, gLoadedObject + 3);
            fill_vertex_record(&verts[nv++], bot0.x, bot0.y, bot0.z, 0, 1.0f, v, shade, shade, shade, shade, gLoadedObject + 3);
            v = v1;
            fill_vertex_record(&verts[nv++], bot1.x, bot1.y, bot1.z, 0, 1.0f, v, shade, shade, shade, shade, gLoadedObject + 3);
            fill_vertex_record(&verts[nv++], top1.x, top1.y, top1.z, 0, 0.0f, v, shade, shade, shade, shade, gLoadedObject + 3);
        }
        emit_textured_strip(verts, nv, 4, gLoadedObject + 3, &origin);

        verts = alloc_vertices(4);
        if (verts == NULL) {
            break;
        }
        cur.x = next.x;
        cur.y = next.y;
        cur.z = 0.0f;
        next.x = cur.x + width + 40.0f;
        next.y = 0.0f;
        next.z = 0.0f;
        top0.x = cur.x;
        top0.y = cur.y + h;
        top0.z = cur.z;
        bot0.x = cur.x;
        bot0.y = cur.y - h;
        bot0.z = cur.z;
        top1.x = next.x;
        top1.y = h;
        top1.z = next.z;
        bot1.x = next.x;
        bot1.y = -h;
        bot1.z = next.z;
        fill_vertex_record(&verts[0], top0.x, top0.y, top0.z, 0, 1.0f, 0.09375f, shade, shade, shade, shade, gLoadedObject + 4);
        fill_vertex_record(&verts[1], bot0.x, bot0.y, bot0.z, 0, 0.0f, 0.09375f, shade, shade, shade, shade, gLoadedObject + 4);
        fill_vertex_record(&verts[2], bot1.x, bot1.y, bot1.z, 0, 0.0f, 0.9f, shade, shade, shade, shade, gLoadedObject + 4);
        fill_vertex_record(&verts[3], top1.x, top1.y, top1.z, 0, 1.0f, 0.9f, shade, shade, shade, shade, gLoadedObject + 4);
        emit_textured_strip(verts, 4, 4, gLoadedObject + 4, &origin);
    }
    pop_view_matrix(gView->mtx);
}
